#define BOOST_TEST_MODULE sim_tests
#include <boost/test/included/unit_test.hpp>

#include <charconv>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
#include "MatchingEngine.hpp"
#include "external/orderentry-fix/v3.12/FixWire.hpp"
#include "protocols/orderentry/FixAcceptor.hpp"
#include <algorithm>
#include <functional>
#include <string>
#include <type_traits>
#include "protocols/replay/deepsnap/ReplayServer.hpp"
#include "protocols/replay/deepsnap/SnapClient.hpp"
#include "protocols/replay/topssnap/ReplayServer.hpp"
#include "protocols/replay/topssnap/SnapClient.hpp"
#include "protocols/replay/deepplussnap/ReplayServer.hpp"
#include "protocols/replay/deepplussnap/SnapClient.hpp"
#include <chrono>
#include <functional>
#include <string>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>
#include "protocols/replay/deepgapfill/ReplayServer.hpp"
#include "protocols/replay/deepgapfill/GapFillClient.hpp"
#include "protocols/replay/topsgapfill/ReplayServer.hpp"
#include "protocols/replay/topsgapfill/GapFillClient.hpp"
#include "protocols/replay/deepplusgapfill/ReplayServer.hpp"
#include "protocols/replay/deepplusgapfill/GapFillClient.hpp"
#include <chrono>
#include "schedule/Schedule.hpp"
#include "external/tops-iextp/v1.66/messages/application/SystemEventMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/SecurityDirectoryMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/TradingStatusMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/RetailLiquidityIndicatorMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/SystemEventMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/SecurityDirectoryMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/TradingStatusMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/RetailLiquidityIndicatorMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/SystemEventMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/SecurityDirectoryMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/TradingStatusMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/RetailLiquidityIndicatorMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PriceTestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/BookRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/BookOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/BookEndMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/HeartbeatMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/BreakTradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/AdjustScheduleMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/MakeChangeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ClockMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/InstrumentMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ExchangeStateAskedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ExchangeStateStartMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ExchangeStateRestrictionMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ExchangeStateEndMessage.hpp"
#include "protocols/ipc/IpcBus.hpp"

using namespace iexequities::order_entry;

// --- Matching engine ---

BOOST_AUTO_TEST_CASE(matching_crosses_and_generates_trade) {
    int trades = 0;
    matching::Trade last{};
    matching::MatchingEngine engine(
        [&](const matching::Trade& t) { ++trades; last = t; },
        [](const matching::Order&) {});

    engine.on_new_order({1, matching::Side::Sell, 100, 50});   // resting ask @100
    engine.on_new_order({2, matching::Side::Buy,  100, 50});   // marketable buy crosses

    BOOST_CHECK_EQUAL(trades, 1);
    BOOST_CHECK_EQUAL(last.price, 100);
    BOOST_CHECK_EQUAL(last.qty, 50u);
    BOOST_CHECK_EQUAL(last.aggressor_id, 2u);
    BOOST_CHECK_EQUAL(last.resting_id, 1u);
}

BOOST_AUTO_TEST_CASE(matching_rests_when_no_cross) {
    int trades = 0, rests = 0;
    matching::MatchingEngine engine(
        [&](const matching::Trade&) { ++trades; },
        [&](const matching::Order&) { ++rests; });

    engine.on_new_order({1, matching::Side::Buy, 99, 10});     // no ask to cross -> rests
    BOOST_CHECK_EQUAL(trades, 0);
    BOOST_CHECK_EQUAL(rests, 1);
}

BOOST_AUTO_TEST_CASE(matching_cancel_removes_resting_order) {
    matching::MatchingEngine engine(
        [](const matching::Trade&) {},
        [](const matching::Order&) {});

    engine.on_new_order({7, matching::Side::Buy, 99, 10});     // rests
    BOOST_CHECK(engine.on_cancel(7));                          // found + removed
    BOOST_CHECK(!engine.on_cancel(7));                         // gone
}

// --- FIX wire codec (encode/decode round-trip) ---

BOOST_AUTO_TEST_CASE(fix_wire_new_order_round_trip) {
    NewOrderSingle out{};
    out.side      = Side{'1'};
    out.price     = Price{100.25};
    out.order_qty = OrderQty{25.0};
    out.cl_ord_id = ClOrdID{std::string_view{"42"}};

    char body[512];
    std::size_t n = encode(out, body);

    NewOrderSingle in{};
    BOOST_REQUIRE(decode(std::string_view(body, n), in));
    BOOST_CHECK_EQUAL(in.side.get(), '1');
    BOOST_CHECK_CLOSE(in.price.get(), 100.25, 1e-6);
    BOOST_CHECK_CLOSE(in.order_qty.get(), 25.0, 1e-6);
    BOOST_CHECK_EQUAL(in.cl_ord_id.get(), std::string_view{"42"});
}
// --- FIX session replay (ResendRequest -> PossDup replay), as the acceptor's chart has it ---

namespace {
struct ResendHandler {
    bool login(std::string_view, std::string_view, std::string&) { return true; }
    void message(std::string_view, std::string_view) {}
    void logout() {}
};
}

// A stream that is not FIX, or whose BodyLength is none a frame can have: the session says so, and its owner closes it.
BOOST_AUTO_TEST_CASE(VerifyStreamThatCannotBeFramedEndsItsConnection) {
    auto transport = [](const char*, std::size_t) {};
    for (const std::string& unread : { std::string(64, '\0'), std::string("8=FIX.4.2\x01" "9=-1\x01" "35=A\x01"), std::string("8=FIX.4.2\x01" "9=4294967295\x01" "35=A\x01") }) {
        Acceptor<decltype(transport), ResendHandler> session(AcceptorConfig{ "FIX.4.2", "SIM" }, transport, ResendHandler{});
        BOOST_CHECK(!session.on_bytes(unread.data(), unread.size(), 0));
    }
}

BOOST_AUTO_TEST_CASE(fix_acceptor_replays_on_resend_request) {
    unsigned sent = 0, replayed = 0;
    auto transport = [&](const char* b, std::size_t n) {
        ++sent;
        if (std::string_view(b, n).find("\x01" "43=Y") != std::string_view::npos) ++replayed;
    };
    Acceptor<decltype(transport), ResendHandler> session(AcceptorConfig{ "FIX.4.2", "SIM" }, transport, ResendHandler{});

    BOOST_REQUIRE(session.on_message("8=FIX.4.2\x01" "35=A\x01" "34=1\x01" "49=TRADER\x01" "56=SIM\x01" "108=30\x01", 0));   // answered: seq 1
    BOOST_REQUIRE(session.in_logged_on());
    session.message("8", "37=1\x01", 0);   // seq 2
    session.message("8", "37=2\x01", 0);   // seq 3

    BOOST_REQUIRE(session.on_message("8=FIX.4.2\x01" "35=2\x01" "34=2\x01" "7=2\x01" "16=3\x01", 0));   // ResendRequest 2..3

    BOOST_CHECK_EQUAL(sent, 5u);        // 3 originals + 2 replays
    BOOST_CHECK_EQUAL(replayed, 2u);    // seqs 2 and 3, flagged PossDup
}
// --- FIX logon refused, with the handler's reason as the chart has it ---

namespace {
struct RefusingHandler {
    std::string reason;
    bool login(std::string_view, std::string_view, std::string& refusal) { refusal = reason; return false; }
    void message(std::string_view, std::string_view) {}
    void logout() {}
};
}

BOOST_AUTO_TEST_CASE(fix_acceptor_refuses_a_logon_with_its_reason) {
    std::string written;
    auto transport = [&](const char* b, std::size_t n) { written.assign(b, n); };
    Acceptor<decltype(transport), RefusingHandler> session(AcceptorConfig{ "FIX.4.2", "SIM" }, transport, RefusingHandler{ "credentials not recognised" });

    session.on_message("8=FIX.4.2\x01" "35=A\x01" "34=1\x01" "49=TRADER\x01" "56=SIM\x01" "108=30\x01", 0);

    BOOST_CHECK(written.find("\x01" "35=5\x01") != std::string::npos);
    BOOST_CHECK(written.find("\x01" "58=credentials not recognised\x01") != std::string::npos);
    BOOST_CHECK(session.ended());
}

BOOST_AUTO_TEST_CASE(fix_acceptor_refuses_a_logon_without_a_reason) {
    std::string written;
    auto transport = [&](const char* b, std::size_t n) { written.assign(b, n); };
    Acceptor<decltype(transport), RefusingHandler> session(AcceptorConfig{ "FIX.4.2", "SIM" }, transport, RefusingHandler{});

    session.on_message("8=FIX.4.2\x01" "35=A\x01" "34=1\x01" "49=TRADER\x01" "56=SIM\x01" "108=30\x01", 0);

    BOOST_CHECK(written.find("\x01" "35=5\x01") != std::string::npos);
    BOOST_CHECK(written.find("\x01" "58=") == std::string::npos);
    BOOST_CHECK(session.ended());
}
// --- FIX logon for another target, refused by the session before its handler is asked ---

namespace {
struct CountingHandler {
    int* asked;
    bool login(std::string_view, std::string_view, std::string&) { ++*asked; return true; }
    void message(std::string_view, std::string_view) {}
    void logout() {}
};
}

BOOST_AUTO_TEST_CASE(fix_acceptor_refuses_a_logon_for_another_target) {
    std::string written;
    int asked = 0;
    auto transport = [&](const char* b, std::size_t n) { written.assign(b, n); };
    Acceptor<decltype(transport), CountingHandler> session(AcceptorConfig{ "FIX.4.2", "SIM" }, transport, CountingHandler{ &asked });

    session.on_message("8=FIX.4.2\x01" "35=A\x01" "34=1\x01" "49=TRADER\x01" "56=ELSEWHERE\x01" "108=30\x01", 0);

    BOOST_CHECK(written.find("\x01" "35=5\x01") != std::string::npos);
    BOOST_CHECK(session.ended());
    BOOST_CHECK_EQUAL(asked, 0);
}
// --- Snapshots asked by a request answered with a Start: what each serves, as a client of its own reads it ---

namespace {
// A field written as its type holds it.
template <typename Field, typename Value>
void started_put(Field& field, Value value) { field.set(static_cast<std::remove_cvref_t<decltype(field.get().value())>>(value)); }
// What a connection is sent, appended as it is written.
struct started_received {
    std::string* into;
    void operator()(const char* bytes, std::size_t length) const { into->append(bytes, length); }
};
}

// DeepSnap: one message of each kind its snapshot keeps the latest of - security_directory_message, system_event_message, trading_status_message, security_event_message, operational_halt_status_message, short_sale_price_test_status_message, official_price_message, retail_liquidity_indicator_message -
// served as a Start saying every byte of the response, each message whole in a Data, and an End saying the last.
BOOST_AUTO_TEST_CASE(VerifyDeepSnapServesStartDataEnd) {
    sim::replay::deepsnap::Server<std::function<void(const char*, std::size_t)>> service("");
    std::vector<std::string> published;
    auto publish = [&](const auto& message) {
        published.emplace_back(reinterpret_cast<const char*>(&message), sizeof message);
        service.on_message(reinterpret_cast<const char*>(&message), sizeof message);
    };
    publish(::iex::iexequities::deep::iextp::v1_08::security_directory_message{});
    publish(::iex::iexequities::deep::iextp::v1_08::system_event_message{});
    publish(::iex::iexequities::deep::iextp::v1_08::trading_status_message{});
    publish(::iex::iexequities::deep::iextp::v1_08::security_event_message{});
    publish(::iex::iexequities::deep::iextp::v1_08::operational_halt_status_message{});
    publish(::iex::iexequities::deep::iextp::v1_08::short_sale_price_test_status_message{});
    publish(::iex::iexequities::deep::iextp::v1_08::official_price_message{});
    publish(::iex::iexequities::deep::iextp::v1_08::retail_liquidity_indicator_message{});

    struct watcher {
        std::vector<char> kinds;   // s start, d data, e end, r refused, in the order told
        std::uint64_t length = 0, bytes = 0, number = 0;
        std::vector<std::string> data;
        void refused(long long, std::string_view frame) { kinds.push_back('r'); bytes += frame.size(); }
        void started(std::uint64_t whole, std::string_view frame) { kinds.push_back('s'); length = whole; bytes += frame.size(); }
        void message(std::string_view frame) { kinds.push_back('d'); data.emplace_back(frame); bytes += frame.size(); }
        void ended(std::uint64_t last, std::string_view frame) { kinds.push_back('e'); number = last; bytes += frame.size(); }
    };
    watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::deepsnap::snap::Client<decltype(to_service), watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream());
    service.pump();
    service.disconnect(session);

    BOOST_REQUIRE_EQUAL(watched.kinds.size(), 10u);
    BOOST_CHECK_EQUAL(watched.kinds.front(), 's');
    BOOST_CHECK_EQUAL(watched.kinds.back(), 'e');
    BOOST_CHECK_EQUAL(watched.length, watched.bytes);
    BOOST_CHECK_EQUAL(watched.number, 8u);
    // Each message published is carried whole, once, at the end of a Data of its own.
    BOOST_REQUIRE_EQUAL(watched.data.size(), 8u);
    for (const auto& frame : watched.data) {
        const auto carried = std::find_if(published.begin(), published.end(), [&](const std::string& message) { return frame.size() > message.size() && frame.ends_with(message); });
        BOOST_REQUIRE(carried != published.end());
        published.erase(carried);
    }
    BOOST_CHECK(published.empty());
}

// DeepSnap: a frame that is not its request is refused 'U', another stream 'S', a message not yet published 'R';
// each is answered by the refusal alone.
BOOST_AUTO_TEST_CASE(VerifyDeepSnapRefusesWhatItDoesNotServe) {
    sim::replay::deepsnap::Server<std::function<void(const char*, std::size_t)>> service("");
    { const ::iex::iexequities::deep::iextp::v1_08::security_directory_message message{}; service.on_message(reinterpret_cast<const char*>(&message), sizeof message); }
    // What a connection sending these bytes is answered, frame by frame as the service's model frames it.
    auto answered = [&](const char* bytes, std::size_t length) {
        std::string received;
        const auto session = service.connect([&](const char* b, std::size_t n) { received.append(b, n); });
        service.on_bytes(session, bytes, length);
        service.pump();
        service.disconnect(session);
        return received;
    };
    auto refused = [&](const std::string& received, long long reason) {
        BOOST_REQUIRE_GT(received.size(), 2u);
        BOOST_CHECK_EQUAL(received[2], 'e');
        const auto& r = *::iex::iexequities::deep::snap::v1_6::error_response_message::parse(reinterpret_cast<const std::byte*>(received.data()));
        BOOST_CHECK_EQUAL(static_cast<long long>(r.fields.reject_reason_code.get().value()), reason);
        BOOST_CHECK_EQUAL(received.size(), std::size_t(static_cast<std::size_t>(::iex::iexequities::deep::snap::v1_6::message_header::parse(reinterpret_cast<const std::byte*>(received.data()))->message_length.get().value()) + 2));   // the refusal alone
    };
    auto ask = [&](std::uint64_t stream, std::uint64_t minimum, bool kind) {
        ::iex::iexequities::deep::snap::v1_6::snapshot_request_message asking{};
        started_put(asking.fields.session_id, stream);
        started_put(asking.fields.minimum_sequence_number, minimum);
        std::string bytes(reinterpret_cast<const char*>(&asking), sizeof asking);
        if (!kind) bytes[2] = '?';   // not its request
        return answered(bytes.data(), bytes.size());
    };

    refused(ask(service.stream(), 0, false), 'U');
    refused(ask(service.stream() + 1, 0, true), 'S');
    refused(ask(service.stream(), service.seen() + 1, true), 'R');
}

// DeepSnap: a request sent while the one before it is served is refused 'E', and the one before served still.
BOOST_AUTO_TEST_CASE(VerifyDeepSnapRefusesARequestWhileAnotherIsServed) {
    std::string received;
    sim::replay::deepsnap::Server<started_received> service("");
    { const ::iex::iexequities::deep::iextp::v1_08::security_directory_message message{}; service.on_message(reinterpret_cast<const char*>(&message), sizeof message); }
    const auto session = service.connect(started_received{ &received });
    ::iex::iexequities::deep::snap::v1_6::snapshot_request_message asking{};
    started_put(asking.fields.session_id, service.stream());
    // Two requests in one read: the second arrives while the first is served.
    std::string twice(reinterpret_cast<const char*>(&asking), sizeof asking);
    twice += twice;
    service.on_bytes(session, twice.data(), twice.size());
    service.pump();
    service.disconnect(session);

    BOOST_REQUIRE_GT(received.size(), 2u);
    BOOST_CHECK_EQUAL(received[2], 'e');
    const auto& r = *::iex::iexequities::deep::snap::v1_6::error_response_message::parse(reinterpret_cast<const std::byte*>(received.data()));
    BOOST_CHECK_EQUAL(static_cast<long long>(r.fields.reject_reason_code.get().value()), static_cast<long long>('E'));
    const std::size_t refused = std::size_t(static_cast<std::size_t>(::iex::iexequities::deep::snap::v1_6::message_header::parse(reinterpret_cast<const std::byte*>(received.data()))->message_length.get().value()) + 2);
    // The first served: its Start next.
    BOOST_REQUIRE_GT(received.size(), refused + 2u);
    BOOST_CHECK_EQUAL(received[refused + 2], 's');
}

// TopsSnap: one message of each kind its snapshot keeps the latest of - security_directory_message, system_event_message, trading_status_message, operational_halt_status_message, short_sale_price_test_status_message, official_price_message, quote_update_message, retail_liquidity_indicator_message -
// served as a Start saying every byte of the response, each message whole in a Data, and an End saying the last.
BOOST_AUTO_TEST_CASE(VerifyTopsSnapServesStartDataEnd) {
    sim::replay::topssnap::Server<std::function<void(const char*, std::size_t)>> service("");
    std::vector<std::string> published;
    auto publish = [&](const auto& message) {
        published.emplace_back(reinterpret_cast<const char*>(&message), sizeof message);
        service.on_message(reinterpret_cast<const char*>(&message), sizeof message);
    };
    publish(::iex::iexequities::tops::iextp::v1_66::security_directory_message{});
    publish(::iex::iexequities::tops::iextp::v1_66::system_event_message{});
    publish(::iex::iexequities::tops::iextp::v1_66::trading_status_message{});
    publish(::iex::iexequities::tops::iextp::v1_66::operational_halt_status_message{});
    publish(::iex::iexequities::tops::iextp::v1_66::short_sale_price_test_status_message{});
    publish(::iex::iexequities::tops::iextp::v1_66::official_price_message{});
    publish(::iex::iexequities::tops::iextp::v1_66::quote_update_message{});
    publish(::iex::iexequities::tops::iextp::v1_66::retail_liquidity_indicator_message{});

    struct watcher {
        std::vector<char> kinds;   // s start, d data, e end, r refused, in the order told
        std::uint64_t length = 0, bytes = 0, number = 0;
        std::vector<std::string> data;
        void refused(long long, std::string_view frame) { kinds.push_back('r'); bytes += frame.size(); }
        void started(std::uint64_t whole, std::string_view frame) { kinds.push_back('s'); length = whole; bytes += frame.size(); }
        void message(std::string_view frame) { kinds.push_back('d'); data.emplace_back(frame); bytes += frame.size(); }
        void ended(std::uint64_t last, std::string_view frame) { kinds.push_back('e'); number = last; bytes += frame.size(); }
    };
    watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::topssnap::snap::Client<decltype(to_service), watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream());
    service.pump();
    service.disconnect(session);

    BOOST_REQUIRE_EQUAL(watched.kinds.size(), 10u);
    BOOST_CHECK_EQUAL(watched.kinds.front(), 's');
    BOOST_CHECK_EQUAL(watched.kinds.back(), 'e');
    BOOST_CHECK_EQUAL(watched.length, watched.bytes);
    BOOST_CHECK_EQUAL(watched.number, 8u);
    // Each message published is carried whole, once, at the end of a Data of its own.
    BOOST_REQUIRE_EQUAL(watched.data.size(), 8u);
    for (const auto& frame : watched.data) {
        const auto carried = std::find_if(published.begin(), published.end(), [&](const std::string& message) { return frame.size() > message.size() && frame.ends_with(message); });
        BOOST_REQUIRE(carried != published.end());
        published.erase(carried);
    }
    BOOST_CHECK(published.empty());
}

// TopsSnap: a frame that is not its request is refused 'U', another stream 'S', a message not yet published 'R';
// each is answered by the refusal alone.
BOOST_AUTO_TEST_CASE(VerifyTopsSnapRefusesWhatItDoesNotServe) {
    sim::replay::topssnap::Server<std::function<void(const char*, std::size_t)>> service("");
    { const ::iex::iexequities::tops::iextp::v1_66::security_directory_message message{}; service.on_message(reinterpret_cast<const char*>(&message), sizeof message); }
    // What a connection sending these bytes is answered, frame by frame as the service's model frames it.
    auto answered = [&](const char* bytes, std::size_t length) {
        std::string received;
        const auto session = service.connect([&](const char* b, std::size_t n) { received.append(b, n); });
        service.on_bytes(session, bytes, length);
        service.pump();
        service.disconnect(session);
        return received;
    };
    auto refused = [&](const std::string& received, long long reason) {
        BOOST_REQUIRE_GT(received.size(), 2u);
        BOOST_CHECK_EQUAL(received[2], 'e');
        const auto& r = *::iex::iexequities::tops::snap::v1_6::error_response_message::parse(reinterpret_cast<const std::byte*>(received.data()));
        BOOST_CHECK_EQUAL(static_cast<long long>(r.fields.reject_reason_code.get().value()), reason);
        BOOST_CHECK_EQUAL(received.size(), std::size_t(static_cast<std::size_t>(::iex::iexequities::tops::snap::v1_6::message_header::parse(reinterpret_cast<const std::byte*>(received.data()))->message_length.get().value()) + 2));   // the refusal alone
    };
    auto ask = [&](std::uint64_t stream, std::uint64_t minimum, bool kind) {
        ::iex::iexequities::tops::snap::v1_6::snapshot_request_message asking{};
        started_put(asking.fields.session_id, stream);
        started_put(asking.fields.minimum_sequence_number, minimum);
        std::string bytes(reinterpret_cast<const char*>(&asking), sizeof asking);
        if (!kind) bytes[2] = '?';   // not its request
        return answered(bytes.data(), bytes.size());
    };

    refused(ask(service.stream(), 0, false), 'U');
    refused(ask(service.stream() + 1, 0, true), 'S');
    refused(ask(service.stream(), service.seen() + 1, true), 'R');
}

// TopsSnap: a request sent while the one before it is served is refused 'E', and the one before served still.
BOOST_AUTO_TEST_CASE(VerifyTopsSnapRefusesARequestWhileAnotherIsServed) {
    std::string received;
    sim::replay::topssnap::Server<started_received> service("");
    { const ::iex::iexequities::tops::iextp::v1_66::security_directory_message message{}; service.on_message(reinterpret_cast<const char*>(&message), sizeof message); }
    const auto session = service.connect(started_received{ &received });
    ::iex::iexequities::tops::snap::v1_6::snapshot_request_message asking{};
    started_put(asking.fields.session_id, service.stream());
    // Two requests in one read: the second arrives while the first is served.
    std::string twice(reinterpret_cast<const char*>(&asking), sizeof asking);
    twice += twice;
    service.on_bytes(session, twice.data(), twice.size());
    service.pump();
    service.disconnect(session);

    BOOST_REQUIRE_GT(received.size(), 2u);
    BOOST_CHECK_EQUAL(received[2], 'e');
    const auto& r = *::iex::iexequities::tops::snap::v1_6::error_response_message::parse(reinterpret_cast<const std::byte*>(received.data()));
    BOOST_CHECK_EQUAL(static_cast<long long>(r.fields.reject_reason_code.get().value()), static_cast<long long>('E'));
    const std::size_t refused = std::size_t(static_cast<std::size_t>(::iex::iexequities::tops::snap::v1_6::message_header::parse(reinterpret_cast<const std::byte*>(received.data()))->message_length.get().value()) + 2);
    // The first served: its Start next.
    BOOST_REQUIRE_GT(received.size(), refused + 2u);
    BOOST_CHECK_EQUAL(received[refused + 2], 's');
}

// DeepPlusSnap: one message of each kind its snapshot keeps the latest of - security_directory_message, system_event_message, trading_status_message, security_event_message, operational_halt_status_message, short_sale_price_test_status_message, retail_liquidity_indicator_message -
// served as a Start saying every byte of the response, each message whole in a Data, and an End saying the last.
BOOST_AUTO_TEST_CASE(VerifyDeepPlusSnapServesStartDataEnd) {
    sim::replay::deepplussnap::Server<std::function<void(const char*, std::size_t)>> service("");
    std::vector<std::string> published;
    auto publish = [&](const auto& message) {
        published.emplace_back(reinterpret_cast<const char*>(&message), sizeof message);
        service.on_message(reinterpret_cast<const char*>(&message), sizeof message);
    };
    publish(::iex::iexequities::deepplus::iextp::v1_05::security_directory_message{});
    publish(::iex::iexequities::deepplus::iextp::v1_05::system_event_message{});
    publish(::iex::iexequities::deepplus::iextp::v1_05::trading_status_message{});
    publish(::iex::iexequities::deepplus::iextp::v1_05::security_event_message{});
    publish(::iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message{});
    publish(::iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message{});
    publish(::iex::iexequities::deepplus::iextp::v1_05::retail_liquidity_indicator_message{});

    struct watcher {
        std::vector<char> kinds;   // s start, d data, e end, r refused, in the order told
        std::uint64_t length = 0, bytes = 0, number = 0;
        std::vector<std::string> data;
        void refused(long long, std::string_view frame) { kinds.push_back('r'); bytes += frame.size(); }
        void started(std::uint64_t whole, std::string_view frame) { kinds.push_back('s'); length = whole; bytes += frame.size(); }
        void message(std::string_view frame) { kinds.push_back('d'); data.emplace_back(frame); bytes += frame.size(); }
        void ended(std::uint64_t last, std::string_view frame) { kinds.push_back('e'); number = last; bytes += frame.size(); }
    };
    watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::deepplussnap::snap::Client<decltype(to_service), watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream());
    service.pump();
    service.disconnect(session);

    BOOST_REQUIRE_EQUAL(watched.kinds.size(), 9u);
    BOOST_CHECK_EQUAL(watched.kinds.front(), 's');
    BOOST_CHECK_EQUAL(watched.kinds.back(), 'e');
    BOOST_CHECK_EQUAL(watched.length, watched.bytes);
    BOOST_CHECK_EQUAL(watched.number, 7u);
    // Each message published is carried whole, once, at the end of a Data of its own.
    BOOST_REQUIRE_EQUAL(watched.data.size(), 7u);
    for (const auto& frame : watched.data) {
        const auto carried = std::find_if(published.begin(), published.end(), [&](const std::string& message) { return frame.size() > message.size() && frame.ends_with(message); });
        BOOST_REQUIRE(carried != published.end());
        published.erase(carried);
    }
    BOOST_CHECK(published.empty());
}

// DeepPlusSnap: a frame that is not its request is refused 'U', another stream 'S', a message not yet published 'R';
// each is answered by the refusal alone.
BOOST_AUTO_TEST_CASE(VerifyDeepPlusSnapRefusesWhatItDoesNotServe) {
    sim::replay::deepplussnap::Server<std::function<void(const char*, std::size_t)>> service("");
    { const ::iex::iexequities::deepplus::iextp::v1_05::security_directory_message message{}; service.on_message(reinterpret_cast<const char*>(&message), sizeof message); }
    // What a connection sending these bytes is answered, frame by frame as the service's model frames it.
    auto answered = [&](const char* bytes, std::size_t length) {
        std::string received;
        const auto session = service.connect([&](const char* b, std::size_t n) { received.append(b, n); });
        service.on_bytes(session, bytes, length);
        service.pump();
        service.disconnect(session);
        return received;
    };
    auto refused = [&](const std::string& received, long long reason) {
        BOOST_REQUIRE_GT(received.size(), 2u);
        BOOST_CHECK_EQUAL(received[2], 'e');
        const auto& r = *::iex::iexequities::deepplus::snap::v1_06::error_response_message::parse(reinterpret_cast<const std::byte*>(received.data()));
        BOOST_CHECK_EQUAL(static_cast<long long>(r.fields.reject_reason_code.get().value()), reason);
        BOOST_CHECK_EQUAL(received.size(), std::size_t(static_cast<std::size_t>(::iex::iexequities::deepplus::snap::v1_06::message_header::parse(reinterpret_cast<const std::byte*>(received.data()))->message_length.get().value()) + 2));   // the refusal alone
    };
    auto ask = [&](std::uint64_t stream, std::uint64_t minimum, bool kind) {
        ::iex::iexequities::deepplus::snap::v1_06::snapshot_request_message asking{};
        started_put(asking.fields.session_id, stream);
        started_put(asking.fields.minimum_sequence_number, minimum);
        std::string bytes(reinterpret_cast<const char*>(&asking), sizeof asking);
        if (!kind) bytes[2] = '?';   // not its request
        return answered(bytes.data(), bytes.size());
    };

    refused(ask(service.stream(), 0, false), 'U');
    refused(ask(service.stream() + 1, 0, true), 'S');
    refused(ask(service.stream(), service.seen() + 1, true), 'R');
}

// DeepPlusSnap: a request sent while the one before it is served is refused 'E', and the one before served still.
BOOST_AUTO_TEST_CASE(VerifyDeepPlusSnapRefusesARequestWhileAnotherIsServed) {
    std::string received;
    sim::replay::deepplussnap::Server<started_received> service("");
    { const ::iex::iexequities::deepplus::iextp::v1_05::security_directory_message message{}; service.on_message(reinterpret_cast<const char*>(&message), sizeof message); }
    const auto session = service.connect(started_received{ &received });
    ::iex::iexequities::deepplus::snap::v1_06::snapshot_request_message asking{};
    started_put(asking.fields.session_id, service.stream());
    // Two requests in one read: the second arrives while the first is served.
    std::string twice(reinterpret_cast<const char*>(&asking), sizeof asking);
    twice += twice;
    service.on_bytes(session, twice.data(), twice.size());
    service.pump();
    service.disconnect(session);

    BOOST_REQUIRE_GT(received.size(), 2u);
    BOOST_CHECK_EQUAL(received[2], 'e');
    const auto& r = *::iex::iexequities::deepplus::snap::v1_06::error_response_message::parse(reinterpret_cast<const std::byte*>(received.data()));
    BOOST_CHECK_EQUAL(static_cast<long long>(r.fields.reject_reason_code.get().value()), static_cast<long long>('E'));
    const std::size_t refused = std::size_t(static_cast<std::size_t>(::iex::iexequities::deepplus::snap::v1_06::message_header::parse(reinterpret_cast<const std::byte*>(received.data()))->message_length.get().value()) + 2);
    // The first served: its Start next.
    BOOST_REQUIRE_GT(received.size(), refused + 2u);
    BOOST_CHECK_EQUAL(received[refused + 2], 's');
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

// DeepGapFill: the runs a request names, each served whole and in order in the Deep feed's packets, numbered, counted
// and offset as published, a further request on the connection served after them; then the session is over.
BOOST_AUTO_TEST_CASE(VerifyDeepGapFillServesTheRunsAskedAsPublished) {
    sim::replay::deepgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    sim::replay::deepgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream(), { { 5, 20 }, { 100, 250 } });
    reader.request(service.stream(), { { 260, 280 } });
    while (service.pump()) {}
    std::vector<std::uint64_t> served;
    for (const auto& packet : watched.packets) {
        BOOST_REQUIRE_GT(packet.count, 0u);
        BOOST_REQUIRE_LE(packet.first + packet.count - 1, published.size());
        BOOST_CHECK_EQUAL(packet.offset, offsets[packet.first - 1]);   // placed in the stream as its first message was published
        std::string carried;
        for (std::uint64_t number = packet.first; number < packet.first + packet.count; ++number) {
            carried += published[number - 1];
            served.push_back(number);
        }
        BOOST_CHECK(packet.frame.substr(sizeof(::iex::iexequities::iextpgapfill::tcp::v1_26::iextp_header)) == carried);   // the messages, as published
    }
    std::vector<std::uint64_t> asked;
    for (const auto& [from, to] : std::vector<std::pair<std::uint64_t, std::uint64_t>>{ { 5, 20 }, { 100, 250 }, { 260, 280 } })
        for (std::uint64_t number = from; number <= to; ++number) asked.push_back(number);
    BOOST_CHECK(served == asked);
    BOOST_CHECK_GT(watched.packets.size(), 2u);   // a packet holds one run's messages at most, and a run longer than a packet holds is cut
    BOOST_CHECK(service.ended(session));
}

// DeepGapFill: a request it does not serve is ignored and its session ended, nothing sent: each field it must hold, held otherwise,
// no run, a run from 0, a run ending before it begins, and runs that overlap or go back, in one request or over two.
BOOST_AUTO_TEST_CASE(VerifyDeepGapFillIgnoresAndClosesAnInvalidRequest) {
    sim::replay::deepgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    sim::replay::deepgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    service.disconnect(session);
    // A request as the client sends one, captured, changed by `change`, and sent on a connection of its own.
    auto refused = [&](const std::vector<std::pair<std::uint64_t, std::uint64_t>>& runs, const std::function<void(std::string&)>& change, const std::vector<std::pair<std::uint64_t, std::uint64_t>>& first = {}) {
        std::string sent;
        std::size_t asking = 0;
        auto capture = [&](const char* b, std::size_t n) { sent.assign(b, n); };
        sim::replay::deepgapfill::gapfill::Client<decltype(capture), retransmitted_watcher> writer(capture, watched);
        std::string received;
        asking = service.connect([&](const char* b, std::size_t n) { received.append(b, n); });
        if (!first.empty()) {
            writer.request(service.stream(), first);
            service.on_bytes(asking, sent.data(), sent.size());
            received.clear();
        }
        writer.request(service.stream(), runs);
        change(sent);
        service.on_bytes(asking, sent.data(), sent.size());
        while (service.pump()) {}
        BOOST_CHECK(received.empty());   // ignored: nothing sent
        BOOST_CHECK(service.ended(asking));   // and the session over
        service.disconnect(asking);
    };
    const auto as_sent = [](std::string&) {};
    auto request = [](std::string& bytes) -> ::iex::iexequities::iextpgapfill::tcp::v1_26::gap_fill_request_message& { return *::iex::iexequities::iextpgapfill::tcp::v1_26::gap_fill_request_message::parse(reinterpret_cast<std::byte*>(bytes.data())); };
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).session_id, service.stream() + 1); });   // another stream
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).version, 1 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).message_protocol_id, 32772 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).channel_id, 1 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).request_type, 1 + 1); });   // runs named other than by sequence number
    refused({}, as_sent);   // no run
    refused({ { 0, 10 } }, as_sent);   // a run from 0
    refused({ { 10, 9 } }, as_sent);   // a run ending before it begins
    refused({ { 1, 10 }, { 10, 20 } }, as_sent);   // runs that overlap
    refused({ { 20, 30 }, { 1, 10 } }, as_sent);   // runs that go back
    refused({ { 5, 15 } }, as_sent, { { 1, 10 } });   // a further request overlapping the first
}

// DeepGapFill: a run asking past what has been published is served on into what is published while it is served, and its
// session is over once the next message owed has not been published.
BOOST_AUTO_TEST_CASE(VerifyDeepGapFillFollowsPublicationUntilCaughtUp) {
    sim::replay::deepgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    publish(10000);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::deepgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream(), { { 1, 1000000 } });
    BOOST_REQUIRE(service.pump());   // a turn: not all of it
    BOOST_REQUIRE(!service.ended(session));
    publish(500);   // published while it is served
    while (service.pump()) {}
    std::vector<std::uint64_t> served;
    for (const auto& packet : watched.packets) {
        BOOST_REQUIRE_GT(packet.count, 0u);
        BOOST_REQUIRE_LE(packet.first + packet.count - 1, published.size());
        BOOST_CHECK_EQUAL(packet.offset, offsets[packet.first - 1]);   // placed in the stream as its first message was published
        std::string carried;
        for (std::uint64_t number = packet.first; number < packet.first + packet.count; ++number) {
            carried += published[number - 1];
            served.push_back(number);
        }
        BOOST_CHECK(packet.frame.substr(sizeof(::iex::iexequities::iextpgapfill::tcp::v1_26::iextp_header)) == carried);   // the messages, as published
    }
    BOOST_REQUIRE_EQUAL(served.size(), published.size());
    for (std::size_t at = 0; at < served.size(); ++at) BOOST_CHECK_EQUAL(served[at], at + 1);
    BOOST_CHECK(service.ended(session));   // caught up
}

// DeepGapFill: a connection that asks nothing is let go once 1 second(s) have passed, sent nothing.
BOOST_AUTO_TEST_CASE(VerifyDeepGapFillClosesWhenNothingIsAsked) {
    sim::replay::deepgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    publish(5);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::deepgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    service.tick();
    BOOST_CHECK(!service.ended(session));
    std::this_thread::sleep_for(std::chrono::seconds(1) + std::chrono::milliseconds(100));
    service.tick();
    BOOST_CHECK(service.ended(session));
    BOOST_CHECK(watched.packets.empty());
}

// TopsGapFill: the runs a request names, each served whole and in order in the Tops feed's packets, numbered, counted
// and offset as published, a further request on the connection served after them; then the session is over.
BOOST_AUTO_TEST_CASE(VerifyTopsGapFillServesTheRunsAskedAsPublished) {
    sim::replay::topsgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    sim::replay::topsgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream(), { { 5, 20 }, { 100, 250 } });
    reader.request(service.stream(), { { 260, 280 } });
    while (service.pump()) {}
    std::vector<std::uint64_t> served;
    for (const auto& packet : watched.packets) {
        BOOST_REQUIRE_GT(packet.count, 0u);
        BOOST_REQUIRE_LE(packet.first + packet.count - 1, published.size());
        BOOST_CHECK_EQUAL(packet.offset, offsets[packet.first - 1]);   // placed in the stream as its first message was published
        std::string carried;
        for (std::uint64_t number = packet.first; number < packet.first + packet.count; ++number) {
            carried += published[number - 1];
            served.push_back(number);
        }
        BOOST_CHECK(packet.frame.substr(sizeof(::iex::iexequities::iextpgapfill::tcp::v1_26::iextp_header)) == carried);   // the messages, as published
    }
    std::vector<std::uint64_t> asked;
    for (const auto& [from, to] : std::vector<std::pair<std::uint64_t, std::uint64_t>>{ { 5, 20 }, { 100, 250 }, { 260, 280 } })
        for (std::uint64_t number = from; number <= to; ++number) asked.push_back(number);
    BOOST_CHECK(served == asked);
    BOOST_CHECK_GT(watched.packets.size(), 2u);   // a packet holds one run's messages at most, and a run longer than a packet holds is cut
    BOOST_CHECK(service.ended(session));
}

// TopsGapFill: a request it does not serve is ignored and its session ended, nothing sent: each field it must hold, held otherwise,
// no run, a run from 0, a run ending before it begins, and runs that overlap or go back, in one request or over two.
BOOST_AUTO_TEST_CASE(VerifyTopsGapFillIgnoresAndClosesAnInvalidRequest) {
    sim::replay::topsgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    sim::replay::topsgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    service.disconnect(session);
    // A request as the client sends one, captured, changed by `change`, and sent on a connection of its own.
    auto refused = [&](const std::vector<std::pair<std::uint64_t, std::uint64_t>>& runs, const std::function<void(std::string&)>& change, const std::vector<std::pair<std::uint64_t, std::uint64_t>>& first = {}) {
        std::string sent;
        std::size_t asking = 0;
        auto capture = [&](const char* b, std::size_t n) { sent.assign(b, n); };
        sim::replay::topsgapfill::gapfill::Client<decltype(capture), retransmitted_watcher> writer(capture, watched);
        std::string received;
        asking = service.connect([&](const char* b, std::size_t n) { received.append(b, n); });
        if (!first.empty()) {
            writer.request(service.stream(), first);
            service.on_bytes(asking, sent.data(), sent.size());
            received.clear();
        }
        writer.request(service.stream(), runs);
        change(sent);
        service.on_bytes(asking, sent.data(), sent.size());
        while (service.pump()) {}
        BOOST_CHECK(received.empty());   // ignored: nothing sent
        BOOST_CHECK(service.ended(asking));   // and the session over
        service.disconnect(asking);
    };
    const auto as_sent = [](std::string&) {};
    auto request = [](std::string& bytes) -> ::iex::iexequities::iextpgapfill::tcp::v1_26::gap_fill_request_message& { return *::iex::iexequities::iextpgapfill::tcp::v1_26::gap_fill_request_message::parse(reinterpret_cast<std::byte*>(bytes.data())); };
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).session_id, service.stream() + 1); });   // another stream
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).version, 1 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).message_protocol_id, 32771 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).channel_id, 1 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).request_type, 1 + 1); });   // runs named other than by sequence number
    refused({}, as_sent);   // no run
    refused({ { 0, 10 } }, as_sent);   // a run from 0
    refused({ { 10, 9 } }, as_sent);   // a run ending before it begins
    refused({ { 1, 10 }, { 10, 20 } }, as_sent);   // runs that overlap
    refused({ { 20, 30 }, { 1, 10 } }, as_sent);   // runs that go back
    refused({ { 5, 15 } }, as_sent, { { 1, 10 } });   // a further request overlapping the first
}

// TopsGapFill: a run asking past what has been published is served on into what is published while it is served, and its
// session is over once the next message owed has not been published.
BOOST_AUTO_TEST_CASE(VerifyTopsGapFillFollowsPublicationUntilCaughtUp) {
    sim::replay::topsgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    publish(10000);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::topsgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream(), { { 1, 1000000 } });
    BOOST_REQUIRE(service.pump());   // a turn: not all of it
    BOOST_REQUIRE(!service.ended(session));
    publish(500);   // published while it is served
    while (service.pump()) {}
    std::vector<std::uint64_t> served;
    for (const auto& packet : watched.packets) {
        BOOST_REQUIRE_GT(packet.count, 0u);
        BOOST_REQUIRE_LE(packet.first + packet.count - 1, published.size());
        BOOST_CHECK_EQUAL(packet.offset, offsets[packet.first - 1]);   // placed in the stream as its first message was published
        std::string carried;
        for (std::uint64_t number = packet.first; number < packet.first + packet.count; ++number) {
            carried += published[number - 1];
            served.push_back(number);
        }
        BOOST_CHECK(packet.frame.substr(sizeof(::iex::iexequities::iextpgapfill::tcp::v1_26::iextp_header)) == carried);   // the messages, as published
    }
    BOOST_REQUIRE_EQUAL(served.size(), published.size());
    for (std::size_t at = 0; at < served.size(); ++at) BOOST_CHECK_EQUAL(served[at], at + 1);
    BOOST_CHECK(service.ended(session));   // caught up
}

// TopsGapFill: a connection that asks nothing is let go once 1 second(s) have passed, sent nothing.
BOOST_AUTO_TEST_CASE(VerifyTopsGapFillClosesWhenNothingIsAsked) {
    sim::replay::topsgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    publish(5);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::topsgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    service.tick();
    BOOST_CHECK(!service.ended(session));
    std::this_thread::sleep_for(std::chrono::seconds(1) + std::chrono::milliseconds(100));
    service.tick();
    BOOST_CHECK(service.ended(session));
    BOOST_CHECK(watched.packets.empty());
}

// DeepPlusGapFill: the runs a request names, each served whole and in order in the DeepPlus feed's packets, numbered, counted
// and offset as published, a further request on the connection served after them; then the session is over.
BOOST_AUTO_TEST_CASE(VerifyDeepPlusGapFillServesTheRunsAskedAsPublished) {
    sim::replay::deepplusgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    sim::replay::deepplusgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream(), { { 5, 20 }, { 100, 250 } });
    reader.request(service.stream(), { { 260, 280 } });
    while (service.pump()) {}
    std::vector<std::uint64_t> served;
    for (const auto& packet : watched.packets) {
        BOOST_REQUIRE_GT(packet.count, 0u);
        BOOST_REQUIRE_LE(packet.first + packet.count - 1, published.size());
        BOOST_CHECK_EQUAL(packet.offset, offsets[packet.first - 1]);   // placed in the stream as its first message was published
        std::string carried;
        for (std::uint64_t number = packet.first; number < packet.first + packet.count; ++number) {
            carried += published[number - 1];
            served.push_back(number);
        }
        BOOST_CHECK(packet.frame.substr(sizeof(::iex::iexequities::iextpgapfill::tcp::v1_26::iextp_header)) == carried);   // the messages, as published
    }
    std::vector<std::uint64_t> asked;
    for (const auto& [from, to] : std::vector<std::pair<std::uint64_t, std::uint64_t>>{ { 5, 20 }, { 100, 250 }, { 260, 280 } })
        for (std::uint64_t number = from; number <= to; ++number) asked.push_back(number);
    BOOST_CHECK(served == asked);
    BOOST_CHECK_GT(watched.packets.size(), 2u);   // a packet holds one run's messages at most, and a run longer than a packet holds is cut
    BOOST_CHECK(service.ended(session));
}

// DeepPlusGapFill: a request it does not serve is ignored and its session ended, nothing sent: each field it must hold, held otherwise,
// no run, a run from 0, a run ending before it begins, and runs that overlap or go back, in one request or over two.
BOOST_AUTO_TEST_CASE(VerifyDeepPlusGapFillIgnoresAndClosesAnInvalidRequest) {
    sim::replay::deepplusgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    sim::replay::deepplusgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    service.disconnect(session);
    // A request as the client sends one, captured, changed by `change`, and sent on a connection of its own.
    auto refused = [&](const std::vector<std::pair<std::uint64_t, std::uint64_t>>& runs, const std::function<void(std::string&)>& change, const std::vector<std::pair<std::uint64_t, std::uint64_t>>& first = {}) {
        std::string sent;
        std::size_t asking = 0;
        auto capture = [&](const char* b, std::size_t n) { sent.assign(b, n); };
        sim::replay::deepplusgapfill::gapfill::Client<decltype(capture), retransmitted_watcher> writer(capture, watched);
        std::string received;
        asking = service.connect([&](const char* b, std::size_t n) { received.append(b, n); });
        if (!first.empty()) {
            writer.request(service.stream(), first);
            service.on_bytes(asking, sent.data(), sent.size());
            received.clear();
        }
        writer.request(service.stream(), runs);
        change(sent);
        service.on_bytes(asking, sent.data(), sent.size());
        while (service.pump()) {}
        BOOST_CHECK(received.empty());   // ignored: nothing sent
        BOOST_CHECK(service.ended(asking));   // and the session over
        service.disconnect(asking);
    };
    const auto as_sent = [](std::string&) {};
    auto request = [](std::string& bytes) -> ::iex::iexequities::iextpgapfill::tcp::v1_26::gap_fill_request_message& { return *::iex::iexequities::iextpgapfill::tcp::v1_26::gap_fill_request_message::parse(reinterpret_cast<std::byte*>(bytes.data())); };
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).session_id, service.stream() + 1); });   // another stream
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).version, 1 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).message_protocol_id, 32773 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).channel_id, 1 + 1); });   // not as the feed's header holds it
    refused({ { 1, 10 } }, [&](std::string& bytes) { retransmitted_put(request(bytes).request_type, 1 + 1); });   // runs named other than by sequence number
    refused({}, as_sent);   // no run
    refused({ { 0, 10 } }, as_sent);   // a run from 0
    refused({ { 10, 9 } }, as_sent);   // a run ending before it begins
    refused({ { 1, 10 }, { 10, 20 } }, as_sent);   // runs that overlap
    refused({ { 20, 30 }, { 1, 10 } }, as_sent);   // runs that go back
    refused({ { 5, 15 } }, as_sent, { { 1, 10 } });   // a further request overlapping the first
}

// DeepPlusGapFill: a run asking past what has been published is served on into what is published while it is served, and its
// session is over once the next message owed has not been published.
BOOST_AUTO_TEST_CASE(VerifyDeepPlusGapFillFollowsPublicationUntilCaughtUp) {
    sim::replay::deepplusgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    publish(10000);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::deepplusgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.request(service.stream(), { { 1, 1000000 } });
    BOOST_REQUIRE(service.pump());   // a turn: not all of it
    BOOST_REQUIRE(!service.ended(session));
    publish(500);   // published while it is served
    while (service.pump()) {}
    std::vector<std::uint64_t> served;
    for (const auto& packet : watched.packets) {
        BOOST_REQUIRE_GT(packet.count, 0u);
        BOOST_REQUIRE_LE(packet.first + packet.count - 1, published.size());
        BOOST_CHECK_EQUAL(packet.offset, offsets[packet.first - 1]);   // placed in the stream as its first message was published
        std::string carried;
        for (std::uint64_t number = packet.first; number < packet.first + packet.count; ++number) {
            carried += published[number - 1];
            served.push_back(number);
        }
        BOOST_CHECK(packet.frame.substr(sizeof(::iex::iexequities::iextpgapfill::tcp::v1_26::iextp_header)) == carried);   // the messages, as published
    }
    BOOST_REQUIRE_EQUAL(served.size(), published.size());
    for (std::size_t at = 0; at < served.size(); ++at) BOOST_CHECK_EQUAL(served[at], at + 1);
    BOOST_CHECK(service.ended(session));   // caught up
}

// DeepPlusGapFill: a connection that asks nothing is let go once 1 second(s) have passed, sent nothing.
BOOST_AUTO_TEST_CASE(VerifyDeepPlusGapFillClosesWhenNothingIsAsked) {
    sim::replay::deepplusgapfill::Server<std::function<void(const char*, std::size_t)>> service("");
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
    publish(5);
    retransmitted_watcher watched;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
    sim::replay::deepplusgapfill::gapfill::Client<decltype(to_service), retransmitted_watcher> reader(to_service, watched);
    session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    service.tick();
    BOOST_CHECK(!service.ended(session));
    std::this_thread::sleep_for(std::chrono::seconds(1) + std::chrono::milliseconds(100));
    service.tick();
    BOOST_CHECK(service.ended(session));
    BOOST_CHECK(watched.packets.empty());
}

// An operator's Halt for T1 of every day is asked about as the schedule asks about its own: after 0 s, then every 1 s;
// its End of every day asks no more.
BOOST_AUTO_TEST_CASE(VerifyOperatorChangeIsAskedAboutAsScheduled) {
    std::size_t asked = 0;   // the Imbalance Requests the schedule has put in order
    auto emit = [&](const char* b, std::size_t n) { if (n > 2 && b[2] == static_cast<char>(sim::IpcType::ImbalanceRequest)) ++asked; };
    sim::components::Schedule<decltype(emit)> day(emit);
    using Day = decltype(day);
    Day::Offs off{};
    off.fill(true);   // no scheduled change: only the operator's are made
    day.off(off);
    day.serve(Day::Times{});
    // The day `ms` milliseconds old: served from that long ago, as a served day carries on from when it began. Moved on a
    // tenth of a second at a time, the schedule stepped at each until nothing more is due.
    std::int64_t now = 0;
    sim::clock::start_day(std::chrono::system_clock::now());
    const auto until = [&](std::int64_t ms) { while (now < ms) { now += 100; sim::clock::start_day(std::chrono::system_clock::now() - std::chrono::milliseconds(now)); while (day.step()) {} } return asked; };

    day.make(sim::requested(sim::PhaseChange::Halt), "T1", "");
    BOOST_CHECK_EQUAL(until(0), 0u);   // not yet: asked 0 s after it
    const std::size_t each = until(100);   // asked: of each day it was made in
    BOOST_REQUIRE_GT(each, 0u);
    BOOST_CHECK_EQUAL(until(1100), 2 * each);
    BOOST_CHECK_EQUAL(until(2100), 3 * each);

    day.make(sim::requested(sim::PhaseChange::End), "", "");
    BOOST_CHECK_EQUAL(until(5100), 3 * each);   // asked no more
}


// --- Tops feed messages ---
namespace tops_ns = iex::iexequities::tops::iextp::v1_66;

BOOST_AUTO_TEST_CASE(tops_system_event_message_encodes_type) {
    tops_ns::system_event_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(tops_ns::message_type::enum_type::system_event_message));
    BOOST_CHECK(sizeof m >= sizeof(tops_ns::message_header));
}

BOOST_AUTO_TEST_CASE(tops_security_directory_message_encodes_type) {
    tops_ns::security_directory_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(tops_ns::message_type::enum_type::security_directory_message));
    BOOST_CHECK(sizeof m >= sizeof(tops_ns::message_header));
}

BOOST_AUTO_TEST_CASE(tops_trading_status_message_encodes_type) {
    tops_ns::trading_status_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(tops_ns::message_type::enum_type::trading_status_message));
    BOOST_CHECK(sizeof m >= sizeof(tops_ns::message_header));
}

BOOST_AUTO_TEST_CASE(tops_retail_liquidity_indicator_message_encodes_type) {
    tops_ns::retail_liquidity_indicator_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(tops_ns::message_type::enum_type::retail_liquidity_indicator_message));
    BOOST_CHECK(sizeof m >= sizeof(tops_ns::message_header));
}


// --- Deep feed messages ---
namespace deep_ns = iex::iexequities::deep::iextp::v1_08;

BOOST_AUTO_TEST_CASE(deep_system_event_message_encodes_type) {
    deep_ns::system_event_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(deep_ns::message_type::enum_type::system_event_message));
    BOOST_CHECK(sizeof m >= sizeof(deep_ns::message_header));
}

BOOST_AUTO_TEST_CASE(deep_security_directory_message_encodes_type) {
    deep_ns::security_directory_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(deep_ns::message_type::enum_type::security_directory_message));
    BOOST_CHECK(sizeof m >= sizeof(deep_ns::message_header));
}

BOOST_AUTO_TEST_CASE(deep_trading_status_message_encodes_type) {
    deep_ns::trading_status_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(deep_ns::message_type::enum_type::trading_status_message));
    BOOST_CHECK(sizeof m >= sizeof(deep_ns::message_header));
}

BOOST_AUTO_TEST_CASE(deep_retail_liquidity_indicator_message_encodes_type) {
    deep_ns::retail_liquidity_indicator_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(deep_ns::message_type::enum_type::retail_liquidity_indicator_message));
    BOOST_CHECK(sizeof m >= sizeof(deep_ns::message_header));
}


// --- DeepPlus feed messages ---
namespace deepplus_ns = iex::iexequities::deepplus::iextp::v1_05;

BOOST_AUTO_TEST_CASE(deepplus_system_event_message_encodes_type) {
    deepplus_ns::system_event_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(deepplus_ns::message_type::enum_type::system_event_message));
    BOOST_CHECK(sizeof m >= sizeof(deepplus_ns::message_header));
}

BOOST_AUTO_TEST_CASE(deepplus_security_directory_message_encodes_type) {
    deepplus_ns::security_directory_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(deepplus_ns::message_type::enum_type::security_directory_message));
    BOOST_CHECK(sizeof m >= sizeof(deepplus_ns::message_header));
}

BOOST_AUTO_TEST_CASE(deepplus_trading_status_message_encodes_type) {
    deepplus_ns::trading_status_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(deepplus_ns::message_type::enum_type::trading_status_message));
    BOOST_CHECK(sizeof m >= sizeof(deepplus_ns::message_header));
}

BOOST_AUTO_TEST_CASE(deepplus_retail_liquidity_indicator_message_encodes_type) {
    deepplus_ns::retail_liquidity_indicator_message m{};
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&m);
    BOOST_CHECK_EQUAL(raw[2], static_cast<unsigned char>(deepplus_ns::message_type::enum_type::retail_liquidity_indicator_message));
    BOOST_CHECK(sizeof m >= sizeof(deepplus_ns::message_header));
}


// --- Exchange-internal Ipc messages ---
namespace ipc_ns = iex::iexequities::matchingengine::ipc::v2026;

BOOST_AUTO_TEST_CASE(ipc_price_test_message_compiles_and_parses) {
    ipc_ns::price_test_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::price_test_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_book_request_message_compiles_and_parses) {
    ipc_ns::book_request_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::book_request_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_book_order_message_compiles_and_parses) {
    ipc_ns::book_order_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::book_order_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_book_end_message_compiles_and_parses) {
    ipc_ns::book_end_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::book_end_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_heartbeat_message_compiles_and_parses) {
    ipc_ns::heartbeat_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::heartbeat_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_new_order_message_compiles_and_parses) {
    ipc_ns::new_order_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::new_order_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_cancel_order_message_compiles_and_parses) {
    ipc_ns::cancel_order_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::cancel_order_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_order_rested_message_compiles_and_parses) {
    ipc_ns::order_rested_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::order_rested_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_order_canceled_message_compiles_and_parses) {
    ipc_ns::order_canceled_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::order_canceled_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_order_reduced_message_compiles_and_parses) {
    ipc_ns::order_reduced_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::order_reduced_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_trade_message_compiles_and_parses) {
    ipc_ns::trade_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::trade_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_break_trade_message_compiles_and_parses) {
    ipc_ns::break_trade_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::break_trade_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_adjust_schedule_message_compiles_and_parses) {
    ipc_ns::adjust_schedule_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::adjust_schedule_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_make_change_message_compiles_and_parses) {
    ipc_ns::make_change_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::make_change_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_trade_broken_message_compiles_and_parses) {
    ipc_ns::trade_broken_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::trade_broken_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_order_accepted_message_compiles_and_parses) {
    ipc_ns::order_accepted_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::order_accepted_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_order_refused_message_compiles_and_parses) {
    ipc_ns::order_refused_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::order_refused_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_cancel_refused_message_compiles_and_parses) {
    ipc_ns::cancel_refused_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::cancel_refused_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_order_eliminated_message_compiles_and_parses) {
    ipc_ns::order_eliminated_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::order_eliminated_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_phase_request_message_compiles_and_parses) {
    ipc_ns::phase_request_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::phase_request_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_phase_announced_message_compiles_and_parses) {
    ipc_ns::phase_announced_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::phase_announced_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_cross_completed_message_compiles_and_parses) {
    ipc_ns::cross_completed_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::cross_completed_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_imbalance_request_message_compiles_and_parses) {
    ipc_ns::imbalance_request_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::imbalance_request_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_imbalance_indicated_message_compiles_and_parses) {
    ipc_ns::imbalance_indicated_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::imbalance_indicated_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_replace_order_message_compiles_and_parses) {
    ipc_ns::replace_order_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::replace_order_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_order_replaced_message_compiles_and_parses) {
    ipc_ns::order_replaced_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::order_replaced_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_clock_message_compiles_and_parses) {
    ipc_ns::clock_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::clock_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_instrument_message_compiles_and_parses) {
    ipc_ns::instrument_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::instrument_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_exchange_state_asked_message_compiles_and_parses) {
    ipc_ns::exchange_state_asked_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::exchange_state_asked_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_exchange_state_start_message_compiles_and_parses) {
    ipc_ns::exchange_state_start_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::exchange_state_start_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_exchange_state_restriction_message_compiles_and_parses) {
    ipc_ns::exchange_state_restriction_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::exchange_state_restriction_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

BOOST_AUTO_TEST_CASE(ipc_exchange_state_end_message_compiles_and_parses) {
    ipc_ns::exchange_state_end_message m{};
    auto* buffer = reinterpret_cast<std::byte*>(&m);
    BOOST_CHECK(ipc_ns::exchange_state_end_message::parse(buffer) == &m);
    BOOST_CHECK(sizeof m > 0u);
}

// Gateway -> engine over the Ipc bus: orders encode to framed ipc messages, the
// server decodes and drives the engine, and a cross generates a trade.
BOOST_AUTO_TEST_CASE(ipc_bus_round_trip_matches_and_cancels) {
    int trades = 0, rests = 0;
    matching::MatchingEngine engine(
        [&](const matching::Trade&) { ++trades; },
        [&](const matching::Order&) { ++rests; });

    sim::IpcEngineServer server(engine);
    std::uint64_t frames = 0;
    auto emit = [&](const char* b, std::size_t n) {
        ++frames;
        BOOST_REQUIRE(server.on_message(std::string_view(b, n)));
    };
    sim::IpcEngineClient client(emit);

    client.on_new_order({1, matching::Side::Sell, 100, 50});   // rests
    client.on_new_order({2, matching::Side::Buy,  100, 50});   // crosses
    client.on_cancel(1);                                        // nothing left to cancel

    BOOST_CHECK_EQUAL(frames, 3u);
    BOOST_CHECK_EQUAL(trades, 1);
    BOOST_CHECK_EQUAL(rests, 1);
}// A sequenced engine applies nothing past a gap in its sequencer's order: the order put in order first rests, the
// third - the second lost - is not applied, and nothing after it is, the second arriving late included. INTERIM, with
// the stop it checks: superseded by Omi.IpcStream stage H's gap handling.
BOOST_AUTO_TEST_CASE(ipc_engine_stops_at_a_sequence_gap) {
    int trades = 0, rests = 0;
    matching::MatchingEngine engine(
        [&](const matching::Trade&) { ++trades; },
        [&](const matching::Order&) { ++rests; });

    sim::IpcEngineServer server(engine);
    std::vector<std::vector<char>> frames;
    auto keep = [&](const char* b, std::size_t n) { frames.emplace_back(b, b + n); };
    sim::IpcEngineClient client(keep);

    client.on_new_order({1, matching::Side::Sell, 100, 50});
    client.on_new_order({2, matching::Side::Buy,  100, 50});
    client.on_new_order({3, matching::Side::Buy,  100, 50});
    BOOST_REQUIRE_EQUAL(frames.size(), 3u);
    for (std::size_t at = 0; at < frames.size(); ++at)
        BOOST_REQUIRE(sim::stamp_sequence(frames[at].data(), frames[at].size(), at + 1, static_cast<std::int64_t>(at + 1)));
    const auto frame = [&](std::size_t at) { return std::string_view(frames[at].data(), frames[at].size()); };

    BOOST_CHECK(server.on_message(frame(0)));    // first in order: rests
    BOOST_CHECK(!server.on_message(frame(2)));   // third, the second lost: the engine stops
    BOOST_CHECK(!server.on_message(frame(1)));   // the second, late: nothing after the gap is applied
    BOOST_CHECK_EQUAL(rests, 1);
    BOOST_CHECK_EQUAL(trades, 0);
}