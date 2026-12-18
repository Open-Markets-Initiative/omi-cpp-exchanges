#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace sim::traders {

// A classic libpcap capture, read once at start: every packet's transport payload, in order.
// Or, given the venue's port, the Tcp connections on it, each the stream one side of it sent.
// A pcapng file is refused rather than half-read, and a capture that cannot be read leaves the
// trader with nothing to say rather than stopping the venue.
class Capture {
public:
    explicit Capture(const std::string& path) { read(path); }

    // A capture of Tcp connections, read as streams: each connection on the venue's `port`, in the
    // order it was opened, as the bytes the venue sent (`from_venue`) or its client did.
    Capture(const std::string& path, std::uint16_t port, bool from_venue) : tcp_(true), port_(port), from_venue_(from_venue) { read(path); }

    // Every Tcp connection of a capture whose venue's port is not known, each side of it a stream of
    // its own: which side is the client's is for whoever reads them to tell.
    struct every_side {};
    Capture(const std::string& path, every_side) : tcp_(true) { read(path); }

    bool                            ok()       const { return error_.empty(); }
    const std::string&              error()    const { return error_; }
    const std::vector<std::string>& payloads() const { return payloads_; }
    const std::vector<std::string>& streams()  const { return streams_; }
    std::size_t                     gaps()     const { return gaps_; }
    std::size_t                     missed()   const { return missed_; }
    // When the byte at `offset` of a stream was captured, in nanoseconds since the epoch: the time of
    // the segment that carried it.
    std::uint64_t time_at(std::size_t stream, std::size_t offset) const {
        const auto& marks = times_[stream];
        const auto after = std::upper_bound(marks.begin(), marks.end(), offset,
                                            [](std::size_t at, const std::pair<std::size_t, std::uint64_t>& mark) { return at < mark.first; });
        return after == marks.begin() ? 0 : std::prev(after)->second;
    }

private:
    // A Tcp segment: the connection it is of, by both ends, and where in it its bytes start.
    struct Segment {
        bool          tcp = false;
        std::string   source;             // address and port, as the wire carries them
        std::string   target;
        std::uint16_t source_port = 0;
        std::uint16_t target_port = 0;
        std::uint32_t sequence = 0;
    };

    // One connection's stream: which it is among the streams, and the sequence its next byte is at.
    struct Flow {
        std::size_t   stream;
        std::uint32_t next;
    };

    void read(const std::string& path) {
        std::FILE* file = std::fopen(path.c_str(), "rb");
        if (!file) { error_ = "cannot be opened"; return; }

        unsigned char global[24];
        if (std::fread(global, 1, sizeof global, file) != sizeof global) { error_ = "is too short to be a capture"; std::fclose(file); return; }

        const std::uint32_t magic = read_u32(global, false);
        if (magic == 0x0a0d0d0a) { error_ = "is a pcapng capture, and only the classic format is read here"; std::fclose(file); return; }

        bool swapped = false;
        if      (magic == 0xa1b2c3d4 || magic == 0xa1b23c4d) swapped = false;
        else if (magic == 0xd4c3b2a1 || magic == 0x4d3cb2a1) swapped = true;
        else { error_ = "is not a libpcap capture"; std::fclose(file); return; }

        const std::uint32_t link = read_u32(global + 20, swapped);
        const bool nanos = magic == 0xa1b23c4d || magic == 0x4d3cb2a1;   // a record's time in nanoseconds, else microseconds

        for (;;) {
            unsigned char record[16];
            if (std::fread(record, 1, sizeof record, file) != sizeof record) break;
            const std::uint32_t captured = read_u32(record + 8, swapped);
            if (captured == 0 || captured > (1u << 20)) break;

            std::string frame(captured, '\0');
            if (std::fread(frame.data(), 1, captured, file) != captured) break;

            if (tcp_) {
                Segment segment;
                const std::string_view payload = transport(std::string_view(frame), link, &segment);
                const std::uint64_t seconds = read_u32(record, swapped), fraction = read_u32(record + 4, swapped);
                if (segment.tcp) take(segment, payload, seconds * 1000000000ull + (nanos ? fraction : fraction * 1000ull));
                continue;
            }            std::string_view payload = transport(std::string_view(frame), link);
            if (!payload.empty()) payloads_.emplace_back(payload);
        }
        std::fclose(file);

        if (tcp_) {
            if (streams_.empty() && error_.empty()) error_ = port_ != 0 ? "holds no Tcp connection on port " + std::to_string(port_) : "holds no Tcp connection";
            return;
        }
        if (payloads_.empty() && error_.empty()) error_ = "holds no packets this venue's transport carries";
    }

    // The payload the protocol sits in: past the link header, the IPv4 header, and the Udp or Tcp one.
    // A Tcp segment's connection and place in it are told to `segment`, where one is given.
    static std::string_view transport(std::string_view frame, std::uint32_t link, Segment* segment = nullptr) {
        std::size_t at = 0;
        switch (link) {
            case 1: {   // Ethernet
                if (frame.size() < 14) return {};
                std::uint16_t ether = static_cast<std::uint8_t>(frame[12]) << 8 | static_cast<std::uint8_t>(frame[13]);
                at = 14;
                while (ether == 0x8100 || ether == 0x88a8) {   // tagged
                    if (frame.size() < at + 4) return {};
                    ether = static_cast<std::uint8_t>(frame[at + 2]) << 8 | static_cast<std::uint8_t>(frame[at + 3]);
                    at += 4;
                }
                if (ether != 0x0800) return {};   // IPv4 only
                break;
            }
            case 0:   at = 4;  break;   // BSD loopback
            case 101: at = 0;  break;   // raw IP
            case 113: at = 16; break;   // Linux cooked
            default:  return {};
        }

        if (frame.size() < at + 20) return {};
        // The datagram ends where IPv4 says it does: a short frame is padded out to Ethernet's least,
        // and the padding is no part of it. A total of 0 - a segment the sender's card was to cut - is
        // taken as the frame.
        const auto total = static_cast<std::size_t>(static_cast<std::uint8_t>(frame[at + 2]) << 8 | static_cast<std::uint8_t>(frame[at + 3]));
        if (total >= 20 && frame.size() > at + total) frame = frame.substr(0, at + total);
        const auto ihl = static_cast<std::size_t>(frame[at] & 0x0f) * 4;
        const auto protocol = static_cast<std::uint8_t>(frame[at + 9]);
        if (frame.size() < at + ihl) return {};
        at += ihl;

        if (protocol == 17) {                      // Udp
            if (frame.size() < at + 8) return {};
            return frame.substr(at + 8);
        }
        if (protocol == 6) {                       // Tcp
            if (frame.size() < at + 20) return {};
            const auto offset = (static_cast<std::uint8_t>(frame[at + 12]) >> 4) * 4;
            if (frame.size() < at + static_cast<std::size_t>(offset)) return {};
            if (segment != nullptr) {
                const std::size_t ip = at - ihl;
                segment->tcp = true;
                segment->source = std::string(frame.substr(ip + 12, 4)) + std::string(frame.substr(at, 2));
                segment->target = std::string(frame.substr(ip + 16, 4)) + std::string(frame.substr(at + 2, 2));
                segment->source_port = static_cast<std::uint16_t>(static_cast<std::uint8_t>(frame[at]) << 8 | static_cast<std::uint8_t>(frame[at + 1]));
                segment->target_port = static_cast<std::uint16_t>(static_cast<std::uint8_t>(frame[at + 2]) << 8 | static_cast<std::uint8_t>(frame[at + 3]));
                segment->sequence = static_cast<std::uint32_t>(static_cast<std::uint8_t>(frame[at + 4])) << 24 | static_cast<std::uint32_t>(static_cast<std::uint8_t>(frame[at + 5])) << 16
                                  | static_cast<std::uint32_t>(static_cast<std::uint8_t>(frame[at + 6])) << 8 | static_cast<std::uint32_t>(static_cast<std::uint8_t>(frame[at + 7]));
            }
            return frame.substr(at + static_cast<std::size_t>(offset));
        }
        return {};
    }

    static std::uint32_t read_u32(const unsigned char* at, bool swapped) {
        const std::uint32_t value = static_cast<std::uint32_t>(at[0]) | static_cast<std::uint32_t>(at[1]) << 8
                                  | static_cast<std::uint32_t>(at[2]) << 16 | static_cast<std::uint32_t>(at[3]) << 24;
        return swapped ? __builtin_bswap32(value) : value;
    }

    // A segment of the side read, onto its connection's stream: what it carries past what the stream
    // holds already - a segment sent again holds nothing new - and, where one was missed, what comes
    // after the gap, counted; and when it was captured, from where its bytes start in the stream.
    void take(const Segment& segment, std::string_view payload, std::uint64_t at_ns) {
        if (payload.empty() || (port_ != 0 && (from_venue_ ? segment.source_port : segment.target_port) != port_)) return;
        const std::string key = segment.source + segment.target;
        auto found = flows_.find(key);
        if (found == flows_.end()) {
            found = flows_.emplace(key, Flow{ streams_.size(), segment.sequence }).first;
            streams_.emplace_back();
            times_.emplace_back();
        }
        Flow& flow = found->second;
        const auto ahead = static_cast<std::int32_t>(flow.next - segment.sequence);   // bytes of it the stream holds already
        if (ahead >= static_cast<std::int32_t>(payload.size())) return;
        if (ahead < 0) { ++gaps_; missed_ += static_cast<std::size_t>(-static_cast<std::int64_t>(ahead)); }
        const std::size_t skipped = ahead > 0 ? static_cast<std::size_t>(ahead) : 0;
        times_[flow.stream].emplace_back(streams_[flow.stream].size(), at_ns);
        streams_[flow.stream].append(payload.substr(skipped));
        flow.next = segment.sequence + static_cast<std::uint32_t>(payload.size());
    }

    std::string              error_;
    std::vector<std::string> payloads_;
    bool                                  tcp_ = false;         // read as Tcp connections, not as datagrams
    std::uint16_t                         port_ = 0;            // the venue's port; 0 to read every connection's two sides
    bool                                  from_venue_ = false;  // the side read: what the venue sent, or its client
    std::map<std::string, Flow>           flows_;               // each connection, by both its ends
    std::vector<std::string>              streams_;             // each connection's bytes, the side read
    std::size_t                           gaps_ = 0;            // segments missed
    std::size_t                           missed_ = 0;          // the bytes they held
    std::vector<std::vector<std::pair<std::size_t, std::uint64_t>>> times_;   // each stream's segments: where each starts, when it was captured
};}
