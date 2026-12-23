#define BOOST_TEST_MODULE sim_tests
#include <boost/test/included/unit_test.hpp>

#include <atomic>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
#include "MatchingEngine.hpp"
#include "engine/Engine.hpp"
#include "protocols/orderentry/Gateway.hpp"
#include "store/Store.hpp"
#include <chrono>
#include "schedule/Schedule.hpp"
#include <chrono>
#include <functional>
#include <string>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>
#include "protocols/replay/totalviewrerequest/ReplayServer.hpp"
#include "protocols/replay/totalviewrerequest/RerequestClient.hpp"
#include "protocols/marketdata/totalview/PacketPublisher.hpp"

namespace entry = ::nasdaq::nsmequities::orders::ouch::v5_0;

// The engine crosses an aggressor against a resting order and numbers each fill.
BOOST_AUTO_TEST_CASE(engine_crosses_and_numbers_fills) {
    std::vector<matching::Trade> trades;
    std::vector<matching::Order> rested, canceled;
    matching::MatchingEngine engine(
        [&](const matching::Trade& t) { trades.push_back(t); },
        [&](const matching::Order& o) { rested.push_back(o); },
        [&](const matching::Order& o) { canceled.push_back(o); });

    engine.on_new_order(matching::Order{ 1, matching::Side::Buy, 10000, 100 });
    engine.on_new_order(matching::Order{ 2, matching::Side::Sell, 10000, 40 });

    BOOST_REQUIRE_EQUAL(trades.size(), 1u);
    BOOST_CHECK_EQUAL(trades[0].aggressor_id, 2u);
    BOOST_CHECK_EQUAL(trades[0].resting_id, 1u);
    BOOST_CHECK_EQUAL(trades[0].qty, 40u);
    BOOST_CHECK_EQUAL(trades[0].match_id, 1u);
    BOOST_CHECK_EQUAL(rested.size(), 1u);

    BOOST_CHECK(engine.on_cancel(1));
    BOOST_REQUIRE_EQUAL(canceled.size(), 1u);
    BOOST_CHECK_EQUAL(canceled[0].id, 1u);
}
// TotalView: the publisher frames a packet its own model reads back.
BOOST_AUTO_TEST_CASE(totalview_publishes_a_packet_its_model_reads) {
    std::string packet;
    sim::totalview::PacketPublisher publisher("NSMTV00001", [&](const char* b, std::size_t n) { packet.assign(b, n); });

    const char message[] = { 'A', 'B', 'C', 'D' };
    publisher.publish_message(message, sizeof message);
    publisher.publish_message(message, sizeof message);
    publisher.flush();

    BOOST_REQUIRE_EQUAL(packet.size(), sizeof(nasdaq::nsmequities::totalview::itch::v5_0_2026::packet_header) + 2 * sizeof message);
    const auto* header = nasdaq::nsmequities::totalview::itch::v5_0_2026::packet_header::parse(reinterpret_cast<const std::byte*>(packet.data()));
    BOOST_CHECK_EQUAL(header->session.get_trimmed().value(), "NSMTV00001");
    BOOST_CHECK_EQUAL(header->sequence_number.get().value(), 1u);
    BOOST_CHECK_EQUAL(header->message_count.get().value(), 2u);
    BOOST_CHECK_EQUAL(publisher.next_seq(), 3u);
}

// --- Retransmissions: the runs of a feed's messages a client asks for, sent again in the feed's packets ---

namespace {
// A field written as its type holds it.
template <typename Field, typename Value>
void retransmitted_put(Field& field, Value value) { field.set(static_cast<std::remove_cvref_t<decltype(field.get().value())>>(value)); }

// What a client is sent, packet by packet: each packet's first number, count and offset, and the messages it carries.
struct retransmitted_watcher {
    struct packet_seen { std::uint64_t first = 0, count = 0, offset = 0; std::string frame; };
    std::vector<packet_seen> packets;
    void packet(std::uint64_t first, std::uint64_t count, std::uint64_t offset, std::string_view frame) { packets.push_back({ first, count, offset, std::string(frame) }); }
};

// A message as a feed would publish one: bytes whose length and content say which it is.
std::string retransmitted_message(std::uint64_t number) { return std::string(9 + number % 13, static_cast<char>('a' + number % 26)); }
}

// TotalViewRerequest: a run of three asked, served in the TotalView feed's packets, numbered, counted and offset as published; asked again, served again.
BOOST_AUTO_TEST_CASE(VerifyTotalViewRerequestServesTheRunAsked) {
    sim::replay::totalviewrerequest::Server<std::function<void(const char*, std::size_t)>> service("NSMTV00001");
    std::vector<std::string> published;
    std::vector<std::uint64_t> offsets;   // where each message was published in the stream
    std::uint64_t offset = 0;
    auto publish = [&](std::uint64_t count) {
        for (std::uint64_t at = 0; at < count; ++at) {
            published.push_back(retransmitted_message(published.size() + 1));
            offsets.push_back(offset);
            offset += published.back().size();
            service.on_message(published.back().data(), published.back().size());
        }
    };
    publish(300);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::totalviewrerequest::rerequest::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.session(), 5, 3);
    reader.request(service.session(), 5, 3);
    while (service.pump()) {}
    std::vector<std::uint64_t> served;
    for (const auto& packet : watched.packets) {
        BOOST_REQUIRE_GT(packet.count, 0u);
        BOOST_REQUIRE_LE(packet.first + packet.count - 1, published.size());
        std::string carried;
        for (std::uint64_t number = packet.first; number < packet.first + packet.count; ++number) {
            carried += published[number - 1];
            served.push_back(number);
        }
        BOOST_CHECK(packet.frame.substr(sizeof(::nasdaq::common::mold64rerequest::udp::v1_0::packet_header)) == carried);   // the messages, as published
    }
    BOOST_CHECK(served == (std::vector<std::uint64_t>{ 5, 6, 7, 5, 6, 7 }));
    BOOST_CHECK_EQUAL(watched.packets.size(), 2u);   // one packet a request
    BOOST_CHECK(!service.ended(session));   // served, it may ask again
}

// TotalViewRerequest: a run longer than one packet holds is served one packet, as many messages from its first as fit; the rest,
// asked for again, is served from where that packet ended.
BOOST_AUTO_TEST_CASE(VerifyTotalViewRerequestServesWhatFitsOnePacket) {
    sim::replay::totalviewrerequest::Server<std::function<void(const char*, std::size_t)>> service("NSMTV00001");
    std::vector<std::string> published;
    std::vector<std::uint64_t> offsets;   // where each message was published in the stream
    std::uint64_t offset = 0;
    auto publish = [&](std::uint64_t count) {
        for (std::uint64_t at = 0; at < count; ++at) {
            published.push_back(retransmitted_message(published.size() + 1));
            offsets.push_back(offset);
            offset += published.back().size();
            service.on_message(published.back().data(), published.back().size());
        }
    };
    publish(300);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::totalviewrerequest::rerequest::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.session(), 1, 300);
    while (service.pump()) {}
    BOOST_REQUIRE_EQUAL(watched.packets.size(), 1u);
    const std::uint64_t fitted = watched.packets[0].count;
    BOOST_CHECK_EQUAL(watched.packets[0].first, 1u);
    BOOST_REQUIRE_LT(fitted, 300u);   // more than one packet holds
    reader.request(service.session(), 1 + fitted, 300 - fitted);
    while (service.pump()) {}
    BOOST_REQUIRE_EQUAL(watched.packets.size(), 2u);
    BOOST_CHECK_EQUAL(watched.packets[1].first, 1 + fitted);
    std::vector<std::uint64_t> served;
    for (const auto& packet : watched.packets) {
        BOOST_REQUIRE_GT(packet.count, 0u);
        BOOST_REQUIRE_LE(packet.first + packet.count - 1, published.size());
        std::string carried;
        for (std::uint64_t number = packet.first; number < packet.first + packet.count; ++number) {
            carried += published[number - 1];
            served.push_back(number);
        }
        BOOST_CHECK(packet.frame.substr(sizeof(::nasdaq::common::mold64rerequest::udp::v1_0::packet_header)) == carried);   // the messages, as published
    }
    for (std::size_t at = 0; at < served.size(); ++at) BOOST_CHECK_EQUAL(served[at], at + 1);
}

// TotalViewRerequest: a request it does not serve is ignored, nothing sent, and its session over.
BOOST_AUTO_TEST_CASE(VerifyTotalViewRerequestIgnoresAnInvalidRequest) {
    sim::replay::totalviewrerequest::Server<std::function<void(const char*, std::size_t)>> service("NSMTV00001");
    std::vector<std::string> published;
    std::vector<std::uint64_t> offsets;   // where each message was published in the stream
    std::uint64_t offset = 0;
    auto publish = [&](std::uint64_t count) {
        for (std::uint64_t at = 0; at < count; ++at) {
            published.push_back(retransmitted_message(published.size() + 1));
            offsets.push_back(offset);
            offset += published.back().size();
            service.on_message(published.back().data(), published.back().size());
        }
    };
    publish(50);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::totalviewrerequest::rerequest::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    service.disconnect(session);
    // A request as the client sends one, captured, changed by `change`, and sent from a source of its own.
    auto refused = [&](std::uint64_t from, std::uint64_t many, const std::function<void(std::string&)>& change) {
        std::string sent;
        auto capture = [&](const char* b, std::size_t n) { sent.assign(b, n); };
        sim::replay::totalviewrerequest::rerequest::Client<decltype(capture), retransmitted_watcher> writer(capture, watched);
        std::string received;
        const auto asking = service.connect([&](const char* b, std::size_t n) { received.append(b, n); });
        writer.request(service.session(), from, many);
        change(sent);
        service.on_bytes(asking, sent.data(), sent.size());
        while (service.pump()) {}
        BOOST_CHECK(received.empty());   // ignored: nothing sent
        BOOST_CHECK(service.ended(asking));   // and the session over
        service.disconnect(asking);
    };
    const auto as_sent = [](std::string&) {};
    auto request = [](std::string& bytes) -> ::nasdaq::common::mold64rerequest::udp::v1_0::request_message& { return *::nasdaq::common::mold64rerequest::udp::v1_0::request_message::parse(reinterpret_cast<std::byte*>(bytes.data())); };
    refused(1, 10, [&](std::string& bytes) { retransmitted_put(request(bytes).session, std::string_view("ANOTHER")); });   // another session
    refused(0, 10, as_sent);   // a run from 0
    refused(1, 0, as_sent);   // no messages asked
    refused(51, 1, as_sent);   // past what the feed has published
    refused(1, 10, [](std::string& bytes) { bytes.push_back('\0'); });   // a datagram longer than a request
}

// --- What cannot be read: a frame shorter than its own header, and a link that breaks in the middle of one ---

#include <deque>
#include <functional>
#include <optional>
#include <poll.h>
#include <unistd.h>
#include "run/SocketLink.hpp"

// A frame stating a length shorter than its own header, before any login: it is read past by nobody, and another
// client logs in and trades.
BOOST_AUTO_TEST_CASE(VerifyMalformedFrameLeavesOtherClientsServed) {
    std::vector<std::string> sent;
    std::size_t forwarded = 0;
    std::function<void(const char*, std::size_t)> to_engine = [&](const char*, std::size_t) { ++forwarded; };
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("MAKER1", "maker10000");
    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::order_reduced_message&) {},
        [](const sim::ipc_ns::cancel_pending_message&) {},
        [](const sim::ipc_ns::reduce_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::price_test_message&) {},
        [&](const sim::ipc_ns::instrument_message& l) { gateway.on_event(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    // The venue's instruments, as its store says them and the engine says each on: a gateway takes nothing before.
    sim::components::Store store([&](std::size_t, const char* b, std::size_t n) { event_emit(b, n); }, sim::components::listed("../../instruments/Nasdaq.NsmEquities.ini", { "ZVZZT ZWZZT ZXZZT" }));
    store.step();

    const auto broken = gateway.connect([](const char*, std::size_t) {});
    const std::string unread(64, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    gateway.on_bytes(broken, unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(forwarded, 0u);

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet login{};
    login.fields.username.set("MAKER1");
    login.fields.password.set("maker10000");
    login.fields.requested_session.set("");
    login.fields.requested_sequence_number.set("0");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    BOOST_CHECK(!gateway.ended(client));
    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message order{};
    order.fields.user_ref_num.set(7);
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>('B'));
    order.fields.quantity.set(100);
    order.fields.price.set(10000);
    order.fields.symbol.set("ZVZZT");
    order.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(order.fields.time_in_force.get().value())>>('0'));
    order.fields.display.set(static_cast<std::remove_cvref_t<decltype(order.fields.display.get().value())>>('Y'));
    order.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.cross_type.get().value())>>('N'));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_CHECK_EQUAL(forwarded, 1u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

#include "protocols/orderentry/SoupBinClient.hpp"

namespace {
// A venue that admits every client, and what a client's owner is told, each counted.
struct admitting {
    template <typename... Presented> std::optional<sim::orderentry::soupbin::status> login(Presented&&...) { return std::nullopt; }
    template <typename... Asked> bool sent(Asked&&...) const { return true; }
    template <typename... Said> void silent(Said&&...) {}
    template <typename... Said> void logout(Said&&...) {}
    template <typename... Said> void message(Said&&...) {}
};
struct owner {
    int accepted_times = 0;
    template <typename... Said> void accepted(Said&&...) { ++accepted_times; }
    int rejected_times = 0;
    template <typename... Said> void rejected(Said&&...) { ++rejected_times; }
    int message_times = 0;
    template <typename... Said> void message(Said&&...) { ++message_times; }
    int ended_times = 0;
    template <typename... Said> void ended(Said&&...) { ++ended_times; }
    int silent_times = 0;
    template <typename... Said> void silent(Said&&...) { ++silent_times; }
};
}

// A frame the client cannot read, as it logs in: it is let go, and the venue's answer after it is heard.
BOOST_AUTO_TEST_CASE(VerifyClientHearsItsVenueAgainAfterAMalformedFrame) {
    std::deque<std::string> up, down;
    admitting venue;
    owner told;
    auto to_venue = [&](const char* b, std::size_t n) { up.emplace_back(b, n); };
    auto to_client = [&](const char* b, std::size_t n) { down.emplace_back(b, n); };
    sim::orderentry::soupbin::Client<decltype(to_venue), owner> reader(to_venue, told);

    reader.login();
    const std::string unread(64, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    reader.on_bytes(unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(told.accepted_times, 0);

    sim::orderentry::soupbin::Session<decltype(to_client), admitting> session("TEST", to_client, venue);
    for (int turn = 0; turn < 8; ++turn) {
        for (; !up.empty(); up.pop_front()) { session.on_bytes(up.front().data(), up.front().size()); }
        for (; !down.empty(); down.pop_front()) { reader.on_bytes(down.front().data(), down.front().size()); }
    }
    BOOST_CHECK_EQUAL(told.accepted_times, 1);
}

// A connection that breaks with a frame half sent: the next one starts with that frame, whole, not with the rest of it.
BOOST_AUTO_TEST_CASE(VerifyLinkStartsItsNextConnectionOnAWholeFrame) {
    constexpr std::size_t slot = 60000;
    const int listener = ::socket(AF_INET, SOCK_STREAM, 0);
    int small = 4096;   // what a reader that reads nothing takes, so a frame is soon left half sent
    ::setsockopt(listener, SOL_SOCKET, SO_RCVBUF, &small, sizeof small);
    sockaddr_in where{};
    where.sin_family = AF_INET;
    where.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t length = sizeof where;
    BOOST_REQUIRE(::bind(listener, reinterpret_cast<sockaddr*>(&where), sizeof where) == 0);
    BOOST_REQUIRE(::listen(listener, 1) == 0);
    BOOST_REQUIRE(::getsockname(listener, reinterpret_cast<sockaddr*>(&where), &length) == 0);

    using Wire = sim::SocketLink<slot>;
    Wire link("probe", Wire::End::Writes, "127.0.0.1", ntohs(where.sin_port));
    const std::string message(slot, 'x');
    for (int at = 0; at < 200; ++at) { BOOST_REQUIRE(link.write(message.data(), message.size())); }
    BOOST_REQUIRE(!link.drained());   // more than the kernel takes

    const int first = ::accept(listener, nullptr, nullptr);
    BOOST_REQUIRE(first >= 0);
    linger at_once{ 1, 0 };
    ::setsockopt(first, SOL_SOCKET, SO_LINGER, &at_once, sizeof at_once);
    ::close(first);   // the connection breaks

    std::string got;
    int second = -1;
    for (int turn = 0; turn < 5000 && got.size() < 4; ++turn) {
        link.deliver();
        pollfd ready{ second < 0 ? listener : second, POLLIN, 0 };
        if (::poll(&ready, 1, 1) <= 0) { continue; }
        if (second < 0) { second = ::accept(listener, nullptr, nullptr); continue; }
        char bytes[4096];
        const auto read = ::recv(second, bytes, sizeof bytes, 0);
        if (read > 0) { got.append(bytes, static_cast<std::size_t>(read)); }
    }
    BOOST_REQUIRE(got.size() >= 4);
    std::uint32_t size = 0;
    std::memcpy(&size, got.data(), 4);
    BOOST_CHECK_EQUAL(size, 8 + slot);
    if (second >= 0) { ::close(second); }
    ::close(listener);
}
#include <cstdio>
#include <filesystem>
#include <unistd.h>
#include "traders/CaptureRequests.hpp"

// One segment a capture holds: the ports it went between, where its bytes start in the connection, and the bytes.
struct captured_segment { std::uint16_t from, to; std::size_t sequence; std::string bytes; };

// A capture of these segments, in this order, a microsecond apart, as a trader reads it.
template <std::size_t Count>
sim::traders::Capture captured(const captured_segment (&segments)[Count]) {
    const auto path = std::filesystem::temp_directory_path() / ("captured-" + std::to_string(::getpid()) + ".pcap");
    std::FILE* file = std::fopen(path.c_str(), "wb");
    BOOST_REQUIRE(file != nullptr);
    const std::uint32_t global[6] = { 0xa1b2c3d4, 0x00040002, 0, 0, 65535, 101 };   // libpcap, each packet from its IPv4 header
    std::fwrite(global, sizeof global, 1, file);
    std::uint32_t when = 0;
    for (const auto& segment : segments) {
        std::string frame(40, '\0');   // IPv4 and Tcp, twenty bytes each
        const auto put = [&](std::size_t at, std::size_t width, std::size_t value) { while (width-- > 0) { frame[at + width] = static_cast<char>(value); value >>= 8; } };
        put(0, 1, 0x45);
        put(2, 2, frame.size() + segment.bytes.size());
        put(9, 1, 6);
        put(20, 2, segment.from);
        put(22, 2, segment.to);
        put(24, 4, segment.sequence);
        put(32, 1, 0x50);
        frame += segment.bytes;
        const std::uint32_t record[4] = { 0, ++when, static_cast<std::uint32_t>(frame.size()), static_cast<std::uint32_t>(frame.size()) };
        std::fwrite(record, sizeof record, 1, file);
        std::fwrite(frame.data(), frame.size(), 1, file);
    }
    std::fclose(file);
    sim::traders::Capture capture(path.string(), sim::traders::Capture::every_side{});
    std::filesystem::remove(path);
    BOOST_REQUIRE_MESSAGE(capture.ok(), capture.error());
    return capture;
}

// One packet of the order entry's session: its header, of this kind, and what it carries.
template <typename Kind>
std::string captured_packet(Kind kind, std::string_view body) {
    sim::traders::captured_orders::client_packet_header head{};
    head.packet_length.set(static_cast<std::remove_cvref_t<decltype(head.packet_length.get().value())>>(sizeof head - 0 - sizeof(head.packet_length) + body.size()));
    head.client_packet_type.set(static_cast<std::remove_cvref_t<decltype(head.client_packet_type.get().value())>>(kind));
    return std::string(reinterpret_cast<const char*>(&head), sizeof head) + std::string(body);
}

// A capture of a client's orders with a heartbeat between them: every order is read, the one after the heartbeat too.
BOOST_AUTO_TEST_CASE(VerifyCapturedRequestsAreReadPastAHeartbeat) {
    const std::string first = captured_packet('U', "the first order");
    const std::string heartbeat = captured_packet('R', "");
    const std::string second = captured_packet('U', "the second order");
    BOOST_REQUIRE_EQUAL(heartbeat.size(), sizeof(sim::traders::captured_orders::client_packet_header));

    const captured_segment sent[] = {
        { 4000, 5000, 1000, first }, { 4000, 5000, 1000 + first.size(), heartbeat },
        { 4000, 5000, 1000 + first.size() + heartbeat.size(), second.substr(0, 4) },
        { 4000, 5000, 1000 + first.size() + heartbeat.size() + 4, second.substr(4) } };
    const sim::traders::CaptureRequests read(captured(sent));
    BOOST_REQUIRE_EQUAL(read.requests().size(), 2u);
    BOOST_CHECK_EQUAL(read.requests()[0].packet, first);
    BOOST_CHECK_EQUAL(read.requests()[1].packet, second);
}

// Two clients and the venue's answers to one of them in one capture, their packets cut across each other: each
// connection is read on its own, the venue's side is no client's, and the orders are in the order they were sent.
BOOST_AUTO_TEST_CASE(VerifyCapturedConnectionsAreReadEachOnItsOwn) {
    const std::string one = captured_packet('U', "client one's order");
    const std::string two = captured_packet('U', "client two's order");
    const std::string more = captured_packet('U', "client one's next");
    const std::string answer = captured_packet('A', "the venue's answer") + captured_packet('U', "no order");
    const captured_segment sent[] = {
        { 4000, 5000, 1000, one.substr(0, 5) }, { 4001, 5000, 9000, two.substr(0, 7) }, { 5000, 4000, 70, answer },
        { 4000, 5000, 1005, one.substr(5) },    { 4001, 5000, 9007, two.substr(7) },    { 4000, 5000, 1000 + one.size(), more } };
    const sim::traders::CaptureRequests read(captured(sent));
    BOOST_REQUIRE_EQUAL(read.requests().size(), 3u);
    BOOST_CHECK_EQUAL(read.requests()[0].packet, one);
    BOOST_CHECK_EQUAL(read.requests()[1].packet, two);
    BOOST_CHECK_EQUAL(read.requests()[2].packet, more);
    BOOST_CHECK_EQUAL(read.requests()[0].connection, read.requests()[2].connection);
    BOOST_CHECK_NE(read.requests()[0].connection, read.requests()[1].connection);
}
#include "traders/Orders.hpp"

// Orders read from a capture are sent as the trader's own. Two captured clients who each named their first order alike:
// each is entered under a reference of the trader's, and one's cancel is replayed against its own order.
BOOST_AUTO_TEST_CASE(VerifyCapturedClientsKeepTheirOwnReferences) {
    struct recorder { std::string last; void unsequenced(const char* bytes, std::size_t length) { last.assign(bytes, length); } };
    recorder one, two, replayed;
    sim::traders::Orders<recorder> first(one), second(two), trader(replayed);
    const auto replay = [&](const recorder& sent, std::size_t connection) { const auto packet = captured_packet('U', sent.last); return trader.replay(packet.data(), packet.size(), connection); };

    const auto mine = first.buy(1, 100);
    BOOST_REQUIRE_EQUAL(second.buy(1, 200), mine);
    const auto own = replay(one, 0);
    const auto other = replay(two, 1);
    BOOST_REQUIRE_NE(own, 0u);
    BOOST_REQUIRE_NE(other, 0u);
    BOOST_REQUIRE_NE(own, other);
    BOOST_CHECK_EQUAL(trader.entered(), 2u);
    first.cancel(mine);
    BOOST_CHECK_EQUAL(replay(one, 0), own);
    BOOST_CHECK_EQUAL(trader.canceled(), 1u);
}
// A client logs in, enters an order, is filled by the engine and cancels what is left.
BOOST_AUTO_TEST_CASE(gateway_admits_fills_and_cancels_an_order) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("MAKER1", "maker10000");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::order_reduced_message&) {},
        [](const sim::ipc_ns::cancel_pending_message&) {},
        [](const sim::ipc_ns::reduce_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::price_test_message&) {},
        [&](const sim::ipc_ns::instrument_message& l) { gateway.on_event(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    matching::MatchingEngine engine(
        [&](const matching::Trade& t)  { sim::emit_trade(event_emit, t); },
        [&](const matching::Order& o) { sim::emit_rested(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_canceled(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_eliminated(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_accepted(event_emit, o); });
    sim::IpcEngineServer ipc_server(engine);
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };
    // The venue's instruments, as its store says them and the engine says each on: a gateway takes nothing before.
    sim::components::Store store([&](std::size_t, const char* b, std::size_t n) { event_emit(b, n); }, sim::components::listed("../../instruments/Nasdaq.NsmEquities.ini", { "ZVZZT ZWZZT ZXZZT" }));
    store.step();

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet login{};
    login.fields.username.set("MAKER1");
    login.fields.password.set("maker10000");
    login.fields.requested_session.set("");
    login.fields.requested_sequence_number.set("0");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message order{};
    order.fields.user_ref_num.set(7);
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>('B'));
    order.fields.quantity.set(100);
    order.fields.price.set(10000);
    order.fields.symbol.set("ZVZZT");
    order.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(order.fields.time_in_force.get().value())>>('0'));
    order.fields.display.set(static_cast<std::remove_cvref_t<decltype(order.fields.display.get().value())>>('Y'));
    order.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.cross_type.get().value())>>('N'));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    const auto* accepted = entry::rejected_order_message::parse(answer(1));
    BOOST_CHECK_EQUAL(accepted->fields.user_ref_num.get().value(), 7u);

    // The engine fills part of it against an order of its own
    engine.on_new_order(matching::Order{ 99, matching::Side::Sell, 10000, 40 });
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* filled = entry::order_executed_message::parse(answer(2));
    BOOST_CHECK_EQUAL(filled->fields.user_ref_num.get().value(), 7u);
    BOOST_CHECK_EQUAL(filled->fields.quantity.get().value(), 40u);

    // The client cancels, and is told what was left
    entry::cancel_order_message request{};
    request.fields.user_ref_num.set(7);
    request.fields.quantity.set(0);
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::aiq_canceled_message::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.user_ref_num.get().value(), 7u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// MakerBasic buys through its own gateway and TakerBasic sells into it through another: the engine
// tells both gateways of every event, and each answers only the orders it numbered.
BOOST_AUTO_TEST_CASE(VerifyEachTradersGatewayAnswersOnlyItsOwnOrders) {
    std::function<void(const char*, std::size_t)> to_engine;
    // The two orders' numbers, as the trade the engine makes carries them.
    std::uint64_t resting = 0, aggressor = 0;

    // MakerBasic's gateway, gateway 1 of 8: it numbers 1, 9, 17 ...
    std::vector<std::string> makerbasic_sent;
    auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(gatewaymakerbasic_emit)> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 8);
    gatewaymakerbasic.allow("MAKER1", "maker10000");
    gatewaymakerbasic.allow("TAKER1", "taker10000");
    gatewaymakerbasic.allow("REPLAY", "replay0000");
    gatewaymakerbasic.allow("ASKER1", "asker10000");
    gatewaymakerbasic.allow("TESTER", "tester0000");
    gatewaymakerbasic.allow("MAKER2", "maker20000");
    gatewaymakerbasic.allow("TAKER2", "taker20000");
    gatewaymakerbasic.allow("FIXMKR", "fixmkr0000");
    gatewaymakerbasic.allow("FIXTKR", "fixtkr0000");
    gatewaymakerbasic.allow("DEFLT1", "deflt10000");
    gatewaymakerbasic.allow("DEFLT2", "deflt20000");
    gatewaymakerbasic.allow("RISKST", "riskst0000");
    gatewaymakerbasic.allow("RSTRCT", "rstrct0000");
    gatewaymakerbasic.allow("RATEDP", "ratedp0000");
    gatewaymakerbasic.allow("KILLSW", "killsw0000");
    gatewaymakerbasic.allow("GROSSX", "grossx0000");
    gatewaymakerbasic.allow("FATFNG", "fatfng0000");
    gatewaymakerbasic.allow("LOCREQ", "locreq0000");
    gatewaymakerbasic.allow("OUCETC", "oucetc0000");
    gatewaymakerbasic.allow("HALTCX", "haltcx0000");
    gatewaymakerbasic.allow("MELOBY", "meloby0000");
    gatewaymakerbasic.allow("MELOSL", "melosl0000");
    gatewaymakerbasic.allow("MELOPG", "melopg0000");
    gatewaymakerbasic.allow("FIXETC", "fixetc0000");
    gatewaymakerbasic.allow("FIXOPT", "fixopt0000");
    gatewaymakerbasic.allow("FIXRSK", "fixrsk0000");
    sim::IpcEventServer gatewaymakerbasic_events(
        [&](const sim::ipc_ns::trade_message& t) { resting = t.resting_order_id.get().value(); aggressor = t.aggressor_order_id.get().value(); gatewaymakerbasic.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymakerbasic.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymakerbasic.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::order_reduced_message&) {},
        [](const sim::ipc_ns::cancel_pending_message&) {},
        [](const sim::ipc_ns::reduce_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::price_test_message&) {},
        [&](const sim::ipc_ns::instrument_message& l) { gatewaymakerbasic.on_event(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});

    // TakerBasic's gateway, gateway 2 of 8: it numbers 2, 10, 18 ...
    std::vector<std::string> takerbasic_sent;
    auto gatewaytakerbasic_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(gatewaytakerbasic_emit)> gatewaytakerbasic(gatewaytakerbasic_emit, 2, 8);
    gatewaytakerbasic.allow("MAKER1", "maker10000");
    gatewaytakerbasic.allow("TAKER1", "taker10000");
    gatewaytakerbasic.allow("REPLAY", "replay0000");
    gatewaytakerbasic.allow("ASKER1", "asker10000");
    gatewaytakerbasic.allow("TESTER", "tester0000");
    gatewaytakerbasic.allow("MAKER2", "maker20000");
    gatewaytakerbasic.allow("TAKER2", "taker20000");
    gatewaytakerbasic.allow("FIXMKR", "fixmkr0000");
    gatewaytakerbasic.allow("FIXTKR", "fixtkr0000");
    gatewaytakerbasic.allow("DEFLT1", "deflt10000");
    gatewaytakerbasic.allow("DEFLT2", "deflt20000");
    gatewaytakerbasic.allow("RISKST", "riskst0000");
    gatewaytakerbasic.allow("RSTRCT", "rstrct0000");
    gatewaytakerbasic.allow("RATEDP", "ratedp0000");
    gatewaytakerbasic.allow("KILLSW", "killsw0000");
    gatewaytakerbasic.allow("GROSSX", "grossx0000");
    gatewaytakerbasic.allow("FATFNG", "fatfng0000");
    gatewaytakerbasic.allow("LOCREQ", "locreq0000");
    gatewaytakerbasic.allow("OUCETC", "oucetc0000");
    gatewaytakerbasic.allow("HALTCX", "haltcx0000");
    gatewaytakerbasic.allow("MELOBY", "meloby0000");
    gatewaytakerbasic.allow("MELOSL", "melosl0000");
    gatewaytakerbasic.allow("MELOPG", "melopg0000");
    gatewaytakerbasic.allow("FIXETC", "fixetc0000");
    gatewaytakerbasic.allow("FIXOPT", "fixopt0000");
    gatewaytakerbasic.allow("FIXRSK", "fixrsk0000");
    sim::IpcEventServer gatewaytakerbasic_events(
        [&](const sim::ipc_ns::trade_message& t) { gatewaytakerbasic.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytakerbasic.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytakerbasic.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::order_reduced_message&) {},
        [](const sim::ipc_ns::cancel_pending_message&) {},
        [](const sim::ipc_ns::reduce_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::price_test_message&) {},
        [&](const sim::ipc_ns::instrument_message& l) { gatewaytakerbasic.on_event(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});

    // The engine's events, told to every gateway.
    auto event_emit = [&](const char* b, std::size_t n) {
        gatewaymakerbasic_events.on_message(std::string_view(b, n));
        gatewaytakerbasic_events.on_message(std::string_view(b, n));
    };
    matching::MatchingEngine engine(
        [&](const matching::Trade& t)  { sim::emit_trade(event_emit, t); },
        [&](const matching::Order& o) { sim::emit_rested(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_canceled(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_eliminated(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_accepted(event_emit, o); });
    sim::IpcEngineServer ipc_server(engine);
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };
    // The venue's instruments, as its store says them and the engine says each on: a gateway takes nothing before.
    sim::components::Store store([&](std::size_t, const char* b, std::size_t n) { event_emit(b, n); }, sim::components::listed("../../instruments/Nasdaq.NsmEquities.ini", { "ZVZZT ZWZZT ZXZZT" }));
    store.step();

    const auto makerbasic_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { makerbasic_sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto makerbasic_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(makerbasic_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet makerbasic_login{};
    makerbasic_login.fields.username.set("MAKER1");
    makerbasic_login.fields.password.set("maker10000");
    makerbasic_login.fields.requested_session.set("");
    makerbasic_login.fields.requested_sequence_number.set("0");
    gatewaymakerbasic.on_bytes(makerbasic_client, whole(makerbasic_login).data(), whole(makerbasic_login).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(makerbasic_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    const auto takerbasic_client = gatewaytakerbasic.connect([&](const char* b, std::size_t n) { takerbasic_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto takerbasic_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(takerbasic_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet takerbasic_login{};
    takerbasic_login.fields.username.set("TAKER1");
    takerbasic_login.fields.password.set("taker10000");
    takerbasic_login.fields.requested_session.set("");
    takerbasic_login.fields.requested_sequence_number.set("0");
    gatewaytakerbasic.on_bytes(takerbasic_client, whole(takerbasic_login).data(), whole(takerbasic_login).size());
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(takerbasic_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    // MakerBasic buys a hundred, and only its own gateway answers.
    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message buy{};
    buy.fields.user_ref_num.set(7);
    buy.fields.side.set(static_cast<std::remove_cvref_t<decltype(buy.fields.side.get().value())>>('B'));
    buy.fields.quantity.set(100);
    buy.fields.price.set(10000);
    buy.fields.symbol.set("ZVZZT");
    buy.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(buy.fields.time_in_force.get().value())>>('0'));
    buy.fields.display.set(static_cast<std::remove_cvref_t<decltype(buy.fields.display.get().value())>>('Y'));
    buy.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(buy.fields.cross_type.get().value())>>('N'));
    gatewaymakerbasic.on_bytes(makerbasic_client, whole(buy).data(), whole(buy).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 2u);
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 1u);
    BOOST_CHECK_EQUAL(gatewaymakerbasic.open_orders(), 1u);
    BOOST_CHECK_EQUAL(gatewaytakerbasic.open_orders(), 0u);

    // TakerBasic sells forty into it, and each gateway tells its own trader of its side of the fill.
    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message sell{};
    sell.fields.user_ref_num.set(8);
    sell.fields.side.set(static_cast<std::remove_cvref_t<decltype(sell.fields.side.get().value())>>('S'));
    sell.fields.quantity.set(40);
    sell.fields.price.set(10000);
    sell.fields.symbol.set("ZVZZT");
    sell.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(sell.fields.time_in_force.get().value())>>('0'));
    sell.fields.display.set(static_cast<std::remove_cvref_t<decltype(sell.fields.display.get().value())>>('Y'));
    sell.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(sell.fields.cross_type.get().value())>>('N'));
    gatewaytakerbasic.on_bytes(takerbasic_client, whole(sell).data(), whole(sell).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 3u);
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 3u);
    const auto* bought = entry::order_executed_message::parse(makerbasic_answer(2));
    BOOST_CHECK_EQUAL(bought->fields.user_ref_num.get().value(), 7u);
    BOOST_CHECK_EQUAL(bought->fields.quantity.get().value(), 40u);
    const auto* sold = entry::order_executed_message::parse(takerbasic_answer(2));
    BOOST_CHECK_EQUAL(sold->fields.user_ref_num.get().value(), 8u);
    BOOST_CHECK_EQUAL(sold->fields.quantity.get().value(), 40u);
    // MakerBasic's buy rests with sixty left; TakerBasic's sell is done.
    BOOST_CHECK_EQUAL(gatewaymakerbasic.open_orders(), 1u);
    BOOST_CHECK_EQUAL(gatewaytakerbasic.open_orders(), 0u);

    // Each order carries the number its own gateway gave it: each gateway's first.
    BOOST_CHECK_EQUAL(resting, 1u);
    BOOST_CHECK_EQUAL(aggressor, 2u);
}

// The day walked to its end refuses an order, and the client is told it is canceled.
BOOST_AUTO_TEST_CASE(VerifyRefusedOrderIsCanceledClosed) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("MAKER1", "maker10000");

    std::size_t traded = 0, rested = 0;
    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message&) { ++traded; },
        [&](const sim::ipc_ns::order_rested_message&) { ++rested; },
        [](const sim::ipc_ns::order_canceled_message&) {},
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::order_reduced_message&) {},
        [](const sim::ipc_ns::cancel_pending_message&) {},
        [](const sim::ipc_ns::reduce_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::price_test_message&) {},
        [&](const sim::ipc_ns::instrument_message& l) { gateway.on_event(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };
    // The venue's instruments, as its store says them and the engine says each on: a gateway takes nothing before.
    sim::components::Store store([&](std::size_t, const char* b, std::size_t n) { event_emit(b, n); }, sim::components::listed("../../instruments/Nasdaq.NsmEquities.ini", { "ZVZZT ZWZZT ZXZZT" }));
    store.step();

    // Every change the day is declared with, in order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningLockIn));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningLockOut));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningLate));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Halt));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Quote));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Resume));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingLockOut));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingFreeze));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Close));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ExtendedTradingCloseEnd));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::End));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet login{};
    login.fields.username.set("MAKER1");
    login.fields.password.set("maker10000");
    login.fields.requested_session.set("");
    login.fields.requested_sequence_number.set("0");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message order{};
    order.fields.user_ref_num.set(7);
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>('B'));
    order.fields.quantity.set(100);
    order.fields.price.set(10000);
    order.fields.symbol.set("ZVZZT");
    order.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(order.fields.time_in_force.get().value())>>('0'));
    order.fields.display.set(static_cast<std::remove_cvref_t<decltype(order.fields.display.get().value())>>('Y'));
    order.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.cross_type.get().value())>>('N'));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    // Refused by the day, and so accepted as done, which closes the order, as the venue answers a refusal by its phase.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    const auto* refused = entry::order_accepted_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<char>(refused->fields.order_state.get().value()), 'D');
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    // Nothing reached the book.
    BOOST_CHECK_EQUAL(traded, 0u);
    BOOST_CHECK_EQUAL(rested, 0u);
}

// An order held for the Opening cross is filled in it, and the client is told the cross it filled in.
BOOST_AUTO_TEST_CASE(VerifyCrossFillIsFlaggedWithItsCross) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("MAKER1", "maker10000");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [](const sim::ipc_ns::order_canceled_message&) {},
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::order_reduced_message&) {},
        [](const sim::ipc_ns::cancel_pending_message&) {},
        [](const sim::ipc_ns::reduce_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::price_test_message&) {},
        [&](const sim::ipc_ns::instrument_message& l) { gateway.on_event(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };
    // The venue's instruments, as its store says them and the engine says each on: a gateway takes nothing before.
    sim::components::Store store([&](std::size_t, const char* b, std::size_t n) { event_emit(b, n); }, sim::components::listed("../../instruments/Nasdaq.NsmEquities.ini", { "ZVZZT ZWZZT ZXZZT" }));
    store.step();

    // Every change the day is declared with up to the one that ends the Opening cross, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningLockIn));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningLockOut));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningLate));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet login{};
    login.fields.username.set("MAKER1");
    login.fields.password.set("maker10000");
    login.fields.requested_session.set("");
    login.fields.requested_sequence_number.set("0");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message order{};
    order.fields.user_ref_num.set(7);
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>('B'));
    order.fields.quantity.set(100);
    order.fields.price.set(10000);
    order.fields.symbol.set("ZVZZT");
    order.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(order.fields.time_in_force.get().value())>>('0'));
    order.fields.display.set(static_cast<std::remove_cvref_t<decltype(order.fields.display.get().value())>>('Y'));
    order.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.cross_type.get().value())>>('N'));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    // Accepted at the gateway, then held for the cross.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    // An order of the engine's own for it to cross against.
    engine.day().on_new_order(matching::Order{ 99, matching::Side::Sell, 10000, 40 });
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* filled = entry::order_executed_message::parse(answer(2));
    BOOST_CHECK_EQUAL(filled->fields.user_ref_num.get().value(), 7u);
    BOOST_CHECK_EQUAL(filled->fields.quantity.get().value(), 40u);
    BOOST_CHECK_EQUAL(static_cast<char>(filled->fields.liquidity_flag.get().value()), 'O');
}

// The Opening auction collecting is asked what it would cross at, and says so.
BOOST_AUTO_TEST_CASE(VerifyCollectingAuctionIndicatesItsImbalance) {
    std::vector<sim::ipc_ns::imbalance_indicated_message> indicated;
    sim::IpcEventServer events(
        [](const sim::ipc_ns::trade_message&) {},
        [](const sim::ipc_ns::order_rested_message&) {},
        [](const sim::ipc_ns::order_canceled_message&) {},
        [](const sim::ipc_ns::order_accepted_message&) {},
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [&](const sim::ipc_ns::imbalance_indicated_message& i) { if (i.symbol.get_trimmed().value() != "ZVZZT") return; indicated.push_back(i); },
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::order_reduced_message&) {},
        [](const sim::ipc_ns::cancel_pending_message&) {},
        [](const sim::ipc_ns::reduce_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::price_test_message&) {},
        [](const sim::ipc_ns::instrument_message&) {},
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    // The day's question, framed onto the Ipc and served by the engine.
    const auto ask = [&] {
        std::string frame;
        auto emit = [&](const char* b, std::size_t n) { frame.assign(b, n); };
        sim::emit_imbalance_request(emit, matching::Cross::Opening);
        BOOST_REQUIRE(ipc_server.on_message(frame));
    };

    // Every change the day is declared with up to the one that starts collecting for the Opening auction, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

    // Nothing in the book: not enough orders to say a price.
    ask();
    BOOST_REQUIRE_EQUAL(indicated.size(), 1u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[0].imbalance_direction.get().value()), 'O');
    BOOST_CHECK_EQUAL(indicated[0].paired_quantity.get().value(), 0u);

    // A buy of 100 and a sell of 40 at one price: 40 pair there, and 60 buyers are left over.
    engine.day().on_new_order(matching::Order{ 1, matching::Side::Buy, 10000, 100 });
    engine.day().on_new_order(matching::Order{ 2, matching::Side::Sell, 10000, 40 });
    ask();
    BOOST_REQUIRE_EQUAL(indicated.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[1].cross.get().value()), 'O');
    BOOST_CHECK_EQUAL(indicated[1].price.get().value(), 10000);
    BOOST_CHECK_EQUAL(indicated[1].paired_quantity.get().value(), 40u);
    BOOST_CHECK_EQUAL(indicated[1].imbalance_quantity.get().value(), 60u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[1].imbalance_direction.get().value()), 'B');
}

// An operator's Halt for LUDP of ZWZZT is asked about as the schedule asks about its own: after 1 s, then every 1 s;
// its Resume of ZWZZT asks no more; a Halt for T1 of every day, whose reason no stage names, is not asked about until its Quote for T3 of every day.
BOOST_AUTO_TEST_CASE(VerifyOperatorChangeIsAskedAboutAsScheduled) {
    std::size_t asked = 0;   // the Imbalance Requests the schedule has put in order
    auto emit = [&](const char* b, std::size_t n) { if (n > 2 && b[2] == static_cast<char>(sim::IpcType::ImbalanceRequest)) ++asked; };
    sim::components::Schedule<decltype(emit)> day(emit);
    using Day = decltype(day);
    Day::Offs off{};
    off.fill(true);   // no scheduled change: only the operator's are made
    day.off(off);
    day.serve(Day::Times{}, std::chrono::system_clock::now());
    // The day `ms` milliseconds old: served from that long ago, as a served day carries on from when it began. Moved on a
    // tenth of a second at a time, the schedule stepped at each until nothing more is due.
    std::int64_t now = 0;
    sim::clock::start_day(std::chrono::system_clock::now());
    const auto until = [&](std::int64_t ms) { while (now < ms) { now += 100; sim::clock::start_day(std::chrono::system_clock::now() - std::chrono::milliseconds(now)); while (day.step()) {} } return asked; };

    day.make(sim::requested(sim::PhaseChange::Halt), "LUDP", "ZWZZT");
    BOOST_CHECK_EQUAL(until(900), 0u);   // not yet: asked 1 s after it
    const std::size_t each = until(1000);   // asked: of each day it was made in
    BOOST_REQUIRE_GT(each, 0u);
    BOOST_CHECK_EQUAL(until(2000), 2 * each);
    BOOST_CHECK_EQUAL(until(3000), 3 * each);

    day.make(sim::requested(sim::PhaseChange::Halt), "T1", "ZWZZT");   // goes on: a Halt no stage starts from
    BOOST_CHECK_EQUAL(until(4000), 4 * each);
    day.make(sim::requested(sim::PhaseChange::Resume), "", "ZWZZT");
    BOOST_CHECK_EQUAL(until(7000), 4 * each);   // asked no more

    day.make(sim::requested(sim::PhaseChange::Halt), "T1", "");
    BOOST_CHECK_EQUAL(until(11000), 4 * each);   // not told: no stage names T1

    day.make(sim::requested(sim::PhaseChange::Quote), "T3", "");
    BOOST_CHECK_EQUAL(until(11900), 4 * each);
    BOOST_CHECK_GT(until(12000), 4 * each);   // told, 1 s after it
}

