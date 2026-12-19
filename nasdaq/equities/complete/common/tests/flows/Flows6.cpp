// The unit tests of Halt, Quote, Postpone, Resume, Indicate, Expire:
// each run on its hop's part alone, which the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// Nasdaq.NsmEquities.Equities.Complete.Halt.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Halted/CanceledBack.
BOOST_AUTO_TEST_CASE(VerifyHaltChangeHaltedCanceledBack) {
    bool taken = false;
    // In the state MidpointPegPostOnly.MidpointPegPostOnlyIsCanceledBackAsAHaltIsDeclared sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 110000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 110600, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110600));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 111000, quantity 100, peg 'M', post_only 'P'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(111000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('P'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'H'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
                send(sim::IpcType::PhaseRequest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to PassCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Halt.Flow: hop PassAnnounced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyHaltPassAnnouncedPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Announced Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::phase_announced_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::PhaseAnnounced, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to AnnounceOuch.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Halt.Flow: hop PassCanceled (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyHaltPassCanceledPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Order Canceled Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_canceled_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderCanceled, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to AnswerCanceledOuch.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Quote.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Quoting.
// When State:Halted.
BOOST_AUTO_TEST_CASE(VerifyQuoteChangeQuoting) {
    bool taken = false;
    // In the state CrossOnly.IocCollectedInAHaltIsCanceledAfterTheHaltCross sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'H', reason 'O1'
            {
                sim::ipc_ns::phase_request_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
                m.reason.set(static_cast<std::remove_cvref_t<decltype(m.reason.get().value())>>("O1"));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 200, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'R'
            {
                sim::ipc_ns::phase_request_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
                send(sim::IpcType::PhaseRequest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
        });
    }
    // In the state Expiring.ExtendedAndTimedOrdersExpireAsTheDayEnds sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'L'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'X'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'F'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('F'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'C'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100, time_in_force '5'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('5'));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 20000, quantity 100, time_in_force '6', expire_time 86399
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(20000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('6'));
                m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(86399));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'E'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('E'));
                send(sim::IpcType::PhaseRequest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Quote.Flow: hop PassAnnounced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyQuotePassAnnouncedPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Announced Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::phase_announced_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::PhaseAnnounced, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to AnnounceOuch.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Postpone.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Postponed.
// When State:Halted.
BOOST_AUTO_TEST_CASE(VerifyPostponeChangePostponed) {
    bool taken = false;
    // In the state CrossOnly.IocCollectedInAHaltIsCanceledAfterTheHaltCross sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'H', reason 'O1'
            {
                sim::ipc_ns::phase_request_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
                m.reason.set(static_cast<std::remove_cvref_t<decltype(m.reason.get().value())>>("O1"));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 200, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'R'
            {
                sim::ipc_ns::phase_request_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
                send(sim::IpcType::PhaseRequest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
        });
    }
    // In the state Expiring.ExtendedAndTimedOrdersExpireAsTheDayEnds sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'L'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'X'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'F'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('F'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'C'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100, time_in_force '5'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('5'));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 20000, quantity 100, time_in_force '6', expire_time 86399
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(20000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('6'));
                m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(86399));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'E'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('E'));
                send(sim::IpcType::PhaseRequest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Postpone.Flow: hop PassAnnounced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyPostponePassAnnouncedPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Announced Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::phase_announced_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::PhaseAnnounced, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to AnnounceOuch.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Resume.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Crossed/Immediate.
BOOST_AUTO_TEST_CASE(VerifyResumeChangeCrossedImmediate) {
    bool taken = false;
    // In the state CrossOnly.IocCollectedInAHaltIsCanceledAfterTheHaltCross sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'H', reason 'O1'
            {
                sim::ipc_ns::phase_request_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
                m.reason.set(static_cast<std::remove_cvref_t<decltype(m.reason.get().value())>>("O1"));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 200, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'R'
            {
                sim::ipc_ns::phase_request_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
                send(sim::IpcType::PhaseRequest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Trade Message, 1 or more, said after it: the outcome sends it on to PassTrade.
            const auto said_trade_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
            BOOST_REQUIRE_GE(said_trade_message.size(), 1u);
            // Cross Completed Message, 1 or more, said after it: the outcome sends it on to PassCross.
            const auto said_cross_completed_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
            BOOST_REQUIRE_GE(said_cross_completed_message.size(), 1u);
            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Resume.Flow: hop PassAnnounced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyResumePassAnnouncedPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Phase Announced Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::phase_announced_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::PhaseAnnounced, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to AnnounceOuch.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Resume.Flow: hop PassTrade (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyResumePassTradePassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Trade Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::trade_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::Trade, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Trade Message, 1 or more, said after it: the outcome sends it on to AnswerFillOuch.
            const auto said_trade_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
            BOOST_REQUIRE_GE(said_trade_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Resume.Flow: hop PassCross (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyResumePassCrossPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Cross Completed Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::cross_completed_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::CrossCompleted, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Cross Completed Message, 1 or more, said after it: the outcome sends it on to PublishCross.
            const auto said_cross_completed_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
            BOOST_REQUIRE_GE(said_cross_completed_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Resume.Flow: hop PassEliminated (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyResumePassEliminatedPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Order Eliminated Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_eliminated_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderEliminated, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to AnswerEliminatedOuch.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Indicate.Flow: hop Indicate (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Indicated.
BOOST_AUTO_TEST_CASE(VerifyIndicateIndicateIndicated) {
    bool taken = false;
    // In the state OrderImbalanceIndicator.EarlyIndicationStatesNoIndicativePrices sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100, cross_type 'O'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('O'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Imbalance Request Message on Ipc: symbol 'ZVZZT', cross 'O', early 'Y'
            {
                sim::ipc_ns::imbalance_request_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.cross.set(static_cast<std::remove_cvref_t<decltype(m.cross.get().value())>>('O'));
                m.early.set(static_cast<std::remove_cvref_t<decltype(m.early.get().value())>>('Y'));
                send(sim::IpcType::ImbalanceRequest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ImbalanceIndicated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Imbalance Indicated Message, 1 or more, said after it: the outcome sends it on to PassIndicated.
            const auto said_imbalance_indicated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ImbalanceIndicated; });
            BOOST_REQUIRE_GE(said_imbalance_indicated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Indicate.Flow: hop PassIndicated (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyIndicatePassIndicatedPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Imbalance Indicated Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::imbalance_indicated_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::ImbalanceIndicated, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ImbalanceIndicated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Imbalance Indicated Message, 1 or more, said after it: the outcome sends it on to PublishIndicated.
            const auto said_imbalance_indicated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ImbalanceIndicated; });
            BOOST_REQUIRE_GE(said_imbalance_indicated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Expire.Flow: hop Expire (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Expired.
// When Field:Order.ExpireTime <= Clock.
BOOST_AUTO_TEST_CASE(VerifyExpireExpireExpired) {
    bool taken = false;
    // In the state PriceBand.RestingBuyTheUpperBandMovesBelowIsCanceled sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: timestamp 1000000000, order_id 1, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 1000000000, order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 3, symbol 'ZVZZT', side 'B', price 11800, quantity 500, min_qty 500, display 'N'
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(11800));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(500));
                m.min_qty.set(static_cast<std::remove_cvref_t<decltype(m.min_qty.get().value())>>(500));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 4, symbol 'ZVZZT', side 'S', price 9000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 5, symbol 'ZVZZT', side 'B', price 9000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Clock Message on Ipc: timestamp 41000000000
            {
                sim::ipc_ns::clock_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(41000000000));
                send(sim::IpcType::Clock, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Expire.Flow: hop Expire (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome BandMovedPast.
BOOST_AUTO_TEST_CASE(VerifyExpireExpireBandMovedPast) {
    bool taken = false;
    // In the state PriceBand.RestingBuyTheUpperBandMovesBelowIsCanceled sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: timestamp 1000000000, order_id 1, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 1000000000, order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 3, symbol 'ZVZZT', side 'B', price 11800, quantity 500, min_qty 500, display 'N'
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(11800));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(500));
                m.min_qty.set(static_cast<std::remove_cvref_t<decltype(m.min_qty.get().value())>>(500));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 4, symbol 'ZVZZT', side 'S', price 9000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 5, symbol 'ZVZZT', side 'B', price 9000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Clock Message on Ipc: timestamp 41000000000
            {
                sim::ipc_ns::clock_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(41000000000));
                send(sim::IpcType::Clock, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Expire.Flow: hop Expire (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Unexpired.
BOOST_AUTO_TEST_CASE(VerifyExpireExpireUnexpired) {
    bool taken = false;
    // In the state PriceBand.RestingBuyTheLowerBandMovesAboveStays sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'P'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'I'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'O'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send New Order Message on Ipc: timestamp 1000000000, order_id 1, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 1000000000, order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 3, symbol 'ZVZZT', side 'B', price 8200, quantity 100, display 'N'
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8200));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 4, symbol 'ZVZZT', side 'S', price 11000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(11000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            // Send New Order Message on Ipc: timestamp 10000000000, order_id 5, symbol 'ZVZZT', side 'B', price 11000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(11000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Clock Message on Ipc: timestamp 41000000000
            {
                sim::ipc_ns::clock_message m{};
                m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(41000000000));
                send(sim::IpcType::Clock, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // No Order Eliminated Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Expire.Flow: hop PassEliminated (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyExpirePassEliminatedPassed) {
    bool taken = false;
    if (!taken) {
        on_outbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
                m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
                m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
                m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
                m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
                m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
                m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
                m.market_maker.set(std::string_view{"SIMM"});
                m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
                m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
                m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
                m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
                m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
                m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
                send(sim::IpcType::Instrument, m);
            }
            marks.push_back(heard.ipc.size());
            // Send Order Eliminated Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_eliminated_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderEliminated, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to AnswerEliminatedOuch.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

