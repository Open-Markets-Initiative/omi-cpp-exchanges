#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include <tuple>
#include <type_traits>
#include <variant>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include "exchange_state/ExchangeState.hpp"
#include "engine/Engine.hpp"
#include <memory>
#include "protocols/marketdata/deep/book/Book.hpp"
#include <memory>
#include "protocols/marketdata/tops/book/Book.hpp"
#include <cstring>
#include <map>
#include <string>
#include <memory>
#include "protocols/marketdata/deepplus/book/Book.hpp"
#include "run/Components.hpp"

// The exchange tests of Iex.IexEquities.Equities.MatchingEngine.Exchange.Verification, run on Iex.IexEquities.Equities.Complete.Exchange.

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

// The venue a test runs on, built afresh for each: the engine component behind its Ipc, run at the Ipc alone - its
// order entry, Fix, is not driven here - and each feed's transforms after it. Every event the engine
// says goes to each feed and to what the test heard. The test is handed what it heard and a way to send a message on
// the Ipc as the venue's components do; it tells the engine its instruments in Instrument Messages of its own.
void on_venue(const std::function<void(Heard&, const Sender&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&)>& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // gatewaymakerbasic: the venue's Fix gateway, as its deployments make it, each client naming it allowed on it.
    auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 2);
    gatewaymakerbasic.allow("MAKER1", "maker10000");
    gatewaymakerbasic.allow("ARCLIM", "arclim0000");
    gatewaymakerbasic.allow("ARCNET", "arcnet0000");
    gatewaymakerbasic.allow("AIQMA1", "aiqma10000");
    gatewaymakerbasic.allow("AIQMA2", "aiqma20000");
    gatewaymakerbasic.allow("AIQOR1", "aiqor10000");
    gatewaymakerbasic.allow("AIQOR2", "aiqor20000");
    gatewaymakerbasic.allow("AIQMP1", "aiqmp10000");
    gatewaymakerbasic.allow("AIQMP2", "aiqmp20000");
    gatewaymakerbasic.allow("AIQDF1", "aiqdf10000");
    gatewaymakerbasic.allow("AIQDF2", "aiqdf20000");
    gatewaymakerbasic.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_gatewaymakerbasic = [&](const auto& event) { if constexpr (requires { gatewaymakerbasic.on_event(event); }) { gatewaymakerbasic.on_event(event); } };
    sim::IpcEventServer gatewaymakerbasic_events(tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic);

    // gatewaytakerbasic: the venue's Fix gateway, as its deployments make it, each client naming it allowed on it.
    auto gatewaytakerbasic_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> gatewaytakerbasic(gatewaytakerbasic_emit, 2, 2);
    gatewaytakerbasic.allow("TAKER1", "taker10000");
    gatewaytakerbasic.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_gatewaytakerbasic = [&](const auto& event) { if constexpr (requires { gatewaytakerbasic.on_event(event); }) { gatewaytakerbasic.on_event(event); } };
    sim::IpcEventServer gatewaytakerbasic_events(tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic, tell_gatewaytakerbasic);

    // Deep: its transforms, as its component runs them, publishing into what the test heard.
    Published deep{ heard.deep };
    Replayed to_deepsnap;
    Replayed to_deepgapfill;
    sim::Listed deep_listed;   // what the instrument store said of each instrument, as the engine said it on
    const auto deep_book_held = std::make_unique<sim::deep::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
    auto& deep_book = *deep_book_held;
    // Market data: each feed's events, translated by the transforms declared for it (IexEquities.Ipc.Transforms.xml).
    // Deep publishes each event of the engine as one (<Events>): what it holds of one goes out as the event ends, in the order first made.
    std::vector<std::tuple<std::string, std::string, std::variant<iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message, iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message>>> deep_event;   // each message held: its key, its instrument, the message
    const auto deep_hold = [&](std::string key, std::string instrument, const auto& made) {
        const auto held = std::find_if(deep_event.begin(), deep_event.end(), [&](const auto& each) { return std::get<0>(each) == key; });
        if (held == deep_event.end()) { deep_event.emplace_back(std::move(key), std::move(instrument), made); }
        else { std::get<2>(*held) = made; }   // the last made of its key, where the first stood
    };
    const auto deep_event_ended = [&]() {
        if (deep_event.empty()) { return; }
        for (std::size_t at = 0; at < deep_event.size(); ++at) {
            const bool last = std::none_of(deep_event.begin() + static_cast<std::ptrdiff_t>(at) + 1, deep_event.end(), [&](const auto& later) { return std::get<1>(later) == std::get<1>(deep_event[at]); });   // the last held of its instrument
            if (const auto* made = std::get_if<0>(&std::get<2>(deep_event[at]))) {
                auto message = *made;
                if (last) { message.fields.event_flags.set(static_cast<std::remove_cvref_t<decltype(message.fields.event_flags.get().value())>>(1)); }
                deep.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&message), sizeof message);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&message), sizeof message);
            }
            if (const auto* made = std::get_if<1>(&std::get<2>(deep_event[at]))) {
                auto message = *made;
                if (last) { message.fields.event_flags.set(static_cast<std::remove_cvref_t<decltype(message.fields.event_flags.get().value())>>(1)); }
                deep.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&message), sizeof message);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&message), sizeof message);
            }
        }
        deep_event.clear();
        deep.flush();
    };
    sim::IpcEventServer deep_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto deep_booked_1 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::deep::book::Quantity>(t.quantity.get().value()));
            const auto deep_booked_2 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::deep::book::Quantity>(t.quantity.get().value()));
            deep_book.top(sim::deep::book::Key::of(t.symbol.get().value()));
            // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(t.auction.get().value()) == 'N') {
                auto deep_trade = sim::to_deep_trade(t, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
            }
            if (static_cast<char>(t.auction.get().value()) != 'N') {
                auto deep_cross_trade = sim::to_deep_cross_trade(t, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
            }
            if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_traded_resting_buy = sim::to_deep_level_traded_resting_buy(t, deep_booked_1);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.symbol), sizeof deep_level_traded_resting_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.price), sizeof deep_level_traded_resting_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.symbol), sizeof deep_level_traded_resting_buy.fields.symbol), deep_level_traded_resting_buy);
            }
            if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_traded_resting_sell = sim::to_deep_level_traded_resting_sell(t, deep_booked_1);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.symbol), sizeof deep_level_traded_resting_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.price), sizeof deep_level_traded_resting_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.symbol), sizeof deep_level_traded_resting_sell.fields.symbol), deep_level_traded_resting_sell);
            }
            if (deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_traded_arriving_buy = sim::to_deep_level_traded_arriving_buy(t, deep_booked_2);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.symbol), sizeof deep_level_traded_arriving_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.price), sizeof deep_level_traded_arriving_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.symbol), sizeof deep_level_traded_arriving_buy.fields.symbol), deep_level_traded_arriving_buy);
            }
            if (deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_traded_arriving_sell = sim::to_deep_level_traded_arriving_sell(t, deep_booked_2);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.symbol), sizeof deep_level_traded_arriving_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.price), sizeof deep_level_traded_arriving_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.symbol), sizeof deep_level_traded_arriving_sell.fields.symbol), deep_level_traded_arriving_sell);
            }
            if (t.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
            deep.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto deep_booked = static_cast<char>(o.display.get().value()) == 'Y' ? deep_book.order_add(static_cast<sim::deep::book::OrderId>(o.order_id.get().value()), sim::deep::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deep::book::Side::Bid : sim::deep::book::Side::Ask, static_cast<sim::deep::book::Price>(o.price.get().value()) * sim::deep::book::price_scale(4), static_cast<sim::deep::book::Quantity>(o.quantity.get().value())) : sim::deep::book::OrderAddReport{};
            // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_rested_buy = sim::to_deep_level_rested_buy(o, deep_booked);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.symbol), sizeof deep_level_rested_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.price), sizeof deep_level_rested_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.symbol), sizeof deep_level_rested_buy.fields.symbol), deep_level_rested_buy);
            }
            if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_rested_sell = sim::to_deep_level_rested_sell(o, deep_booked);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.symbol), sizeof deep_level_rested_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.price), sizeof deep_level_rested_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.symbol), sizeof deep_level_rested_sell.fields.symbol), deep_level_rested_sell);
            }
            if (o.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
            deep.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto deep_booked = deep_book.order_delete(static_cast<sim::deep::book::OrderId>(c.order_id.get().value()));
            // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_canceled_buy = sim::to_deep_level_canceled_buy(c, deep_booked);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.symbol), sizeof deep_level_canceled_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.price), sizeof deep_level_canceled_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.symbol), sizeof deep_level_canceled_buy.fields.symbol), deep_level_canceled_buy);
            }
            if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_canceled_sell = sim::to_deep_level_canceled_sell(c, deep_booked);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.symbol), sizeof deep_level_canceled_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.price), sizeof deep_level_canceled_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.symbol), sizeof deep_level_canceled_sell.fields.symbol), deep_level_canceled_sell);
            }
            if (c.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
            deep.flush();
        },
        [](const sim::ipc_ns::order_accepted_message&) {},
        [&](const sim::ipc_ns::order_eliminated_message& e) {
            // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto deep_booked = deep_book.order_delete(static_cast<sim::deep::book::OrderId>(e.order_id.get().value()));
            // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_eliminated_buy = sim::to_deep_level_eliminated_buy(e, deep_booked);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.symbol), sizeof deep_level_eliminated_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.price), sizeof deep_level_eliminated_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.symbol), sizeof deep_level_eliminated_buy.fields.symbol), deep_level_eliminated_buy);
            }
            if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_eliminated_sell = sim::to_deep_level_eliminated_sell(e, deep_booked);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.symbol), sizeof deep_level_eliminated_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.price), sizeof deep_level_eliminated_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.symbol), sizeof deep_level_eliminated_sell.fields.symbol), deep_level_eliminated_sell);
            }
            if (e.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
            deep.flush();
        },
        [](const sim::ipc_ns::order_refused_message&) {},
        [&](const sim::ipc_ns::phase_announced_message& s) {
            deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
            // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                auto deep_system_event = sim::to_deep_system_event(s);
                deep.publish_message(reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                auto deep_start_of_system_hours = sim::to_deep_start_of_system_hours(s);
                deep.publish_message(reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                auto deep_end_of_messages = sim::to_deep_end_of_messages(s);
                deep.publish_message(reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                auto deep_security_directory = sim::to_deep_security_directory(s, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto deep_short_sale_price_test_spin = sim::to_deep_short_sale_price_test_spin(s, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto deep_operational_halt_spin = sim::to_deep_operational_halt_spin(s, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto deep_trading_status_spin = sim::to_deep_trading_status_spin(s, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto deep_retail_liquidity_spin = sim::to_deep_retail_liquidity_spin(s, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
            }
            if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                auto deep_trading_status = sim::to_deep_trading_status(s);
                deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'A') {
                auto deep_trading_status_accepting = sim::to_deep_trading_status_accepting(s);
                deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                auto deep_operational_halt = sim::to_deep_operational_halt(s);
                deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'N') {
                auto deep_operational_halt_lifted = sim::to_deep_operational_halt_lifted(s);
                deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
            }
            deep.flush();
        },
        [&](const sim::ipc_ns::cross_completed_message& q) {
            deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
            // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(q.cross.get().value()) == 'O' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                auto deep_official_opening_price = sim::to_deep_official_opening_price(q);
                deep.publish_message(reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
            }
            if (static_cast<char>(q.cross.get().value()) == 'C' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                auto deep_official_closing_price = sim::to_deep_official_closing_price(q);
                deep.publish_message(reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
            }
            if (static_cast<char>(q.cross.get().value()) == 'O') {
                auto deep_opening_process_complete = sim::to_deep_opening_process_complete(q);
                deep.publish_message(reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
            }
            if (static_cast<char>(q.cross.get().value()) == 'C') {
                auto deep_closing_process_complete = sim::to_deep_closing_process_complete(q);
                deep.publish_message(reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
            }
            deep.flush();
        },
        [&](const sim::ipc_ns::imbalance_indicated_message& i) {
            deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
            // imbalance_indicated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (i.collar_reference.get().value() == 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                auto deep_auction_information = sim::to_deep_auction_information(i);
                deep.publish_message(reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
            }
            if (i.collar_reference.get().value() != 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                auto deep_volatility_auction_information = sim::to_deep_volatility_auction_information(i);
                deep.publish_message(reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
            }
            deep.flush();
        },
        [&](const sim::ipc_ns::order_replaced_message& w) {
            // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto deep_booked_1 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y' ? deep_book.order_replace(static_cast<sim::deep::book::OrderId>(w.order_id.get().value()), static_cast<sim::deep::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::deep::book::Price>(w.price.get().value()) * sim::deep::book::price_scale(4), static_cast<sim::deep::book::Quantity>(w.quantity.get().value())) : sim::deep::book::OrderReplaceReport{};
            const auto deep_booked_2 = static_cast<char>(w.arrival.get().value()) == 'Y' ? deep_book.order_delete(static_cast<sim::deep::book::OrderId>(w.order_id.get().value())) : sim::deep::book::OrderDeleteReport{};
            const auto deep_booked_3 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N' ? deep_book.order_delete(static_cast<sim::deep::book::OrderId>(w.order_id.get().value())) : sim::deep::book::OrderDeleteReport{};
            // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid && deep_booked_1.moved != static_cast<sim::deep::book::Price>(0)) {
                auto deep_level_replaced_left_buy = sim::to_deep_level_replaced_left_buy(w, deep_booked_1);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.symbol), sizeof deep_level_replaced_left_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.price), sizeof deep_level_replaced_left_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.symbol), sizeof deep_level_replaced_left_buy.fields.symbol), deep_level_replaced_left_buy);
            }
            if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask && deep_booked_1.moved != static_cast<sim::deep::book::Price>(0)) {
                auto deep_level_replaced_left_sell = sim::to_deep_level_replaced_left_sell(w, deep_booked_1);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.symbol), sizeof deep_level_replaced_left_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.price), sizeof deep_level_replaced_left_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.symbol), sizeof deep_level_replaced_left_sell.fields.symbol), deep_level_replaced_left_sell);
            }
            if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_replaced_rested_buy = sim::to_deep_level_replaced_rested_buy(w, deep_booked_1);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.symbol), sizeof deep_level_replaced_rested_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.price), sizeof deep_level_replaced_rested_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.symbol), sizeof deep_level_replaced_rested_buy.fields.symbol), deep_level_replaced_rested_buy);
            }
            if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_replaced_rested_sell = sim::to_deep_level_replaced_rested_sell(w, deep_booked_1);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.symbol), sizeof deep_level_replaced_rested_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.price), sizeof deep_level_replaced_rested_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.symbol), sizeof deep_level_replaced_rested_sell.fields.symbol), deep_level_replaced_rested_sell);
            }
            if (w.quantity.get().value() == 0 && static_cast<char>(w.arrival.get().value()) != 'Y' && static_cast<char>(w.display.get().value()) != 'N' && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_replaced_emptied_buy = sim::to_deep_level_replaced_emptied_buy(w, deep_booked_1);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.symbol), sizeof deep_level_replaced_emptied_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.price), sizeof deep_level_replaced_emptied_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.symbol), sizeof deep_level_replaced_emptied_buy.fields.symbol), deep_level_replaced_emptied_buy);
            }
            if (w.quantity.get().value() == 0 && static_cast<char>(w.arrival.get().value()) != 'Y' && static_cast<char>(w.display.get().value()) != 'N' && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_replaced_emptied_sell = sim::to_deep_level_replaced_emptied_sell(w, deep_booked_1);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.symbol), sizeof deep_level_replaced_emptied_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.price), sizeof deep_level_replaced_emptied_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.symbol), sizeof deep_level_replaced_emptied_sell.fields.symbol), deep_level_replaced_emptied_sell);
            }
            if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && deep_booked_3.reported && deep_booked_3.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_replaced_hidden_buy = sim::to_deep_level_replaced_hidden_buy(w, deep_booked_3);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.symbol), sizeof deep_level_replaced_hidden_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.price), sizeof deep_level_replaced_hidden_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.symbol), sizeof deep_level_replaced_hidden_buy.fields.symbol), deep_level_replaced_hidden_buy);
            }
            if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && deep_booked_3.reported && deep_booked_3.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_replaced_hidden_sell = sim::to_deep_level_replaced_hidden_sell(w, deep_booked_3);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.symbol), sizeof deep_level_replaced_hidden_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.price), sizeof deep_level_replaced_hidden_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.symbol), sizeof deep_level_replaced_hidden_sell.fields.symbol), deep_level_replaced_hidden_sell);
            }
            if (static_cast<char>(w.arrival.get().value()) == 'Y' && deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_replaced_traded_buy = sim::to_deep_level_replaced_traded_buy(w, deep_booked_2);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.symbol), sizeof deep_level_replaced_traded_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.price), sizeof deep_level_replaced_traded_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.symbol), sizeof deep_level_replaced_traded_buy.fields.symbol), deep_level_replaced_traded_buy);
            }
            if (static_cast<char>(w.arrival.get().value()) == 'Y' && deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_replaced_traded_sell = sim::to_deep_level_replaced_traded_sell(w, deep_booked_2);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.symbol), sizeof deep_level_replaced_traded_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.price), sizeof deep_level_replaced_traded_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.symbol), sizeof deep_level_replaced_traded_sell.fields.symbol), deep_level_replaced_traded_sell);
            }
            if (w.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
            deep.flush();
        },
        [&](const sim::ipc_ns::order_reduced_message& y) {
            // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto deep_booked_1 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(y.order_id.get().value()), static_cast<sim::deep::book::Quantity>(y.quantity.get().value()));
            deep_book.top(sim::deep::book::Key::of(y.symbol.get().value()));
            // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                auto deep_level_reduced_buy = sim::to_deep_level_reduced_buy(y, deep_booked_1);
                deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.symbol), sizeof deep_level_reduced_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.price), sizeof deep_level_reduced_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.symbol), sizeof deep_level_reduced_buy.fields.symbol), deep_level_reduced_buy);
            }
            if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                auto deep_level_reduced_sell = sim::to_deep_level_reduced_sell(y, deep_booked_1);
                deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.symbol), sizeof deep_level_reduced_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.price), sizeof deep_level_reduced_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.symbol), sizeof deep_level_reduced_sell.fields.symbol), deep_level_reduced_sell);
            }
            if (y.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
            deep.flush();
        },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::trade_broken_message& x) {
            deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
            // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(x.auction.get().value()) == 'N') {
                auto deep_trade_break = sim::to_deep_trade_break(x, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
            }
            if (static_cast<char>(x.auction.get().value()) != 'N') {
                auto deep_cross_trade_break = sim::to_deep_cross_trade_break(x, deep_listed);
                deep.publish_message(reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
            }
            deep.flush();
        },
        [&](const sim::ipc_ns::price_test_message& r) {
            deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
            // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                auto deep_short_sale_price_test_triggered = sim::to_deep_short_sale_price_test_triggered(r);
                deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
            }
            if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                auto deep_short_sale_price_test_continued = sim::to_deep_short_sale_price_test_continued(r);
                deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
            }
            deep.flush();
        },
        [&](const sim::ipc_ns::instrument_message& l) { deep_listed.on_instrument(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});

    // Tops: its transforms, as its component runs them, publishing into what the test heard.
    Published tops{ heard.tops };
    Replayed to_topssnap;
    Replayed to_topsgapfill;
    sim::Listed tops_listed;   // what the instrument store said of each instrument, as the engine said it on
    const auto tops_book_held = std::make_unique<sim::tops::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
    auto& tops_book = *tops_book_held;
    std::map<std::string, iex::iexequities::tops::iextp::v1_66::quote_update_message> tops_quote_update_message_last;   // the last quote_update_message Tops published for each instrument: one from its book goes where it differs
    // Market data: each feed's events, translated by the transforms declared for it (IexEquities.Ipc.Transforms.xml).
    // Tops publishes each event of the engine as one (<Events>): what it holds of one goes out as the event ends, in the order first made.
    std::vector<std::tuple<std::string, std::string, std::variant<iex::iexequities::tops::iextp::v1_66::quote_update_message>>> tops_event;   // each message held: its key, its instrument, the message
    const auto tops_hold = [&](std::string key, std::string instrument, const auto& made) {
        const auto held = std::find_if(tops_event.begin(), tops_event.end(), [&](const auto& each) { return std::get<0>(each) == key; });
        if (held == tops_event.end()) { tops_event.emplace_back(std::move(key), std::move(instrument), made); }
        else { std::get<2>(*held) = made; }   // the last made of its key, where the first stood
    };
    const auto tops_event_ended = [&]() {
        if (tops_event.empty()) { return; }
        for (std::size_t at = 0; at < tops_event.size(); ++at) {
            if (const auto* made = std::get_if<0>(&std::get<2>(tops_event[at]))) {
                auto message = *made;
                const auto message_last = tops_quote_update_message_last.find(std::string(reinterpret_cast<const char*>(&message.fields.symbol), sizeof message.fields.symbol));
                if (message_last != tops_quote_update_message_last.end() && !(std::memcmp(&message_last->second.fields.ask_price, &message.fields.ask_price, sizeof message.fields.ask_price) != 0 || std::memcmp(&message_last->second.fields.ask_size, &message.fields.ask_size, sizeof message.fields.ask_size) != 0 || std::memcmp(&message_last->second.fields.bid_price, &message.fields.bid_price, sizeof message.fields.bid_price) != 0 || std::memcmp(&message_last->second.fields.bid_size, &message.fields.bid_size, sizeof message.fields.bid_size) != 0)) { continue; }   // the event left it as last published
                tops_quote_update_message_last.insert_or_assign(std::string(reinterpret_cast<const char*>(&message.fields.symbol), sizeof message.fields.symbol), message);
                tops.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&message), sizeof message);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&message), sizeof message);
            }
        }
        tops_event.clear();
        tops.flush();
    };
    sim::IpcEventServer tops_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            tops_book.order_execute(static_cast<sim::tops::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::tops::book::Quantity>(t.quantity.get().value()));
            tops_book.order_execute(static_cast<sim::tops::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::tops::book::Quantity>(t.quantity.get().value()));
            const auto tops_booked_3 = tops_book.top(sim::tops::book::Key::of(t.symbol.get().value()));
            // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(t.auction.get().value()) == 'N') {
                auto tops_trade = sim::to_tops_trade(t, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
            }
            if (static_cast<char>(t.auction.get().value()) != 'N') {
                auto tops_cross_trade = sim::to_tops_cross_trade(t, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
            }
            if (tops_booked_3.reported) {
                auto tops_quote_traded = sim::to_tops_quote_traded(t, tops_booked_3);
                tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_traded.fields.symbol), sizeof tops_quote_traded.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_traded.fields.symbol), sizeof tops_quote_traded.fields.symbol), tops_quote_traded);
            }
            if (t.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
            tops.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto tops_booked = static_cast<char>(o.display.get().value()) == 'Y' ? tops_book.order_add(static_cast<sim::tops::book::OrderId>(o.order_id.get().value()), sim::tops::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::tops::book::Side::Bid : sim::tops::book::Side::Ask, static_cast<sim::tops::book::Price>(o.price.get().value()) * sim::tops::book::price_scale(4), static_cast<sim::tops::book::Quantity>(o.quantity.get().value())) : sim::tops::book::OrderAddReport{};
            // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (tops_booked.reported) {
                auto tops_quote_rested = sim::to_tops_quote_rested(o, tops_booked);
                tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_rested.fields.symbol), sizeof tops_quote_rested.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_rested.fields.symbol), sizeof tops_quote_rested.fields.symbol), tops_quote_rested);
            }
            if (o.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
            tops.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto tops_booked = tops_book.order_delete(static_cast<sim::tops::book::OrderId>(c.order_id.get().value()));
            // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (tops_booked.reported) {
                auto tops_quote_canceled = sim::to_tops_quote_canceled(c, tops_booked);
                tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_canceled.fields.symbol), sizeof tops_quote_canceled.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_canceled.fields.symbol), sizeof tops_quote_canceled.fields.symbol), tops_quote_canceled);
            }
            if (c.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
            tops.flush();
        },
        [](const sim::ipc_ns::order_accepted_message&) {},
        [&](const sim::ipc_ns::order_eliminated_message& e) {
            // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto tops_booked = tops_book.order_delete(static_cast<sim::tops::book::OrderId>(e.order_id.get().value()));
            // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (tops_booked.reported) {
                auto tops_quote_eliminated = sim::to_tops_quote_eliminated(e, tops_booked);
                tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_eliminated.fields.symbol), sizeof tops_quote_eliminated.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_eliminated.fields.symbol), sizeof tops_quote_eliminated.fields.symbol), tops_quote_eliminated);
            }
            if (e.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
            tops.flush();
        },
        [](const sim::ipc_ns::order_refused_message&) {},
        [&](const sim::ipc_ns::phase_announced_message& s) {
            tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
            // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                auto tops_system_event = sim::to_tops_system_event(s);
                tops.publish_message(reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                auto tops_start_of_system_hours = sim::to_tops_start_of_system_hours(s);
                tops.publish_message(reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                auto tops_end_of_messages = sim::to_tops_end_of_messages(s);
                tops.publish_message(reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                auto tops_security_directory = sim::to_tops_security_directory(s, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto tops_short_sale_price_test_spin = sim::to_tops_short_sale_price_test_spin(s, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto tops_operational_halt_spin = sim::to_tops_operational_halt_spin(s, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto tops_trading_status_spin = sim::to_tops_trading_status_spin(s, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto tops_zero_quote = sim::to_tops_zero_quote(s);
                tops_quote_update_message_last.insert_or_assign(std::string(reinterpret_cast<const char*>(&tops_zero_quote.fields.symbol), sizeof tops_zero_quote.fields.symbol), tops_zero_quote);
                tops.publish_message(reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto tops_retail_liquidity_spin = sim::to_tops_retail_liquidity_spin(s, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
            }
            if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                auto tops_trading_status = sim::to_tops_trading_status(s);
                tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'A') {
                auto tops_trading_status_accepting = sim::to_tops_trading_status_accepting(s);
                tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                auto tops_operational_halt = sim::to_tops_operational_halt(s);
                tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'N') {
                auto tops_operational_halt_lifted = sim::to_tops_operational_halt_lifted(s);
                tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
            }
            tops.flush();
        },
        [&](const sim::ipc_ns::cross_completed_message& q) {
            tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
            // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(q.cross.get().value()) == 'O' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                auto tops_official_opening_price = sim::to_tops_official_opening_price(q);
                tops.publish_message(reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
            }
            if (static_cast<char>(q.cross.get().value()) == 'C' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                auto tops_official_closing_price = sim::to_tops_official_closing_price(q);
                tops.publish_message(reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
            }
            tops.flush();
        },
        [&](const sim::ipc_ns::imbalance_indicated_message& i) {
            tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
            // imbalance_indicated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (i.collar_reference.get().value() == 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                auto tops_auction_information = sim::to_tops_auction_information(i);
                tops.publish_message(reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
            }
            if (i.collar_reference.get().value() != 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                auto tops_volatility_auction_information = sim::to_tops_volatility_auction_information(i);
                tops.publish_message(reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
            }
            tops.flush();
        },
        [&](const sim::ipc_ns::order_replaced_message& w) {
            // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto tops_booked_1 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y' ? tops_book.order_replace(static_cast<sim::tops::book::OrderId>(w.order_id.get().value()), static_cast<sim::tops::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::tops::book::Price>(w.price.get().value()) * sim::tops::book::price_scale(4), static_cast<sim::tops::book::Quantity>(w.quantity.get().value())) : sim::tops::book::OrderReplaceReport{};
            const auto tops_booked_2 = static_cast<char>(w.arrival.get().value()) == 'Y' ? tops_book.order_delete(static_cast<sim::tops::book::OrderId>(w.order_id.get().value())) : sim::tops::book::OrderDeleteReport{};
            const auto tops_booked_3 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N' ? tops_book.order_delete(static_cast<sim::tops::book::OrderId>(w.order_id.get().value())) : sim::tops::book::OrderDeleteReport{};
            // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && tops_booked_1.reported) {
                auto tops_quote_replaced = sim::to_tops_quote_replaced(w, tops_booked_1);
                tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced.fields.symbol), sizeof tops_quote_replaced.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced.fields.symbol), sizeof tops_quote_replaced.fields.symbol), tops_quote_replaced);
            }
            if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && tops_booked_3.reported) {
                auto tops_quote_replaced_hidden = sim::to_tops_quote_replaced_hidden(w, tops_booked_3);
                tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced_hidden.fields.symbol), sizeof tops_quote_replaced_hidden.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced_hidden.fields.symbol), sizeof tops_quote_replaced_hidden.fields.symbol), tops_quote_replaced_hidden);
            }
            if (static_cast<char>(w.arrival.get().value()) == 'Y' && tops_booked_2.reported) {
                auto tops_quote_replaced_traded = sim::to_tops_quote_replaced_traded(w, tops_booked_2);
                tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced_traded.fields.symbol), sizeof tops_quote_replaced_traded.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced_traded.fields.symbol), sizeof tops_quote_replaced_traded.fields.symbol), tops_quote_replaced_traded);
            }
            if (w.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
            tops.flush();
        },
        [&](const sim::ipc_ns::order_reduced_message& y) {
            // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            tops_book.order_execute(static_cast<sim::tops::book::OrderId>(y.order_id.get().value()), static_cast<sim::tops::book::Quantity>(y.quantity.get().value()));
            const auto tops_booked_2 = tops_book.top(sim::tops::book::Key::of(y.symbol.get().value()));
            // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (tops_booked_2.reported) {
                auto tops_quote_reduced = sim::to_tops_quote_reduced(y, tops_booked_2);
                tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_reduced.fields.symbol), sizeof tops_quote_reduced.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_reduced.fields.symbol), sizeof tops_quote_reduced.fields.symbol), tops_quote_reduced);
            }
            if (y.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
            tops.flush();
        },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::trade_broken_message& x) {
            tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
            // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(x.auction.get().value()) == 'N') {
                auto tops_trade_break = sim::to_tops_trade_break(x, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
            }
            if (static_cast<char>(x.auction.get().value()) != 'N') {
                auto tops_cross_trade_break = sim::to_tops_cross_trade_break(x, tops_listed);
                tops.publish_message(reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
            }
            tops.flush();
        },
        [&](const sim::ipc_ns::price_test_message& r) {
            tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
            // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                auto tops_short_sale_price_test_triggered = sim::to_tops_short_sale_price_test_triggered(r);
                tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
            }
            if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                auto tops_short_sale_price_test_continued = sim::to_tops_short_sale_price_test_continued(r);
                tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
            }
            tops.flush();
        },
        [&](const sim::ipc_ns::instrument_message& l) { tops_listed.on_instrument(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});

    // DeepPlus: its transforms, as its component runs them, publishing into what the test heard.
    Published deepplus{ heard.deepplus };
    Replayed to_deepplussnap;
    Replayed to_deepplusgapfill;
    sim::Listed deepplus_listed;   // what the instrument store said of each instrument, as the engine said it on
    sim::Numbering deepplus_numbers{48};   // its own numbers of orders and fills, each instrument's prefix above its count
    const auto deepplus_book_held = std::make_unique<sim::deepplus::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
    auto& deepplus_book = *deepplus_book_held;
    // Market data: each feed's events, translated by the transforms declared for it (IexEquities.Ipc.Transforms.xml).
    sim::IpcEventServer deepplus_events(
        [&](const sim::ipc_ns::trade_message& t) {
            deepplus_numbers.draw(t.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(t.symbol.get_trimmed().value()), static_cast<std::uint64_t>(t.execution_id.get().value()));   // and the message draws its own, kept by its match
            // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(t.quantity.get().value()));
            deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(t.quantity.get().value()));
            deepplus_book.top(sim::deepplus::book::Key::of(t.symbol.get().value()));
            // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'N') {
                auto deepplus_order_executed = sim::to_deepplus_order_executed(t, deepplus_listed, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
            }
            if (static_cast<char>(t.resting_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                auto deepplus_cross_executed = sim::to_deepplus_cross_executed(t, deepplus_listed, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
            }
            if (static_cast<char>(t.aggressor_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                auto deepplus_cross_aggressor_executed = sim::to_deepplus_cross_aggressor_executed(t, deepplus_listed, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
            }
            if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                auto deepplus_trade = sim::to_deepplus_trade(t, deepplus_listed, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
            }
            if (static_cast<char>(t.aggressor_display.get().value()) == 'N' && static_cast<char>(t.auction.get().value()) != 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                auto deepplus_cross_trade = sim::to_deepplus_cross_trade(t, deepplus_listed, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
            }
            if (t.replaced_order_id.get().value() != 0) {
                auto deepplus_replaced_traded = sim::to_deepplus_replaced_traded(t, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
            }
            deepplus.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            if (static_cast<char>(o.display.get().value()) == 'Y') { deepplus_book.order_add(static_cast<sim::deepplus::book::OrderId>(o.order_id.get().value()), sim::deepplus::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deepplus::book::Side::Bid : sim::deepplus::book::Side::Ask, static_cast<sim::deepplus::book::Price>(o.price.get().value()) * sim::deepplus::book::price_scale(4), static_cast<sim::deepplus::book::Quantity>(o.quantity.get().value())); }
            // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(o.display.get().value()) == 'Y') {
                auto deepplus_add_order = sim::to_deepplus_add_order(o, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
            }
            deepplus.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(c.order_id.get().value()));
            // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(c.display.get().value()) == 'Y') {
                auto deepplus_order_delete = sim::to_deepplus_order_delete(c, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
            }
            deepplus.flush();
        },
        [&](const sim::ipc_ns::order_accepted_message& a) {
            deepplus_numbers.order(a.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(a.symbol.get_trimmed().value()), static_cast<std::uint64_t>(a.order_id.get().value()));   // the order draws its number
        },
        [&](const sim::ipc_ns::order_eliminated_message& e) {
            // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto deepplus_booked = deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(e.order_id.get().value()));
            // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (deepplus_booked.reported) {
                auto deepplus_order_eliminated = sim::to_deepplus_order_eliminated(e, deepplus_numbers, deepplus_booked);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
            }
            deepplus.flush();
        },
        [](const sim::ipc_ns::order_refused_message&) {},
        [&](const sim::ipc_ns::phase_announced_message& s) {
            // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                auto deepplus_system_event = sim::to_deepplus_system_event(s);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                auto deepplus_start_of_system_hours = sim::to_deepplus_start_of_system_hours(s);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                auto deepplus_end_of_messages = sim::to_deepplus_end_of_messages(s);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                auto deepplus_security_directory = sim::to_deepplus_security_directory(s, deepplus_listed);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto deepplus_short_sale_price_test_spin = sim::to_deepplus_short_sale_price_test_spin(s, deepplus_listed);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto deepplus_operational_halt_spin = sim::to_deepplus_operational_halt_spin(s, deepplus_listed);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto deepplus_trading_status_spin = sim::to_deepplus_trading_status_spin(s, deepplus_listed);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                auto deepplus_retail_liquidity_spin = sim::to_deepplus_retail_liquidity_spin(s, deepplus_listed);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
            }
            if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                auto deepplus_trading_status = sim::to_deepplus_trading_status(s);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'A') {
                auto deepplus_trading_status_accepting = sim::to_deepplus_trading_status_accepting(s);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                auto deepplus_operational_halt = sim::to_deepplus_operational_halt(s);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'N') {
                auto deepplus_operational_halt_lifted = sim::to_deepplus_operational_halt_lifted(s);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
            }
            deepplus.flush();
        },
        [&](const sim::ipc_ns::cross_completed_message& q) {
            // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(q.cross.get().value()) == 'O') {
                auto deepplus_opening_process_complete = sim::to_deepplus_opening_process_complete(q);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
            }
            if (static_cast<char>(q.cross.get().value()) == 'C') {
                auto deepplus_closing_process_complete = sim::to_deepplus_closing_process_complete(q);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
            }
            deepplus.flush();
        },
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) {
            deepplus_numbers.order(w.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(w.symbol.get_trimmed().value()), static_cast<std::uint64_t>(w.replacement_id.get().value()));   // the order draws its number
            // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            if (static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y') { deepplus_book.order_replace(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value()), static_cast<sim::deepplus::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::deepplus::book::Price>(w.price.get().value()) * sim::deepplus::book::price_scale(4), static_cast<sim::deepplus::book::Quantity>(w.quantity.get().value())); }
            if (static_cast<char>(w.arrival.get().value()) == 'Y') { deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value())); }
            if (static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N') { deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value())); }
            // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto deepplus_replaced_delete = sim::to_deepplus_replaced_delete(w, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
            }
            if (static_cast<char>(w.display.get().value()) == 'Y' && w.quantity.get().value() != 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto deepplus_replaced_add = sim::to_deepplus_replaced_add(w, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
            }
            deepplus.flush();
        },
        [&](const sim::ipc_ns::order_reduced_message& y) {
            // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
            const auto deepplus_booked_1 = deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(y.order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(y.quantity.get().value()));
            deepplus_book.top(sim::deepplus::book::Key::of(y.symbol.get().value()));
            // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(y.display.get().value()) == 'Y' && deepplus_booked_1.reported) {
                auto deepplus_order_reduced = sim::to_deepplus_order_reduced(y, deepplus_numbers, deepplus_booked_1);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
            }
            deepplus.flush();
        },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::trade_broken_message& x) {
            // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(x.auction.get().value()) == 'N') {
                auto deepplus_trade_break = sim::to_deepplus_trade_break(x, deepplus_listed, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
            }
            if (static_cast<char>(x.auction.get().value()) != 'N') {
                auto deepplus_cross_trade_break = sim::to_deepplus_cross_trade_break(x, deepplus_listed, deepplus_numbers);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
            }
            deepplus.flush();
        },
        [&](const sim::ipc_ns::price_test_message& r) {
            // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
            if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                auto deepplus_short_sale_price_test_triggered = sim::to_deepplus_short_sale_price_test_triggered(r);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
            }
            if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                auto deepplus_short_sale_price_test_continued = sim::to_deepplus_short_sale_price_test_continued(r);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
            }
            deepplus.flush();
        },
        [&](const sim::ipc_ns::instrument_message& l) { deepplus_listed.on_instrument(l); },
        [](const sim::ipc_ns::exchange_state_start_message&) {},
        [](const sim::ipc_ns::exchange_state_restriction_message&) {},
        [](const sim::ipc_ns::exchange_state_end_message&) {});

    auto event_emit = [&](const char* b, std::size_t n) {
        heard.ipc.emplace_back(b, n);
        gatewaymakerbasic_events.on_message(std::string_view(b, n));
        gatewaytakerbasic_events.on_message(std::string_view(b, n));
        deep_events.on_message(std::string_view(b, n));
        tops_events.on_message(std::string_view(b, n));
        deepplus_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    const Sender send{ to_engine };

    test(heard, send, gatewaymakerbasic, gatewaytakerbasic);
}

// rule ShortSaleTestNextDay: TakenBack
// Says (Rule 201(b)(1)(ii) of Regulation SHO): the test applies "for the remainder of the day and the following day". The
// restriction of the first book its listing leaves untested, said by its engine as a day ends, is kept by the exchange
// state in a directory of the test's own; asked for the next trading day with no day before named, as a venue stating no calendar asks, it says back the
// newest day it keeps, and the engine handed it through its link puts the book under the test as its messages start,
// said in a Price Test of the reason Continued - once.
BOOST_AUTO_TEST_CASE(VerifyShortSaleTestNextDayIsTakenBack) {
    const std::string directory = (std::filesystem::temp_directory_path() / "exchange_tests_short_sale_next_day").string();
    std::filesystem::remove_all(directory);
    std::vector<std::string> back;   // what the exchange state says to the first engine's sequencer
    auto to_engine = [&back](std::size_t engine, const char* b, std::size_t n) { if (engine == 0) { back.emplace_back(b, n); } };
    sim::components::ExchangeState<decltype(to_engine)> exchange_state(to_engine, directory, std::string(), std::vector<std::string>{ "engine" }, std::vector<std::string>{  }, std::vector<sim::components::ExchangeStateTwin>{  });
    auto heard = [&exchange_state](const char* b, std::size_t n) { exchange_state.heard(std::string_view(b, n)); };

    // The engine, and the first book its listing does not put under the test already: a security the day starts under
    // it is said nothing more.
    std::vector<std::string> emitted;
    auto emit = [&emitted](const char* b, std::size_t n) { emitted.emplace_back(b, n); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(emit), sim::instruments> engine(emit, trades);
    std::size_t kept_book = 0;
    while (kept_book < sim::instruments.size() && engine.book(kept_book).restricted()) { ++kept_book; }
    BOOST_REQUIRE(kept_book < sim::instruments.size());

    // The first day: each engine's part said, the first carrying that book's restriction.
    const std::vector<std::string> parts{ "engine" };
    for (const auto& part : parts) {
        std::vector<std::string> frames;
        if (part == parts.front()) {
            std::string frame;
            auto kept = [&frame](const char* b, std::size_t n) { frame.assign(b, n); };
            sim::exchange_state::emit_restriction(kept, sim::exchange_state::Restriction{ std::string(sim::instruments[kept_book]), part });
            frames.push_back(frame);
        }
        std::uint64_t sum = sim::exchange_state::basis;
        sim::exchange_state::emit_start(heard, 20261218, part);
        for (const auto& frame : frames) {
            sum = sim::exchange_state::summed(sum, frame);
            heard(frame.data(), frame.size());
        }
        sim::exchange_state::emit_end(heard, 20261218, part, static_cast<std::uint32_t>(frames.size()), sum);
    }

    // The next trading day asks, naming no day before it: the newest kept, 20261218, is said back.
    std::vector<std::string> asked;
    auto ask = [&asked](const char* b, std::size_t n) { asked.emplace_back(b, n); };
    sim::exchange_state::emit_asked(ask, 20261221, 0);
    exchange_state.heard(asked.front());
    BOOST_REQUIRE_EQUAL(back.size(), 3u);   // its start, the restriction, its end
    BOOST_CHECK(sim::exchange_state::restriction_of(back[1]).has_value());

    // The engine handed it through its link puts the book under the test as its messages start, said once.
    for (const auto& frame : back) {
        Handed link{ frame };
        engine.step(link);
    }
    BOOST_CHECK(!engine.book(kept_book).restricted());
    engine.restrict_kept(kept_book);
    engine.restrict_kept(kept_book);
    BOOST_CHECK(engine.book(kept_book).restricted());
    std::size_t tests = 0;
    for (auto& frame : emitted) {
        if (frame.size() > 2 && frame[2] == sim::IpcType::PriceTest) {
            ++tests;
            BOOST_CHECK(static_cast<char>(sim::ipc_ns::price_test_message::parse(reinterpret_cast<std::byte*>(frame.data()) + 3)->price_test_reason.get().value()) == 'C');
        }
    }
    BOOST_CHECK_EQUAL(tests, 1u);
    std::filesystem::remove_all(directory);
}
