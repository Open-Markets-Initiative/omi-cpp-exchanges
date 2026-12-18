#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>
#include "Capture.hpp"
#include "external/orders-ouch/v5.0/structs/ClientPacketHeader.hpp"
#include "../protocols/orderentry/SoupBinSession.hpp"

namespace sim::traders {

namespace captured_orders = ::nasdaq::nsmequities::orders::ouch::v5_0;
namespace captured_session = ::sim::orderentry::soupbin;

// One request a client sent, and which connection's: each client names its orders by references of its own.
struct Request {
    std::string   packet;           // whole, its header ahead of its message
    std::size_t   connection = 0;   // which connection's client sent it
    std::uint64_t at_ns = 0;        // when it was captured, in nanoseconds since the epoch
};

// The requests a capture of Nasdaq.NsmEquities.Orders.Ouch.v5.0 carried: each client packet is walked as
// 'Client Packet Header' frames it, and the ones carrying unsequenced data are the requests a
// client sent. What is inside them is this venue's own order entry, so a trader can send them as
// its own — the gateway reads them exactly as it read the client's.
class CaptureRequests {
public:
    explicit CaptureRequests(const Capture& capture) {
        for (std::size_t connection = 0; connection < capture.streams().size(); ++connection) walk(capture, connection);
        // In the order the capture caught them, across its connections.
        std::stable_sort(requests_.begin(), requests_.end(), [](const Request& one, const Request& other) { return one.at_ns < other.at_ns; });
    }

    const std::vector<Request>& requests() const { return requests_; }

private:
    // One side of one connection, packet by packet. A side sending what only the venue sends is the
    // venue's, and nothing on it is a client's request.
    void walk(const Capture& capture, std::size_t connection) {
        const std::string_view bytes = capture.streams()[connection];
        std::vector<Request> sent;
        std::size_t at = 0;
        while (bytes.size() - at >= sizeof(captured_orders::client_packet_header)) {
            const auto* header = captured_orders::client_packet_header::parse(reinterpret_cast<const std::byte*>(bytes.data() + at));
            const std::size_t whole = 0 + sizeof(header->packet_length) + header->packet_length.get().value();
            if (whole < sizeof(*header) || bytes.size() - at < whole) break;   // cut short, or no length at all: nothing after it can be found
            const auto type = static_cast<captured_session::code>(header->client_packet_type.get().value());
            if (type == static_cast<captured_session::code>('A') || type == static_cast<captured_session::code>('J') || type == static_cast<captured_session::code>('S') || type == static_cast<captured_session::code>('H') || type == static_cast<captured_session::code>('Z')) return;
            if (type == captured_session::Code::payload_application && whole > sizeof(*header))
                sent.push_back({ std::string(bytes.substr(at, whole)), connection, capture.time_at(connection, at) });
            at += whole;
        }
        requests_.insert(requests_.end(), std::make_move_iterator(sent.begin()), std::make_move_iterator(sent.end()));
    }

    std::vector<Request> requests_;
};

// Replays a capture of this venue's own order entry: each step sends the next requests the
// captured clients sent, as this trader's own orders. A capture that runs out starts again, so a short
// one still keeps the venue busy; an empty one leaves the trader quiet.
template <typename Orders>
class CaptureReplay {
public:
    CaptureReplay(const std::vector<Request>& requests, int per_step)
        : requests_(requests), per_step_(per_step) {}

    void step(Orders& orders) {
        if (requests_.empty()) return;

        for (int i = 0; i < per_step_; ++i) {
            const Request& request = requests_[at_++ % requests_.size()];
            orders.replay(request.packet.data(), request.packet.size(), request.connection);
        }
    }

    std::size_t available() const { return requests_.size(); }

private:
    const std::vector<Request>& requests_;
    int                         per_step_;
    std::size_t                 at_ = 0;
};
}
