#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <string_view>
#include <vector>
#include "engine/Engine.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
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
#include "protocols/marketdata/deep/messages/TradeReportMessage.hpp"
#include "protocols/marketdata/tops/messages/TradeReportMessage.hpp"
#include "protocols/marketdata/deepplus/messages/OrderExecutedMessage.hpp"

namespace deep_ns = ::iex::iexequities::deep::iextp::v1_08;
namespace tops_ns = ::iex::iexequities::tops::iextp::v1_66;
namespace deepplus_ns = ::iex::iexequities::deepplus::iextp::v1_05;

// The exchange tests of Iex.IexEquities.Equities.MatchingEngine, as Iex.IexEquities.Equities.MatchingEngine.Exchange.Verification publishes them, run on Iex.IexEquities.Equities.Complete.Exchange: each
// a series of messages that set the venue's state and check what it says, written from the evidence it quotes.
// Compiled against Iex.IexEquities.Equities.MatchingEngine (sha256:995c4687), Iex.IexEquities.MatchingEngine.Ipc.v2026 (sha256:93c4c77d), Iex.IexEquities.Equities.Complete.Exchange (sha256:5ad3d0c3), Iex.IexEquities.Equities.Complete.Instruments.Store (sha256:db1ab584), Iex.IexEquities.Equities.Complete.Fix.Gateway (sha256:de4c12bb), Iex.IexEquities.Equities.Complete.Tops.Feed (sha256:5e88cbc5), Iex.IexEquities.Equities.Complete.Deep.Feed (sha256:d593b0f6), Iex.IexEquities.Equities.Complete.DeepPlus.Feed (sha256:d9c4453a), Iex.IexEquities.Equities.Complete.DeepSnap.Recovery (sha256:232c83ef), Iex.IexEquities.Equities.Complete.TopsSnap.Recovery (sha256:216efb15), Iex.IexEquities.Equities.Complete.DeepPlusSnap.Recovery (sha256:17a4e1bc), Iex.IexEquities.Equities.Complete.DeepGapFill.Recovery (sha256:eff44c7b), Iex.IexEquities.Equities.Complete.TopsGapFill.Recovery (sha256:fc233dd9), Iex.IexEquities.Equities.Complete.DeepPlusGapFill.Recovery (sha256:aefeb02d), Iex.IexEquities.Equities.Complete.Matching.Engine (sha256:865465a1), Iex.IexEquities.Equities.Complete.Inbound.Sequencer (sha256:656e250d), Iex.IexEquities.Equities.Complete.Market.Operations (sha256:49ad10fb), Iex.IexEquities.Equities.Complete.Primary.Listing (sha256:ec639942), Iex.IexEquities.Equities.Complete.Participants (sha256:0fe1cf1a), Iex.IexEquities.Equities.Complete (sha256:ae47788a), Iex.IexEquities (sha256:cbdae1e8).
// Then the tests of Iex.IexEquities.Equities.Complete.Deep.Feed, as Iex.IexEquities.Equities.Complete.Deep.Feed.Exchange.Verification publishes them, compiled against Iex.IexEquities.MatchingEngine.Ipc.v2026 (sha256:93c4c77d), Iex.IexEquities.Equities.Complete.Exchange (sha256:5ad3d0c3), Iex.IexEquities.Equities.Complete.Instruments.Store (sha256:db1ab584), Iex.IexEquities.Equities.Complete.Fix.Gateway (sha256:de4c12bb), Iex.IexEquities.Equities.Complete.Tops.Feed (sha256:5e88cbc5), Iex.IexEquities.Equities.Complete.Deep.Feed (sha256:d593b0f6), Iex.IexEquities.Equities.Complete.DeepPlus.Feed (sha256:d9c4453a), Iex.IexEquities.Equities.Complete.DeepSnap.Recovery (sha256:232c83ef), Iex.IexEquities.Equities.Complete.TopsSnap.Recovery (sha256:216efb15), Iex.IexEquities.Equities.Complete.DeepPlusSnap.Recovery (sha256:17a4e1bc), Iex.IexEquities.Equities.Complete.DeepGapFill.Recovery (sha256:eff44c7b), Iex.IexEquities.Equities.Complete.TopsGapFill.Recovery (sha256:fc233dd9), Iex.IexEquities.Equities.Complete.DeepPlusGapFill.Recovery (sha256:aefeb02d), Iex.IexEquities.Equities.Complete.Matching.Engine (sha256:865465a1), Iex.IexEquities.Equities.Complete.Inbound.Sequencer (sha256:656e250d), Iex.IexEquities.Equities.Complete.Market.Operations (sha256:49ad10fb), Iex.IexEquities.Equities.Complete.Primary.Listing (sha256:ec639942), Iex.IexEquities.Equities.Complete.Participants (sha256:0fe1cf1a), Iex.IexEquities.Equities.Complete (sha256:ae47788a), IexEquities.Ipc.Transforms (sha256:07d012c8), Iex.IexEquities (sha256:cbdae1e8), Iex.IexEquities.Deep.IexTp.v1.08 (sha256:aec82c7b), Iex.IexEquities.Tops.IexTp.v1.66 (sha256:e0a73f95), Iex.IexEquities.DeepPlus.IexTp.v1.05 (sha256:25488cfa).

namespace {

// What the venue said on each channel a test listens to, in the order it said it, each message whole: each Ipc
// event the engine framed, and each message a feed's transforms published. An account's session keeps its own.
struct Heard {
    std::vector<std::string> ipc;
    std::vector<std::string> deep;
    std::vector<std::string> tops;
    std::vector<std::string> deepplus;
};

// The messages said on a channel from a place on, of the kind a test looks at, in the order they were said.
template <typename Kind>
std::vector<std::string> said(const std::vector<std::string>& channel, std::size_t from, Kind is) {
    std::vector<std::string> kept;
    for (std::size_t at = from; at < channel.size(); ++at) {
        if (is(channel[at])) { kept.push_back(channel[at]); }
    }
    return kept;
}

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

// The venue a test runs on, built afresh for each: the engine component behind its Ipc, run at the Ipc alone - its
// order entry, Fix, is not driven here - and each feed's transforms after it. Every event the engine
// says goes to each feed and to what the test heard. The test is handed what it heard and a way to send a message on
// the Ipc as the venue's components do; it tells the engine its instruments in Instrument Messages of its own.
template <typename Test>
void on_venue(Test&& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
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
            deep_book.top(static_cast<sim::deep::book::Key>(t.symbol.get().value()));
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
            const auto deep_booked = static_cast<char>(o.display.get().value()) == 'Y' ? deep_book.order_add(static_cast<sim::deep::book::OrderId>(o.order_id.get().value()), static_cast<sim::deep::book::Key>(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deep::book::Side::Bid : sim::deep::book::Side::Ask, static_cast<sim::deep::book::Price>(o.price.get().value()) * sim::deep::book::price_scale(4), static_cast<sim::deep::book::Quantity>(o.quantity.get().value())) : sim::deep::book::OrderAddReport{};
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
            if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                auto deep_trading_status = sim::to_deep_trading_status(s);
                deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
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
            if ((i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                auto deep_auction_information = sim::to_deep_auction_information(i);
                deep.publish_message(reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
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
        [&](const sim::ipc_ns::instrument_message& l) { deep_listed.on_instrument(l); });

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
            const auto tops_booked_3 = tops_book.top(static_cast<sim::tops::book::Key>(t.symbol.get().value()));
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
            const auto tops_booked = static_cast<char>(o.display.get().value()) == 'Y' ? tops_book.order_add(static_cast<sim::tops::book::OrderId>(o.order_id.get().value()), static_cast<sim::tops::book::Key>(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::tops::book::Side::Bid : sim::tops::book::Side::Ask, static_cast<sim::tops::book::Price>(o.price.get().value()) * sim::tops::book::price_scale(4), static_cast<sim::tops::book::Quantity>(o.quantity.get().value())) : sim::tops::book::OrderAddReport{};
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
            if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                auto tops_trading_status = sim::to_tops_trading_status(s);
                tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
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
            if ((i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                auto tops_auction_information = sim::to_tops_auction_information(i);
                tops.publish_message(reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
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
        [&](const sim::ipc_ns::instrument_message& l) { tops_listed.on_instrument(l); });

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
            deepplus_book.top(static_cast<sim::deepplus::book::Key>(t.symbol.get().value()));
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
            if (static_cast<char>(o.display.get().value()) == 'Y') { deepplus_book.order_add(static_cast<sim::deepplus::book::OrderId>(o.order_id.get().value()), static_cast<sim::deepplus::book::Key>(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deepplus::book::Side::Bid : sim::deepplus::book::Side::Ask, static_cast<sim::deepplus::book::Price>(o.price.get().value()) * sim::deepplus::book::price_scale(4), static_cast<sim::deepplus::book::Quantity>(o.quantity.get().value())); }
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
            if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                auto deepplus_trading_status = sim::to_deepplus_trading_status(s);
                deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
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
        [&](const sim::ipc_ns::instrument_message& l) { deepplus_listed.on_instrument(l); });

    auto event_emit = [&](const char* b, std::size_t n) {
        heard.ipc.emplace_back(b, n);
        deep_events.on_message(std::string_view(b, n));
        tops_events.on_message(std::string_view(b, n));
        deepplus_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    auto send = [&](char kind, const auto& message) { sim::detail_ipc::emit_framed(to_engine, kind, message); };

    test(heard, send);
}

}

// rule Pegged: MidpointPegRestsUnseenAtTheBookMidpoint
// Says (rule Pegged): the price of the order is automatically adjusted by the System to be equal to and ranked at the less aggressive of the Midpoint Price or the order's limit price, if any.
// Says (rule Pegged): "Note that pegged orders must be non-displayed."
// Judgement (rule Pegged): The NBBO is the book's own best shown bid and offer: the simulator has no other market.
BOOST_AUTO_TEST_CASE(VerifyPeggedMidpointPegRestsUnseenAtTheBookMidpoint) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'B', price 9800, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9800));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10200, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10200));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 10500, quantity 100, order_type 'P', peg 'M', display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('P'));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[2].data()) + 3);
            BOOST_CHECK(m->order_id.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->display.get().value()), 'N');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->resting_display.get().value()), 'N');
        }
    });
}

// rule Pegged: MidpointPegRestsNoFurtherThanItsLimit
// Says (rule Pegged): the less aggressive of the Midpoint Price or the order's limit price, if any.
BOOST_AUTO_TEST_CASE(VerifyPeggedMidpointPegRestsNoFurtherThanItsLimit) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'B', price 9800, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9800));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10200, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10200));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 9900, quantity 100, order_type 'P', peg 'M', display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9900));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('P'));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[2].data()) + 3);
            BOOST_CHECK(m->order_id.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(9900LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->display.get().value()), 'N');
        }
    });
}

// rule Pegged: OffsetPegRestsAtItsOwnSidesBest
// Says (rule Pegged): the less aggressive of the primary quote (i.e. the NBB for buy orders and NBO for sell orders) plus or minus an offset amount or the order's limit price, if any
// Judgement (rule Pegged): The NBBO is the book's own best shown bid and offer: the simulator has no other market.
BOOST_AUTO_TEST_CASE(VerifyPeggedOffsetPegRestsAtItsOwnSidesBest) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'B', price 9800, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9800));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10200, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10200));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 10500, quantity 100, order_type 'P', peg 'o', display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('P'));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('o'));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[2].data()) + 3);
            BOOST_CHECK(m->order_id.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(9800LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->display.get().value()), 'N');
        }
    });
}

// rule Hidden: ShownOrderIsTakenBeforeAnEarlierHiddenOneAtItsPrice
// Says (rule Hidden): "Displayed orders and displayed portions of orders will have precedence over non-displayed orders"
BOOST_AUTO_TEST_CASE(VerifyHiddenShownOrderIsTakenBeforeAnEarlierHiddenOneAtItsPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100, display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->resting_display.get().value()), 'Y');
        }
    });
}

// rule Hidden: HiddenOrdersAtOnePriceTradeInTimeOrder
// Says (rule Hidden): "The System shall rank equally priced trading interest with the same display within the System in time priority."
BOOST_AUTO_TEST_CASE(VerifyHiddenHiddenOrdersAtOnePriceTradeInTimeOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100, display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10000, quantity 100, display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 10000, quantity 150
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->resting_display.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->resting_display.get().value()), 'N');
        }
    });
}

// rule Expiring: GttWhoseExpireTimeHasComeIsRefused
// Says (rule Expiring): Must be today's date with a valid value within the remaining trading time.
BOOST_AUTO_TEST_CASE(VerifyExpiringGttWhoseExpireTimeHasComeIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_6_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: timestamp 2000000000, order_id 1, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '6', expire_time 1000000000
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('6'));
            m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(1000000000));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        // No Order Rested Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
    });
}

// rule Expiring: GttWithNoExpireTimeIsRefused
// Says (rule Expiring): Required for GTT orders.
BOOST_AUTO_TEST_CASE(VerifyExpiringGttWithNoExpireTimeIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_6_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: timestamp 2000000000, order_id 1, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '6'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('6'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        // No Order Rested Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
    });
}

// rule Expiring: GttExpiresAtItsOwnExpireTime
// Says (rule Expiring): expire at the earlier of the User specified expire time or the end of the Post-Market Session.
BOOST_AUTO_TEST_CASE(VerifyExpiringGttExpiresAtItsOwnExpireTime) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: timestamp 1000000000, order_id 1, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '6', expire_time 5000000000
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('6'));
            m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(5000000000));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1000000000, order_id 2, symbol 'ZIEXT', side 'B', price 9900, quantity 100, time_in_force '6', expire_time 9000000000
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9900));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('6'));
            m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(9000000000));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Clock Message on Ipc: timestamp 5000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->time_in_force.get().value()), '6');
        }
    });
}

// rule Instructed: RouterOrderTradesOnTheBookAsIexOnlyDoes
// Judgement (rule Instructed): a Router order is never routed
BOOST_AUTO_TEST_CASE(VerifyInstructedRouterOrderTradesOnTheBookAsIexOnlyDoes) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_7_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100, instruction 'u'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('u'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // No Order Refused Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_7_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size(), 0u);
    });
}

// rule Instructed: IsoTradesOnTheBookAsIexOnlyDoes
// Judgement (rule Instructed): an ISO and a Trade-At ISO trade as IEX Only orders do
BOOST_AUTO_TEST_CASE(VerifyInstructedIsoTradesOnTheBookAsIexOnlyDoes) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_7_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '3', instruction 'f'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('f'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // No Order Refused Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_7_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size(), 0u);
    });
}

// rule CrossOnly: OnOpenOrderLeftAfterTheOpeningAuctionIsCanceled
// Says (rule CrossOnly): "LOO, MOO, and market orders that are not fully executed at the conclusion of the Opening Auction will be canceled immediately after the Opening Auction match."
BOOST_AUTO_TEST_CASE(VerifyCrossOnlyOnOpenOrderLeftAfterTheOpeningAuctionIsCanceled) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'B', price 10000, quantity 200, time_in_force '2', cross_type 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('2'));
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('O'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule CrossOnly: OnCloseOrdersTradeOnlyInTheClosingAuction
// Says (rule CrossOnly): a limit order that specifically requests execution at the IEX Official Closing Price and is designated for execution in the Closing Auction
BOOST_AUTO_TEST_CASE(VerifyCrossOnlyOnCloseOrdersTradeOnlyInTheClosingAuction) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '7', cross_type 'C'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('7'));
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('C'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10000, quantity 100, time_in_force '7', cross_type 'C'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('7'));
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('C'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'X'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
    });
}

// rule MinimumQuantity: MinimumIsMetAcrossSeveralOrders
// Says (rule MinimumQuantity): "If marked Composite, it executes against all willing resting orders of any size, provided that the aggregate execution size is equal to or greater than its effective minimum quantity."
// Judgement (rule MinimumQuantity): Every Minimum Quantity order is taken as marked Composite
BOOST_AUTO_TEST_CASE(VerifyMinimumQuantityMinimumIsMetAcrossSeveralOrders) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 10000, quantity 200, display 'N', min_qty 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.min_qty.set(static_cast<std::remove_cvref_t<decltype(m.min_qty.get().value())>>(200));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule MinimumQuantity: MinimumNotMetDoesNotExecute
// Says (rule MinimumQuantity): "A non-displayed, non-routable order which must have at least the minimum indicated share size satisfied in order to execute."
BOOST_AUTO_TEST_CASE(VerifyMinimumQuantityMinimumNotMetDoesNotExecute) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_7_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 200, display 'N', min_qty 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.min_qty.set(static_cast<std::remove_cvref_t<decltype(m.min_qty.get().value())>>(200));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_7_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule EffectiveMinimumQuantity: EffectiveMinimumIsTheLesserOfTheMinimumAndTheSize
// Says (rule EffectiveMinimumQuantity): the "effective minimum quantity" of an order is equal to the lesser of the submitted minimum quantity or the total share size of the order.
BOOST_AUTO_TEST_CASE(VerifyEffectiveMinimumQuantityEffectiveMinimumIsTheLesserOfTheMinimumAndTheSize) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100, display 'N', min_qty 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.min_qty.set(static_cast<std::remove_cvref_t<decltype(m.min_qty.get().value())>>(200));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule MinimumQuantity: MinimumQuantityOrderTakesNoPartInTheOpeningAuction
// Says (rule MinimumQuantity): "MQTY are not eligible to participate in the Opening Process pursuant to IEX Rule 11.231."
BOOST_AUTO_TEST_CASE(VerifyMinimumQuantityMinimumQuantityOrderTakesNoPartInTheOpeningAuction) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'B', price 10100, quantity 100, display 'N', min_qty 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.min_qty.set(static_cast<std::remove_cvref_t<decltype(m.min_qty.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Book Request Message on Ipc:
        {
            sim::ipc_ns::book_request_message m{};
            send(sim::IpcType::BookRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // Every Book Order Message the engine said, in the order said.
        auto ipc_book_order_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::BookOrder; });
        BOOST_REQUIRE_EQUAL(ipc_book_order_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::book_order_message::parse(reinterpret_cast<std::byte*>(ipc_book_order_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule SelfMatchPrevention: CancelNewestCancelsTheArrivingOrder
// Says (rule SelfMatchPrevention): "Any active order that is part of the same AIQ group will be prevented from executing against a resting opposite side order that is part of the same AIQ group.
// Says (rule SelfMatchPrevention): "If the newer order is marked or designated with the CN AIQ modifier, then the newer order will be cancelled back to the originating User. The older order will remain on the Order Book."
BOOST_AUTO_TEST_CASE(VerifySelfMatchPreventionCancelNewestCancelsTheArrivingOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100, self_match_group 7, self_match_modifier 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.self_match_group.set(static_cast<std::remove_cvref_t<decltype(m.self_match_group.get().value())>>(7));
            m.self_match_modifier.set(static_cast<std::remove_cvref_t<decltype(m.self_match_modifier.get().value())>>('N'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_7_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100, self_match_group 7, self_match_modifier 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.self_match_group.set(static_cast<std::remove_cvref_t<decltype(m.self_match_group.get().value())>>(7));
            m.self_match_modifier.set(static_cast<std::remove_cvref_t<decltype(m.self_match_modifier.get().value())>>('N'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->prevented.get().value()), 'Y');
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_7_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule SelfMatchPrevention: CancelOldestCancelsTheRestingOrder
// Says (rule SelfMatchPrevention): "If the newer order is marked or designated with the CO AIQ modifier, then the older order will be canceled back to the originating User."
BOOST_AUTO_TEST_CASE(VerifySelfMatchPreventionCancelOldestCancelsTheRestingOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100, self_match_group 7, self_match_modifier 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.self_match_group.set(static_cast<std::remove_cvref_t<decltype(m.self_match_group.get().value())>>(7));
            m.self_match_modifier.set(static_cast<std::remove_cvref_t<decltype(m.self_match_modifier.get().value())>>('N'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_7_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100, self_match_group 7, self_match_modifier 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.self_match_group.set(static_cast<std::remove_cvref_t<decltype(m.self_match_group.get().value())>>(7));
            m.self_match_modifier.set(static_cast<std::remove_cvref_t<decltype(m.self_match_modifier.get().value())>>('O'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->prevented.get().value()), 'Y');
        }
        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_7_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule SelfMatchPrevention: CancelSmallestCancelsTheSmallerOrder
// Says (rule SelfMatchPrevention): "If the orders are not equivalent in size, then the smaller of the two orders will be cancelled back to the originating User and the larger order will remain on or post to the Order Book."
BOOST_AUTO_TEST_CASE(VerifySelfMatchPreventionCancelSmallestCancelsTheSmallerOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100, self_match_group 7, self_match_modifier 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.self_match_group.set(static_cast<std::remove_cvref_t<decltype(m.self_match_group.get().value())>>(7));
            m.self_match_modifier.set(static_cast<std::remove_cvref_t<decltype(m.self_match_modifier.get().value())>>('N'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_7_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 300, self_match_group 7, self_match_modifier 'S'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.self_match_group.set(static_cast<std::remove_cvref_t<decltype(m.self_match_group.get().value())>>(7));
            m.self_match_modifier.set(static_cast<std::remove_cvref_t<decltype(m.self_match_modifier.get().value())>>('S'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->prevented.get().value()), 'Y');
        }
        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_7_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule SelfMatchPrevention: ModifierOfTheNewerOrderControls
// Says (rule SelfMatchPrevention): The AIQ modifier on the order with the newer timestamp will control the interaction between the two orders in an AIQ group.
BOOST_AUTO_TEST_CASE(VerifySelfMatchPreventionModifierOfTheNewerOrderControls) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100, self_match_group 7, self_match_modifier 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.self_match_group.set(static_cast<std::remove_cvref_t<decltype(m.self_match_group.get().value())>>(7));
            m.self_match_modifier.set(static_cast<std::remove_cvref_t<decltype(m.self_match_modifier.get().value())>>('O'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_7_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100, self_match_group 7, self_match_modifier 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.self_match_group.set(static_cast<std::remove_cvref_t<decltype(m.self_match_group.get().value())>>(7));
            m.self_match_modifier.set(static_cast<std::remove_cvref_t<decltype(m.self_match_modifier.get().value())>>('N'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->prevented.get().value()), 'Y');
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_7_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// transform deep_trade: IsoFillIsFlaggedAnIntermarketSweep
// Says (transform deep_trade): Trade resulted from an ISO
// Says (transform deep_trade): f=ISO (executes on IEX)
// Measured (transform deep_trade): 0x80 on 29,576 of the 99,184, each flagged alike on TOPS, DEEP and DEEP+, none on a cross's fill
BOOST_AUTO_TEST_CASE(VerifyDeepTradeIsoFillIsFlaggedAnIntermarketSweep) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '3'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_8_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '3', instruction 'f'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('f'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->aggressor_instruction.get().value()), 'i');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->aggressor_instruction.get().value()), 'f');
        }
        // Every Trade Report Message Deep published, in the order said.
        auto deep_trade_report_message = said(heard.deep, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(deep_ns::message_type::enum_type::trade_report_message); });
        BOOST_REQUIRE_EQUAL(deep_trade_report_message.size(), 2u);
        {
            const auto* m = deep_ns::trade_report_message::parse(reinterpret_cast<std::byte*>(deep_trade_report_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_extended_hours()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_odd_lot()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = deep_ns::trade_report_message::parse(reinterpret_cast<std::byte*>(deep_trade_report_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_extended_hours()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_odd_lot()), static_cast<std::int64_t>(0LL));
        }
        // Every Trade Report Message Tops published, in the order said.
        auto tops_trade_report_message = said(heard.tops, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(tops_ns::message_type::enum_type::trade_report_message); });
        BOOST_REQUIRE_EQUAL(tops_trade_report_message.size(), 2u);
        {
            const auto* m = tops_ns::trade_report_message::parse(reinterpret_cast<std::byte*>(tops_trade_report_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = tops_ns::trade_report_message::parse(reinterpret_cast<std::byte*>(tops_trade_report_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message DeepPlus published, in the order said.
        auto deepplus_order_executed_message = said(heard.deepplus, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(deepplus_ns::message_type::enum_type::order_executed_message); });
        BOOST_REQUIRE_EQUAL(deepplus_order_executed_message.size(), 2u);
        {
            const auto* m = deepplus_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(deepplus_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = deepplus_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(deepplus_order_executed_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(1LL));
        }
        // No Order Refused Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_8_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size(), 0u);
    });
}

