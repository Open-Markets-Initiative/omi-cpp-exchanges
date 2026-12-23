#define BOOST_TEST_MODULE flow_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include <deque>
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "outbound/Outbound.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"

// The unit tests of the flows Nasdaq Stock Market Complete publishes for Nasdaq.NsmEquities.Equities.Complete.Exchange: one for each outcome of each hop handed a
// message, run on the hop's part alone - its links stubbed, what it is handed framed as its link frames it, what it
// says kept - asserting each message the outcome sends and that none it never sends is said. An engine's state is set by
// a verification test witnessing the outcome; a sequencer or a feed is told the venue's instrument and handed the message,
// each field a term of the outcome's conditions compares set so the term holds.
// Set from Nasdaq.NsmEquities.Equities.MatchingEngine.Exchange.Verification, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway.Exchange.Verification, Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway.Exchange.Verification, Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed.Exchange.Verification.
// Each is written in the file of its flow (Flows1.cpp, Flows2.cpp, Flows3.cpp, Flows4.cpp, Flows5.cpp, Flows6.cpp, Flows7.cpp, Flows8.cpp, Flows9.cpp), compiled apart from the parts.

namespace {

// One framed message, handed to the part as its link hands it one.
struct Handed {
    std::string_view message;
    template <typename Take>
    bool read(Take&& take) { take(message); return true; }
};

// A link a part reads, holding what it is handed until the part reads it.
struct Held {
    std::deque<std::string> messages;
    template <typename Take>
    bool read(Take&& take) {
        if (messages.empty()) { return false; }
        const std::string message = std::move(messages.front());
        messages.pop_front();
        take(std::string_view(message));
        return true;
    }
};
// A feed's publisher, as its transforms publish through it: each message kept whole.
struct Published {
    std::vector<std::string>& kept;
    void publish_message(const char* bytes, std::size_t length) { kept.emplace_back(bytes, length); }
    void flush() {}
    void end_session() {}
};

// A service replaying a feed, as the feed hands it each message: let go.
struct Replayed {
    bool write(const char*, std::size_t) { return true; }
};
}

// The engine alone: what it is handed reaches it as its sequencer's link hands it, and every event it says is heard.
void on_engine(const std::function<void(Heard&, const Sender&)>& test) {
    Heard heard;
    auto event_emit = [&](const char* b, std::size_t n) { heard.ipc.emplace_back(b, n); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::boarda_instruments> engine(event_emit, trades);
    const std::function<void(const char*, std::size_t)> to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    const Sender send{ to_engine };
    test(heard, send);
}

// The inbound sequencer alone: an Instrument Message reaches it on the instrument store's link, anything else on a
// gateway's, and it is stepped until it has nothing more to do; what it hands its engine is heard.
void on_inbound(const std::function<void(Heard&, const Sender&)>& test) {
    Heard heard;
    auto emit = [&](const char* b, std::size_t n) { heard.ipc.emplace_back(b, n); };
    sim::components::Sequencer<decltype(emit)> sequencer(emit);
    Held listed;
    Held exchange_state_held;   // the exchange state's link: what a case says on it, or an empty exchange state, as a venue's first day is said one
    auto exchange_state = [&](const char* b, std::size_t n) { exchange_state_held.messages.emplace_back(b, n); };
    bool exchange_state_said = false;
    bool instrument_told = false;
    Held inbound;
    const std::function<void(const char*, std::size_t)> to_sequencer = [&](const char* b, std::size_t n) {
        if (sim::exchange_state::is_exchange_state(std::string_view(b, n))) {
            exchange_state_said = true;
            exchange_state_held.messages.emplace_back(b, n);
        } else {
            const bool listing = n > 2 && b[2] == sim::IpcType::Instrument;
            if (!exchange_state_said && (!listing || instrument_told)) {
                exchange_state_said = true;
                sim::exchange_state::emit_start(exchange_state, 0, std::string_view{});
                sim::exchange_state::emit_end(exchange_state, 0, std::string_view{}, 0, sim::exchange_state::basis);
            }
            instrument_told = instrument_told || listing;
            (listing ? listed : inbound).messages.emplace_back(b, n);
        }
        while (sequencer.step(listed, exchange_state_held, inbound)) {}
    };
    const Sender send{ to_sequencer };
    test(heard, send);
}

// The outbound sequencer alone: what it is handed is the first engine's, and what it tells the gateways and the feeds,
// and asks an engine to break, is heard.
void on_outbound(const std::function<void(Heard&, const Sender&)>& test) {
    Heard heard;
    auto tell = [&](const char* b, std::size_t n) { heard.ipc.emplace_back(b, n); };
    auto broke = [&](std::size_t, const char* b, std::size_t n) { heard.ipc.emplace_back(b, n); };
    sim::components::Outbound<decltype(tell), decltype(broke)> outbound(tell, broke);
    const std::function<void(const char*, std::size_t)> to_outbound = [&](const char* b, std::size_t n) { outbound.heard(1, std::string_view(b, n)); };
    const Sender send{ to_outbound };
    test(heard, send);
}

// TotalView alone: its transforms, as its component runs them, handed each Ipc message and publishing into what is heard.
void on_totalview(const std::function<void(Heard&, const Sender&)>& test) {
    Heard heard;
    Published totalview{ heard.totalview };
    Replayed to_glimpse;
    Replayed to_totalviewtcp;
    bool totalview_started = false;   // the start of the day sent: it is sent once
    sim::Listed totalview_listed;   // what the instrument store said of each instrument, as the engine said it on
    // Market data: each feed's events, translated by the transforms declared for it (NsmEquities.Ipc.Transforms.xml).
    sim::IpcRouteEventServer totalview_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // trade_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (t.replaced_order_id.get().value() != 0) {
                auto totalview_replaced_traded = sim::to_totalview_replaced_traded(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
            }
            if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'N') {
                auto totalview_order_executed = sim::to_totalview_order_executed(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
            }
            if (static_cast<char>(t.resting_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                auto totalview_crossed_resting = sim::to_totalview_crossed_resting(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
            }
            if (static_cast<char>(t.aggressor_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                auto totalview_crossed_aggressor = sim::to_totalview_crossed_aggressor(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
            }
            if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.aggressor_display.get().value()) != 'N') {
                auto totalview_discretion_taken = sim::to_totalview_discretion_taken(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
            }
            if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                auto totalview_hidden_executed = sim::to_totalview_hidden_executed(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
            }
            if (static_cast<char>(t.auction.get().value()) == 'A') {
                auto totalview_extended_executed = sim::to_totalview_extended_executed(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
            }
            if (static_cast<char>(t.auction.get().value()) == 'E') {
                auto totalview_extended_life_executed = sim::to_totalview_extended_life_executed(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // order_rested_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(o.display.get().value()) == 'Y' && static_cast<char>(o.repriced.get().value()) != 'Y') {
                auto totalview_add_order = sim::to_totalview_add_order(o, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
            }
            if (static_cast<char>(o.display.get().value()) == 'A' && static_cast<char>(o.repriced.get().value()) != 'Y') {
                auto totalview_add_order_attributed = sim::to_totalview_add_order_attributed(o, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
            }
            if (static_cast<char>(o.repriced.get().value()) == 'Y' && static_cast<char>(o.display.get().value()) != 'N') {
                auto totalview_order_repriced = sim::to_totalview_order_repriced(o, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // order_canceled_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(c.display.get().value()) == 'Y') {
                auto totalview_order_delete = sim::to_totalview_order_delete(c, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_eliminated_message& e) {
            // order_eliminated_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(e.display.get().value()) == 'Y') {
                auto totalview_order_expired = sim::to_totalview_order_expired(e, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::phase_announced_message& s) {
            // The start of the day, once for the venue: the first time s says the day has started.
            if (!totalview_started && static_cast<char>(s.announcement.get().value()) == 'O') {
                totalview_started = true;
                auto totalview_start_of_messages = sim::to_totalview_start_of_messages(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_start_of_messages), sizeof totalview_start_of_messages);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_start_of_messages), sizeof totalview_start_of_messages);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_start_of_messages), sizeof totalview_start_of_messages);
                for (const auto& instrument : totalview_listed.instruments()) {
                    auto totalview_stock_directory = sim::to_totalview_stock_directory(s, instrument, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                }
                for (const auto& instrument : totalview_listed.instruments()) {
                    auto totalview_reg_sho_spin = sim::to_totalview_reg_sho_spin(s, instrument, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                    auto totalview_trading_action_spin = sim::to_totalview_trading_action_spin(s, instrument, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                }
                for (const auto& instrument : totalview_listed.instruments()) {
                    auto totalview_market_participant_spin = sim::to_totalview_market_participant_spin(s, instrument, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                }
            }
            // phase_announced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(s.announcement.get().value()) != 'O' && static_cast<char>(s.announcement.get().value()) != 'C' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZVZZT") {
                auto totalview_system_event = sim::to_totalview_system_event(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXZZT") {
                auto totalview_end_of_messages = sim::to_totalview_end_of_messages(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'H' && s.release.get().value() != 0) {
                auto totalview_ipo_quoting_period_update = sim::to_totalview_ipo_quoting_period_update(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'W' && s.reason.get_trimmed().value() != std::string_view{"IPOE"}) {
                auto totalview_ipo_postponed = sim::to_totalview_ipo_postponed(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'W' && s.release.get().value() != 0) {
                auto totalview_ipo_postponed_release = sim::to_totalview_ipo_postponed_release(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"IPOE"}) {
                auto totalview_ipo_extended = sim::to_totalview_ipo_extended(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
            }
            if (s.reason.get_trimmed().value() != std::string_view{"OPER"} && (static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T') && (s.reason.get_trimmed().value() != std::string_view{"LUDP"} && s.reason.get_trimmed().value() != std::string_view{"LUDS"})) {
                auto totalview_stock_trading_action = sim::to_totalview_stock_trading_action(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"OPER"} && (static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                auto totalview_operational_halt = sim::to_totalview_operational_halt(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
            }
            if ((s.reason.get_trimmed().value() == std::string_view{"LUDP"} || s.reason.get_trimmed().value() == std::string_view{"LUDS"})) {
                auto totalview_luld_pause = sim::to_totalview_luld_pause(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'q' && s.reason.get_trimmed().value() != std::string_view{"OPER"}) {
                auto totalview_quotation = sim::to_totalview_quotation(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'q' && s.reason.get_trimmed().value() != std::string_view{"IPOQ"}) {
                auto totalview_quotation_collar = sim::to_totalview_quotation_collar(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
            }
            if ((s.reason.get_trimmed().value() == std::string_view{"LUDP"} || s.reason.get_trimmed().value() == std::string_view{"LUDS"})) {
                auto totalview_luld_collar = sim::to_totalview_luld_collar(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'X') {
                auto totalview_luld_collar_extended = sim::to_totalview_luld_collar_extended(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"MWC1"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                auto totalview_mwcb_status_1 = sim::to_totalview_mwcb_status_1(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"MWC2"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                auto totalview_mwcb_status_2 = sim::to_totalview_mwcb_status_2(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"MWC3"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                auto totalview_mwcb_status_3 = sim::to_totalview_mwcb_status_3(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXZZT") {
                auto totalview_mwcb_decline_level = sim::to_totalview_mwcb_decline_level(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
            }
            totalview.flush();
            if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXZZT") totalview.end_session();
        },
        [&](const sim::ipc_ns::cross_completed_message& q) {
            // cross_completed_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(q.cross.get().value()) != 'I') {
                auto totalview_cross_trade = sim::to_totalview_cross_trade(q, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_cross_trade), sizeof totalview_cross_trade);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_cross_trade), sizeof totalview_cross_trade);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_cross_trade), sizeof totalview_cross_trade);
            }
            if (static_cast<char>(q.cross.get().value()) == 'I' && q.quantity.get().value() != 0) {
                auto totalview_halt_cross_trade = sim::to_totalview_halt_cross_trade(q, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::imbalance_indicated_message& i) {
            // imbalance_indicated_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(i.imbalance_direction.get().value()) != 'O') {
                auto totalview_noii = sim::to_totalview_noii(i, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_noii), sizeof totalview_noii);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_noii), sizeof totalview_noii);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_noii), sizeof totalview_noii);
            }
            if (static_cast<char>(i.imbalance_direction.get().value()) == 'O') {
                auto totalview_noii_insufficient = sim::to_totalview_noii_insufficient(i, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_replaced_message& w) {
            // order_replaced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(w.showing.get().value()) == 'C' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replace = sim::to_totalview_order_replace(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
            }
            if (static_cast<char>(w.showing.get().value()) == 'W' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_away = sim::to_totalview_order_replaced_away(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
            }
            if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_moved = sim::to_totalview_order_replaced_moved(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
            }
            if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.display.get().value()) != 'A' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_moved_add = sim::to_totalview_order_replaced_moved_add(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
            }
            if (static_cast<char>(w.showing.get().value()) == 'A' && static_cast<char>(w.display.get().value()) != 'A' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_added = sim::to_totalview_order_replaced_added(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
            }
            if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.display.get().value()) != 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_moved_add_attributed = sim::to_totalview_order_replaced_moved_add_attributed(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
            }
            if (static_cast<char>(w.showing.get().value()) == 'A' && static_cast<char>(w.display.get().value()) != 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_added_attributed = sim::to_totalview_order_replaced_added_attributed(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_reduced_message& y) {
            // order_reduced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(y.display.get().value()) == 'Y') {
                auto totalview_order_cancel = sim::to_totalview_order_cancel(y, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::trade_broken_message& x) {
            // trade_broken_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            auto totalview_broken_trade = sim::to_totalview_broken_trade(x, totalview_listed);
            totalview.publish_message(reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
            sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
            sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
            totalview.flush();
        },
        [&](const sim::ipc_ns::price_test_message& r) {
            // price_test_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                auto totalview_reg_sho_triggered = sim::to_totalview_reg_sho_triggered(r, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
            }
            if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                auto totalview_reg_sho_continued = sim::to_totalview_reg_sho_continued(r, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::instrument_message& l) { totalview_listed.on_instrument(l); });
    const std::function<void(const char*, std::size_t)> to_feed = [&](const char* b, std::size_t n) { totalview_events.on_message(std::string_view(b, n)); };
    const Sender send{ to_feed };
    test(heard, send);
}

// Not built: OuchEnterOrder Admit:Invalid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchEnterOrder Admit:Risk at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchEnterOrder Admit:Disabled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchEnterOrder Admit:Busy at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchEnterOrder Admit:Admitted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchEnterOrder Match:Refused/Phase at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Refused/Peg at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Refused/Type at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Refused/Lifetime at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Refused/Slid at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Refused/Aggressive at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Refused/Tick at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, every test witnessing it (ouch_rejected_tick.OrderOffItsIncrementIsRefused) steps outside the Ipc, which an engine alone is not handed.
// Not built: OuchEnterOrder Match:Accepted/Rested at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Accepted/Traded/Rested at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Accepted/Traded/Refreshed at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Accepted/Prevented at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder Match:Accepted/Repriced at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchEnterOrder AnswerRefused:Other at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Peg at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Pegging at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Type at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Cross at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Unreferenced at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Aggressive at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:FatFinger at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:LimitProtection at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Tick at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Midpoint at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Halted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Floor at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Closed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRefused:Slid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerAccepted:Live at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerAccepted:Dead at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerFill:Executed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerEliminated:Immediate at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerEliminated:Market at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder PublishRested:Added at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchEnterOrder PublishRested:Attributed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == A.
// Not built: OuchEnterOrder PublishRested:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchEnterOrder PublishFill:Executed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: OuchEnterOrder PublishFill:Hidden at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: OuchEnterOrder PublishFill:DiscretionTaken at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: OuchEnterOrder PublishFill:ExtendedClose at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == A.
// Not built: OuchEnterOrder PublishEliminated:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchEnterOrder PublishEliminated:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchEnterOrder AnswerPrevented:AiqCanceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerPreventedReduced:AiqReduced at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchEnterOrder PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchEnterOrder PublishReduced:Canceled at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchEnterOrder PublishReduced:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchEnterOrder AnswerRested:Restated at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder AnswerRested:PriorityUpdated at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchEnterOrder PublishRestedAgain:Added at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchEnterOrder PublishRestedAgain:Attributed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == A.
// Not built: OuchEnterOrder PublishRestedAgain:Repriced at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Repriced the model states meets its term Field:Repriced == Y.
// Not built: OuchEnterOrder PublishRestedAgain:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixNewOrder Admit:Invalid at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives NewOrderSingle of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder Admit:Admitted at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives NewOrderSingle of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder Enter:Invalid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder Enter:Risk at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder Enter:Disabled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder Enter:Busy at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder Enter:Admitted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enter Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder Match:Refused/Phase at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Refused/Peg at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Refused/Type at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Refused/Lifetime at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Refused/Slid at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Refused/Aggressive at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Refused/Tick at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, every test witnessing it (ouch_rejected_tick.OrderOffItsIncrementIsRefused) steps outside the Ipc, which an engine alone is not handed.
// Not built: FixNewOrder Match:Accepted/Rested at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Accepted/Traded/Rested at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Accepted/Traded/Refreshed at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Accepted/Prevented at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder Match:Accepted/Repriced at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixNewOrder AnswerRefused:Other at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Peg at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Pegging at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Type at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Cross at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Unreferenced at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Aggressive at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:FatFinger at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:LimitProtection at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Tick at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Midpoint at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Halted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Floor at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Closed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRefused:Slid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerAccepted:Live at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerAccepted:Dead at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerFill:Executed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerEliminated:Immediate at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerEliminated:Market at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder PublishRested:Added at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: FixNewOrder PublishRested:Attributed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == A.
// Not built: FixNewOrder PublishRested:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixNewOrder PublishFill:Executed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: FixNewOrder PublishFill:Hidden at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: FixNewOrder PublishFill:DiscretionTaken at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: FixNewOrder PublishFill:ExtendedClose at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == A.
// Not built: FixNewOrder PublishEliminated:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: FixNewOrder PublishEliminated:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixNewOrder AnswerPrevented:AiqCanceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerPreventedReduced:AiqReduced at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: FixNewOrder PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixNewOrder PublishReduced:Canceled at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: FixNewOrder PublishReduced:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixNewOrder AnswerRested:Restated at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder AnswerRested:PriorityUpdated at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder PublishRestedAgain:Added at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: FixNewOrder PublishRestedAgain:Attributed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == A.
// Not built: FixNewOrder PublishRestedAgain:Repriced at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Repriced the model states meets its term Field:Repriced == Y.
// Not built: FixNewOrder PublishRestedAgain:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixNewOrder TellRejected:Rejected at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Rejected Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder TellAccepted:New at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixNewOrder TellAccepted:Unfilled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, its condition 'Field:Order State == D and Entered.TimeInForce == 3' is not read as terms, so no message can be made to meet it.
// Not built: FixNewOrder TellAccepted:Slid at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, its condition 'Field:Order State == D and Entered.DisplayInst is post-only' is not read as terms, so no message can be made to meet it.
// Not built: FixNewOrder TellAccepted:Closed at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, its condition 'Field:Order State == D and the order is neither' is not read as terms, so no message can be made to meet it.
// Not built: FixNewOrder TellFilled:Partial at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Order Executed Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder TellFilled:Filled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Order Executed Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder TellEliminated:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder TellPrevented:Prevented at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives AIQ Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixNewOrder TellPrevented:Restated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives AIQ Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchCancelOrder Admit:Cancel at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchCancelOrder Admit:Reduce at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchCancelOrder Match:Pending at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchCancelOrder MatchReduce:Refused at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchCancelOrder AnswerCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchCancelOrder AnswerCancelPending:Pending at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchCancelOrder AnswerReduced:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchCancelOrder AnswerReduceRefused:Rejected at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchCancelOrder PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchCancelOrder PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchCancelOrder PublishReduced:Canceled at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchCancelOrder PublishReduced:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchModifyOrder Admit:Side at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Modify Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchModifyOrder Admit:Risk at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Modify Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchModifyOrder Admit:Admitted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Modify Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchModifyOrder Match:Refused at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchModifyOrder AnswerCanceled:Restricted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchModifyOrder AnswerCanceled:Modified at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchModifyOrder AnswerReduceRefused:Rejected at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchModifyOrder PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchModifyOrder PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchModifyOrder PublishReduced:Canceled at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchModifyOrder PublishReduced:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchMassCancel Admit:Admitted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Mass Cancel Request Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchMassCancel Match:Pending at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchMassCancel AnswerCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchMassCancel AnswerCancelPending:Pending at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchMassCancel PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchMassCancel PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixCancel Admit:Unknown at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives OrderCancelRequest of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixCancel Admit:TooLate at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives OrderCancelRequest of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixCancel Admit:Admitted at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives OrderCancelRequest of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixCancel Enter:Cancel at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixCancel Match:Pending at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixCancel AnswerCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixCancel AnswerCancelPending:Pending at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixCancel PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: FixCancel PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixCancel TellAsked:Canceled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixCancel TellPending:Pending at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder Admit:Invalid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder Admit:Risk at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder Admit:Busy at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder Admit:Admitted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder MatchCancel:Canceled at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchReplaceOrder AnswerCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder Match:Refused/Phase at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchReplaceOrder Match:Refused/Cross at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchReplaceOrder Match:Refused/FatFinger at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchReplaceOrder Match:Refused/LimitProtection at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchReplaceOrder Match:Refused/Tick at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchReplaceOrder Match:Replaced/Rested at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchReplaceOrder Match:Replaced/Traded at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchReplaceOrder AnswerRefused:Rejected at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder AnswerReplaced:Live at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder AnswerReplaced:Dead at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder AnswerFill:Executed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchReplaceOrder PublishReplaced:Replaced at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == C.
// Not built: OuchReplaceOrder PublishReplaced:Away at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == W.
// Not built: OuchReplaceOrder PublishReplaced:Moved at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == M.
// Not built: OuchReplaceOrder PublishReplaced:MovedAttributed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == M.
// Not built: OuchReplaceOrder PublishReplaced:Added at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == A.
// Not built: OuchReplaceOrder PublishReplaced:AddedAttributed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == A.
// Not built: OuchReplaceOrder PublishReplaced:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, its condition 'Field:Showing == N or Field:Arrival == Y' is not read as terms, so no message can be made to meet it.
// Not built: OuchReplaceOrder PublishFill:Executed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: OuchReplaceOrder PublishFill:Hidden at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: OuchReplaceOrder PublishFill:DiscretionTaken at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: OuchReplaceOrder PublishFill:ExtendedClose at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == A.
// Not built: FixReplace Admit:Unknown at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives OrderCancelReplaceRequest of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace Admit:TooLate at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives OrderCancelReplaceRequest of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace Admit:Lowered at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives OrderCancelReplaceRequest of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace Admit:Admitted at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives OrderCancelReplaceRequest of Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace Enter:Invalid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace Enter:Risk at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace Enter:Busy at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace Enter:Admitted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace MatchCancel:Canceled at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace AnswerCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace Match:Refused/Phase at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace Match:Refused/Cross at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace Match:Refused/FatFinger at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace Match:Refused/LimitProtection at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace Match:Refused/Tick at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace Match:Replaced/Rested at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace Match:Replaced/Traded at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace AnswerRefused:Rejected at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace AnswerReplaced:Live at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace AnswerReplaced:Dead at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace AnswerFill:Executed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace PublishReplaced:Replaced at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == C.
// Not built: FixReplace PublishReplaced:Away at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == W.
// Not built: FixReplace PublishReplaced:Moved at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == M.
// Not built: FixReplace PublishReplaced:MovedAttributed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == M.
// Not built: FixReplace PublishReplaced:Added at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == A.
// Not built: FixReplace PublishReplaced:AddedAttributed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Showing the model states meets its term Field:Showing == A.
// Not built: FixReplace PublishReplaced:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, its condition 'Field:Showing == N or Field:Arrival == Y' is not read as terms, so no message can be made to meet it.
// Not built: FixReplace PublishFill:Executed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: FixReplace PublishFill:Hidden at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: FixReplace PublishFill:DiscretionTaken at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == N.
// Not built: FixReplace PublishFill:ExtendedClose at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction == A.
// Not built: FixReplace TellReplaceRejected:Refused at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Rejected Order Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace TellCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace TellCanceled:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace TellReplaced:Replaced at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Replaced Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace TellReplaced:Dead at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Replaced Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace TellFilled:Partial at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Order Executed Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace TellFilled:Filled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Order Executed Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace LowerEnter:Reduce at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace LowerMatchReduce:Refused at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: FixReplace LowerAnswerCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace LowerAnswerReduced:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace LowerAnswerReduceRefused:Rejected at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: FixReplace LowerPublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: FixReplace LowerPublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixReplace LowerPublishReduced:Canceled at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: FixReplace LowerPublishReduced:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: FixReplace TellLowered:Replaced at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace TellLowered:Canceled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: FixReplace TellLowerRefused:Refused at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Cancel Reject Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchDisableOrderEntry Admit:Answered at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Disable Order Entry Request Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchEnableOrderEntry Admit:Answered at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Enable Order Entry Request Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchAccountQuery Admit:Answered at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, it receives Account Query Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: PhaseChange Change:Unchanged at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: PhaseChange AnnounceOuch:StartOfDay at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: PhaseChange AnnounceOuch:Unsaid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: PhaseChange AnnounceTotalView:Started at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == O.
// Not built: PhaseChange AnnounceTotalView:Hours at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == S.
// Not built: Uncross Change:Crossed/PriceTested at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Uncross Change:Crossed/Whole at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Uncross Change:Halted at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Uncross AnnounceOuch:Unsaid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Uncross AnnounceTotalView:Event at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == Q.
// Not built: Uncross AnswerFillOuch:Executed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Uncross PublishFill:Crossed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction != N.
// Not built: Uncross PublishFill:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: Uncross PublishCross:Printed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Cross the model states meets its term Field:Cross != I.
// Not built: Uncross AnswerEliminatedOuch:Halted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Uncross AnswerEliminatedOuch:Immediate at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Uncross AnswerEliminatedOuch:Market at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Uncross AnswerEliminatedOuch:Day at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Uncross PublishEliminated:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: Uncross PublishEliminated:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: Uncross AnswerCanceledOuch:Protected at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Uncross PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: Uncross PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: Uncross PublishPriceTest:Restricted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Price Test Reason the model states meets its term Field:Price Test Reason == T.
// Not built: Uncross PublishPriceTest:Continued at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Price Test Reason the model states meets its term Field:Price Test Reason == C.
// Not built: Uncross AnswerFillFix:Partial at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Order Executed Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Uncross AnswerFillFix:Filled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Order Executed Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Uncross AnswerEliminatedFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Uncross AnswerCanceledFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Halt Change:Halted/NoneCanceled at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Halt Change:Untaken at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Halt AnnounceOuch:Unsaid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Halt AnnounceTotalView:Trading at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == H.
// Not built: Halt AnnounceTotalView:Ipo at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == H.
// Not built: Halt AnnounceTotalView:Paused at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, its condition 'Field:Reason == LUDP or Field:Reason == LUDS' is not read as terms, so no message can be made to meet it.
// Not built: Halt AnnounceTotalView:Operational at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Reason the model states meets its term Field:Reason == OPER.
// Not built: Halt AnnounceTotalView:CircuitBreaker at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, its condition 'Field:Reason == MWC1 or Field:Reason == MWC2 or Field:Reason == MWC3' is not read as terms, so no message can be made to meet it.
// Not built: Halt AnswerCanceledOuch:SystemCanceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Halt PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: Halt PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: Halt AnswerCanceledFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Quote Change:Untaken at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Quote AnnounceOuch:Unsaid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Quote AnnounceTotalView:Collared at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == q.
// Not built: Quote AnnounceTotalView:Ipo at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == q.
// Not built: Postpone Change:Untaken at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Postpone AnnounceOuch:Unsaid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Postpone AnnounceTotalView:Postponed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == W.
// Not built: Resume Change:Crossed/Whole at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Resume Change:Uncrossed at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Resume Change:Untaken at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Resume AnnounceOuch:Unsaid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Resume AnnounceTotalView:Trading at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == T.
// Not built: Resume AnswerFillOuch:Executed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Resume PublishFill:Crossed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Auction the model states meets its term Field:Auction != N.
// Not built: Resume PublishFill:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: Resume PublishCross:Printed at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Cross the model states meets its term Field:Cross == I.
// Not built: Resume PublishCross:Unprinted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: Resume AnswerEliminatedOuch:Immediate at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Resume PublishEliminated:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: Resume PublishEliminated:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: Resume AnswerFillFix:Partial at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Order Executed Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Resume AnswerFillFix:Filled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Order Executed Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Resume AnswerEliminatedFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Indicate Indicate:Uncollected at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: Indicate PublishIndicated:Indicated at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Imbalance Direction the model states meets its term Field:Imbalance Direction != O.
// Not built: Indicate PublishIndicated:Insufficient at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Imbalance Direction the model states meets its term Field:Imbalance Direction == O.
// Not built: Expire AnswerEliminatedOuch:Timed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Expire AnswerEliminatedOuch:Restricted at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: Expire PublishEliminated:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: Expire PublishEliminated:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: Expire AnswerEliminatedFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: EndOfDay Change:Unchanged at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: EndOfDay AnnounceOuch:EndOfDay at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: EndOfDay AnnounceOuch:Unsaid at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: EndOfDay AnnounceTotalView:SystemHoursEnded at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == E.
// Not built: EndOfDay AnnounceTotalView:MessagesEnded at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Announcement the model states meets its term Field:Announcement == C.
// Not built: EndOfDay AnswerEliminatedOuch:Extended at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: EndOfDay AnswerEliminatedOuch:Timed at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: EndOfDay PublishEliminated:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: EndOfDay PublishEliminated:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: EndOfDay AnswerEliminatedFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: Book Book:Said at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchCancelOnDisconnect Match:Pending at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchCancelOnDisconnect AnswerCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchCancelOnDisconnect AnswerCancelPending:Pending at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchCancelOnDisconnect PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchCancelOnDisconnect PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchCancelOnDisconnect AnswerCanceledFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchCancelOnDisconnect AnswerCancelPendingFix:Pending at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchRiskBreach Breach:KillSwitch at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its condition 'Client:KillSwitch and (Held.Executed > Client.Dollars or Held.Notional > Client.Dollars)' is not read as terms, so no message can be made to meet it.
// Not built: OuchRiskBreach Breach:GrossExposureCanceling at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its condition 'Client:GrossExposureCheck and Client.CancelOpenOrders == Yes and Held.Measure > Client.Dollars' is not read as terms, so no message can be made to meet it.
// Not built: OuchRiskBreach Breach:GrossExposureStopping at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its condition 'Client:GrossExposureCheck and Client.CancelOpenOrders != Yes and Held.Measure > Client.Dollars' is not read as terms, so no message can be made to meet it.
// Not built: OuchRiskBreach Breach:Within at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its condition '(not Client:KillSwitch and not Client:GrossExposureCheck) or no Held measure > Client.Dollars' is not read as terms, so no message can be made to meet it.
// Not built: OuchRiskBreach Match:Pending at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OuchRiskBreach AnswerCanceled:Canceled at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchRiskBreach AnswerCancelPending:Pending at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: OuchRiskBreach PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: OuchRiskBreach PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: OuchRiskBreach AnswerCanceledFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OuchRiskBreach AnswerCancelPendingFix:Pending at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: BreakTrade Operate:Asked at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: BreakTrade Operate:Refused/UnknownRequest at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: BreakTrade Operate:Refused/UnknownReason at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: BreakTrade Operate:Refused/Malformed at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: BreakTrade Renumber:Asked at Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer, no value of Execution Id the model states meets its term Field:Execution Id == Numbered.
// Not built: BreakTrade Renumber:Unnumbered at Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer, no value of Execution Id the model states meets its term Field:Execution Id != Numbered.
// Not built: BreakTrade Break:Broken at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, every test witnessing it (fix_trade_broken_filled.FullFillBrokenIsCanceledByItsReport, fix_trade_broken_partially_filled.PartialFillBrokenIsCanceledByItsReport) steps outside the Ipc, which an engine alone is not handed.
// Not built: BreakTrade Break:Unmatched at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: BreakTrade AnswerBroken:Broken at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: BreakTrade AnswerBrokenFix:Filled at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Broken Trade Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: BreakTrade AnswerBrokenFix:Partial at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Broken Trade Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: SupervisoryCancel Operate:Asked at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: SupervisoryCancel Operate:Refused at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: SupervisoryCancel Withdraw:Withdrawn at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: SupervisoryCancel Withdraw:Unheld at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: SupervisoryCancel AnswerCanceled:Supervisory at Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, its part, Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway, is of family Gateway, which has no fixture in this cut.
// Not built: SupervisoryCancel PublishCanceled:Deleted at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Display the model states meets its term Field:Display == Y.
// Not built: SupervisoryCancel PublishCanceled:Unshown at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, it sends nothing and states no never, so a feed alone shows nothing of it.
// Not built: SupervisoryCancel AnswerCanceledFix:Eliminated at Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, it receives Canceled Message of Nasdaq.NsmEquities.Orders.Ouch.v5.0, which is no message the venue's Ipc frames: a part of family Gateway handed a protocol's message has no fixture in this cut.
// Not built: OperatorChange Operate:Asked at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: OperatorChange Operate:Refused/UnknownChange at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: OperatorChange Operate:Refused/Malformed at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: OperatorChange Sequence:Made at Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer, no value of Phase Change the model states meets its term Field:Phase Change == H.
// Not built: OperatorChange Change:Changed at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: OperatorChange Take:Taken at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: AdjustSchedule Operate:Asked at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: AdjustSchedule Operate:Refused/UnknownChange at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: AdjustSchedule Operate:Refused/Malformed at Nasdaq.NsmEquities.Equities.Complete.Market.Operations, its part, Nasdaq.NsmEquities.Equities.Complete.Market.Operations, is of family Operations, which has no fixture in this cut.
// Not built: AdjustSchedule Sequence:Made at Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer, its condition 'the change is already made, or is none of that security's day' is not read as terms, so no message can be made to meet it.
// Not built: AdjustSchedule Take:Taken at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: ListInstrument Take:Listed at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: KeepRestriction End:Kept at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: KeepRestriction Keep:Kept at Nasdaq.NsmEquities.Equities.Complete.ExchangeState, its part, Nasdaq.NsmEquities.Equities.Complete.ExchangeState, is of family ExchangeState, which has no fixture in this cut.
// Not built: ContinueRestriction Say:Said at Nasdaq.NsmEquities.Equities.Complete.ExchangeState, its part, Nasdaq.NsmEquities.Equities.Complete.ExchangeState, is of family ExchangeState, which has no fixture in this cut.
// Not built: ContinueRestriction Take:Continued at Nasdaq.NsmEquities.Equities.Complete.Matching.Engine, no verification test witnesses it, so nothing states the engine's state it is taken in.
// Not built: ContinueRestriction PublishPriceTest:Continued at Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed, no value of Price Test Reason the model states meets its term Field:Price Test Reason == C.

