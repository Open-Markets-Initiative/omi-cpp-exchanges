#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include "engine/Engine.hpp"
#include <memory>
#include "protocols/marketdata/gtp/book/Book.hpp"
#include "run/Components.hpp"

// The exchange tests of Lseg.Lse.Equities.MatchingEngine.Exchange.Verification, run on Lseg.Lse.Equities.Open.v20260727.Exchange.

namespace {

// A feed's publisher, as its transforms publish through it: each message kept whole, as the feed's model lays it
// out, rather than framed into packets - the packets are the publisher's own suite's (simulator_tests).
struct Published {
    std::vector<std::string>& kept;
    void publish_message(const char* bytes, std::size_t length) { kept.emplace_back(bytes, length); }
    void flush() {}
    void end_session() {}
};

// A service replaying a feed, as the feed hands it each message: the tests read the feed itself, so what a replay
// is handed is let go.
struct Replayed {
    bool write(const char*, std::size_t) { return true; }
};

// One framed message, handed to the engine as its link hands it one.
struct Handed {
    std::string_view message;
    template <typename Take>
    bool read(Take&& take) { take(message); return true; }
};

}

// The venue a test runs on, built afresh for each: the engine component behind its Ipc, a Ntgi gateway in
// front of it for each account the tests speak as, and each feed's transforms after it. Every event the engine says
// goes to each gateway, to each feed and to what the test heard. The test is handed what it heard, a way to send a
// message on the Ipc as the venue's components do, and the gateways.
void on_venue(const std::function<void(Heard&, const Sender&, sim::orderentry::Gateway<std::function<void(char, std::string_view, std::string_view)>>&, sim::orderentry::Gateway<std::function<void(char, std::string_view, std::string_view)>>&)>& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // The order cache the pool's 2 gateways share: it hears every event once and hands what it answers to each gateway.
    std::function<void(std::string_view, const char*, std::size_t)> to_gateways;
    auto ntgi_cache_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::OrderCache<decltype(ntgi_cache_emit)> ntgi_cache(ntgi_cache_emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateways(owner, b, n); });
    auto tell_ntgi_cache = [&](const auto& event) { if constexpr (requires { ntgi_cache.on_event(event); }) { ntgi_cache.on_event(event); } };
    sim::IpcEventServer ntgi_cache_events(tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache, tell_ntgi_cache);

    // The pool's gateway 1 of 2: its sessions' requests handed to the order cache, under the account each logged on as.
    std::function<void(char, std::string_view, std::string_view)> ntgi_pool1_forward = [&](char kind, std::string_view user, std::string_view bytes) { ntgi_cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<std::function<void(char, std::string_view, std::string_view)>> ntgi_pool1(ntgi_pool1_forward);
    ntgi_pool1.allow("MAKER1", "maker001");
    ntgi_pool1.allow("TAKER1", "taker001");

    // The pool's gateway 2 of 2: its sessions' requests handed to the order cache, under the account each logged on as.
    std::function<void(char, std::string_view, std::string_view)> ntgi_pool2_forward = [&](char kind, std::string_view user, std::string_view bytes) { ntgi_cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<std::function<void(char, std::string_view, std::string_view)>> ntgi_pool2(ntgi_pool2_forward);
    ntgi_pool2.allow("MAKER1", "maker001");
    ntgi_pool2.allow("TAKER1", "taker001");

    to_gateways = [&](std::string_view owner, const char* b, std::size_t n) { ntgi_pool1.deliver(owner, b, n); ntgi_pool2.deliver(owner, b, n); };

    // Gtp: its transforms, as its component runs them, publishing into what the test heard.
    Published gtp{ heard.gtp };
    const auto gtp_book_held = std::make_unique<sim::gtp::book::MarketByOrder>();   // Lseg.Lse.Sets.Ipc.MarketByOrder: what the feed says of an order, it reads here
    auto& gtp_book = *gtp_book_held;
    // Market data: each feed's events, translated by the transforms declared for it (Lse.Open.v20260727.Ipc.Transforms.xml).
    sim::IpcRouteEventServer gtp_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
            const auto gtp_booked_1 = gtp_book.order_execute(static_cast<sim::gtp::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::gtp::book::Quantity>(t.quantity.get().value()));
            const auto gtp_booked_2 = gtp_book.order_execute(static_cast<sim::gtp::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::gtp::book::Quantity>(t.quantity.get().value()));
            // trade_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (static_cast<char>(t.auction.get().value()) == 'N') {
                auto gtp_trade = sim::to_gtp_trade(t);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_trade), sizeof gtp_trade);
            }
            if (static_cast<char>(t.auction.get().value()) == 'X') {
                auto gtp_closing_price_trade = sim::to_gtp_closing_price_trade(t);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_price_trade), sizeof gtp_closing_price_trade);
            }
            if (gtp_booked_1.reported && gtp_booked_1.order_remaining == static_cast<sim::gtp::book::Quantity>(0)) {
                auto gtp_executed_whole = sim::to_gtp_executed_whole(t, gtp_booked_1);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_executed_whole), sizeof gtp_executed_whole);
            }
            if (gtp_booked_1.reported && gtp_booked_1.order_remaining != static_cast<sim::gtp::book::Quantity>(0)) {
                auto gtp_executed_part = sim::to_gtp_executed_part(t, gtp_booked_1);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_executed_part), sizeof gtp_executed_part);
            }
            if (gtp_booked_2.reported && gtp_booked_2.order_remaining == static_cast<sim::gtp::book::Quantity>(0)) {
                auto gtp_crossed_whole = sim::to_gtp_crossed_whole(t, gtp_booked_2);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_crossed_whole), sizeof gtp_crossed_whole);
            }
            if (gtp_booked_2.reported && gtp_booked_2.order_remaining != static_cast<sim::gtp::book::Quantity>(0)) {
                auto gtp_crossed_part = sim::to_gtp_crossed_part(t, gtp_booked_2);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_crossed_part), sizeof gtp_crossed_part);
            }
            gtp.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
            gtp_book.order_add(static_cast<sim::gtp::book::OrderId>(o.order_id.get().value()), static_cast<sim::gtp::book::Key>(o.instrument_id.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::gtp::book::Side::Bid : sim::gtp::book::Side::Ask, static_cast<sim::gtp::book::Price>(o.price.get().value_or(0)) * sim::gtp::book::price_scale(8), static_cast<sim::gtp::book::Quantity>(o.quantity.get().value()));
            // order_rested_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (o.price.get().has_value()) {
                auto gtp_add_order = sim::to_gtp_add_order(o);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_add_order), sizeof gtp_add_order);
            }
            if (!o.price.get().has_value()) {
                auto gtp_add_market_order = sim::to_gtp_add_market_order(o);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_add_market_order), sizeof gtp_add_market_order);
            }
            gtp.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
            const auto gtp_booked = gtp_book.order_delete(static_cast<sim::gtp::book::OrderId>(c.order_id.get().value()));
            // order_canceled_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (gtp_booked.reported) {
                auto gtp_order_delete = sim::to_gtp_order_delete(c, gtp_booked);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_order_delete), sizeof gtp_order_delete);
            }
            gtp.flush();
        },
        [&](const sim::ipc_ns::order_eliminated_message& e) {
            // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
            const auto gtp_booked = gtp_book.order_delete(static_cast<sim::gtp::book::OrderId>(e.order_id.get().value()));
            // order_eliminated_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (gtp_booked.reported) {
                auto gtp_order_expired = sim::to_gtp_order_expired(e, gtp_booked);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_order_expired), sizeof gtp_order_expired);
            }
            gtp.flush();
        },
        [&](const sim::ipc_ns::phase_announced_message& s) {
            // phase_announced_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (static_cast<char>(s.announcement.get().value()) == 'A') {
                auto gtp_opening_call = sim::to_gtp_opening_call(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_opening_call), sizeof gtp_opening_call);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'Q') {
                auto gtp_regular_trading = sim::to_gtp_regular_trading(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_regular_trading), sizeof gtp_regular_trading);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'D') {
                auto gtp_closing_call = sim::to_gtp_closing_call(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_call), sizeof gtp_closing_call);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'P') {
                auto gtp_aesp_call = sim::to_gtp_aesp_call(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_aesp_call), sizeof gtp_aesp_call);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'F') {
                auto gtp_opening_extended = sim::to_gtp_opening_extended(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_opening_extended), sizeof gtp_opening_extended);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'G') {
                auto gtp_closing_extended = sim::to_gtp_closing_extended(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_extended), sizeof gtp_closing_extended);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'H') {
                auto gtp_opening_extended_for_market_orders = sim::to_gtp_opening_extended_for_market_orders(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_opening_extended_for_market_orders), sizeof gtp_opening_extended_for_market_orders);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'I') {
                auto gtp_closing_extended_for_market_orders = sim::to_gtp_closing_extended_for_market_orders(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_extended_for_market_orders), sizeof gtp_closing_extended_for_market_orders);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'U') {
                auto gtp_closing_crossing = sim::to_gtp_closing_crossing(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_crossing), sizeof gtp_closing_crossing);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'B') {
                auto gtp_post_close = sim::to_gtp_post_close(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_post_close), sizeof gtp_post_close);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'X') {
                auto gtp_post_close_ended = sim::to_gtp_post_close_ended(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_post_close_ended), sizeof gtp_post_close_ended);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'C' && s.instrument_id.get().value() == 5) {
                auto gtp_end_of_day = sim::to_gtp_end_of_day(s);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_end_of_day), sizeof gtp_end_of_day);
            }
            gtp.flush();
        },
        [&](const sim::ipc_ns::cross_completed_message& q) {
            // cross_completed_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (q.quantity.get().value() != 0) {
                auto gtp_auction_trade = sim::to_gtp_auction_trade(q);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_auction_trade), sizeof gtp_auction_trade);
            }
            gtp.flush();
        },
        [&](const sim::ipc_ns::imbalance_indicated_message& i) {
            // imbalance_indicated_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (i.price.get().has_value()) {
                auto gtp_indicative = sim::to_gtp_indicative(i);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_indicative), sizeof gtp_indicative);
            }
            if (!i.price.get().has_value()) {
                auto gtp_indicative_none = sim::to_gtp_indicative_none(i);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_indicative_none), sizeof gtp_indicative_none);
            }
            gtp.flush();
        },
        [&](const sim::ipc_ns::order_replaced_message& w) {
            // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
            const auto gtp_booked_1 = static_cast<char>(w.arrival.get().value()) == 'N' ? gtp_book.order_modify(static_cast<sim::gtp::book::OrderId>(w.order_id.get().value()), static_cast<sim::gtp::book::Price>(w.price.get().value_or(0)) * sim::gtp::book::price_scale(8), static_cast<sim::gtp::book::Quantity>(w.quantity.get().value())) : sim::gtp::book::OrderModifyReport{};
            const auto gtp_booked_2 = static_cast<char>(w.arrival.get().value()) == 'Y' ? gtp_book.order_delete(static_cast<sim::gtp::book::OrderId>(w.order_id.get().value())) : sim::gtp::book::OrderDeleteReport{};
            // order_replaced_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (static_cast<char>(w.arrival.get().value()) != 'Y' && w.price.get().has_value() && gtp_booked_1.reported && gtp_booked_1.order_requeued == static_cast<sim::gtp::book::Quantity>(0)) {
                auto gtp_amended_kept = sim::to_gtp_amended_kept(w, gtp_booked_1);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_amended_kept), sizeof gtp_amended_kept);
            }
            if (!w.price.get().has_value() && static_cast<char>(w.arrival.get().value()) != 'Y' && gtp_booked_1.reported && gtp_booked_1.order_requeued == static_cast<sim::gtp::book::Quantity>(0)) {
                auto gtp_market_order_amended_kept = sim::to_gtp_market_order_amended_kept(w, gtp_booked_1);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_market_order_amended_kept), sizeof gtp_market_order_amended_kept);
            }
            if (static_cast<char>(w.arrival.get().value()) != 'Y' && w.price.get().has_value() && gtp_booked_1.reported && gtp_booked_1.order_requeued != static_cast<sim::gtp::book::Quantity>(0)) {
                auto gtp_amended_lost = sim::to_gtp_amended_lost(w, gtp_booked_1);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_amended_lost), sizeof gtp_amended_lost);
            }
            if (!w.price.get().has_value() && static_cast<char>(w.arrival.get().value()) != 'Y' && gtp_booked_1.reported && gtp_booked_1.order_requeued != static_cast<sim::gtp::book::Quantity>(0)) {
                auto gtp_market_order_amended_lost = sim::to_gtp_market_order_amended_lost(w, gtp_booked_1);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_market_order_amended_lost), sizeof gtp_market_order_amended_lost);
            }
            if (static_cast<char>(w.arrival.get().value()) == 'Y' && gtp_booked_2.reported) {
                auto gtp_amended_traded = sim::to_gtp_amended_traded(w, gtp_booked_2);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_amended_traded), sizeof gtp_amended_traded);
            }
            gtp.flush();
        },
        [&](const sim::ipc_ns::orderbook_price_message& b) {
            // orderbook_price_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
            if (static_cast<char>(b.price_type.get().value()) == '2') {
                auto gtp_opening_price = sim::to_gtp_opening_price(b);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_opening_price), sizeof gtp_opening_price);
            }
            if (static_cast<char>(b.price_type.get().value()) == '3') {
                auto gtp_closing_price = sim::to_gtp_closing_price(b);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_price), sizeof gtp_closing_price);
            }
            gtp.flush();
        });

    auto event_emit = [&](const char* b, std::size_t n) {
        heard.ipc.emplace_back(b, n);
        ntgi_cache_events.on_message(std::string_view(b, n));
        gtp_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    const Sender send{ to_engine };

    test(heard, send, ntgi_pool1, ntgi_pool2);
}

