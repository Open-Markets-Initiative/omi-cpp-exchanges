// The unit tests of OuchCancelOrder, OuchModifyOrder:
// each run on its hop's part alone, which the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop Sequence (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Sequenced.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderSequenceSequenced) {
    bool taken = false;
    if (!taken) {
        on_inbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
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
            // Send Cancel Order Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::cancel_order_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::CancelOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CancelOrder; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Cancel Order Message, 1 or more, said after it: the outcome sends it on to Match.
            const auto said_cancel_order_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CancelOrder; });
            BOOST_REQUIRE_GE(said_cancel_order_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop SequenceReduce (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Sequenced.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderSequenceReduceSequenced) {
    bool taken = false;
    if (!taken) {
        on_inbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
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
            // Send Reduce Order Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::reduce_order_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::ReduceOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceOrder; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Reduce Order Message, 1 or more, said after it: the outcome sends it on to MatchReduce.
            const auto said_reduce_order_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceOrder; });
            BOOST_REQUIRE_GE(said_reduce_order_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Canceled.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderMatchCanceled) {
    bool taken = false;
    // In the state Pegged.MidpointPegThatLosesItsMidpointWaitsForTheNext sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 9800, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9800));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10200, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10200));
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
            // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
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
            // Send Cancel Order Message on Ipc: order_id 2, symbol 'ZVZZT'
            {
                sim::ipc_ns::cancel_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::CancelOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to PassCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop MatchReduce (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Reduced.
// When Field:Order.Remaining > 0.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderMatchReduceReduced) {
    bool taken = false;
    // In the state ShortSaleTest.RemarkedShortSaleAtThePermittedPriceRests sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10100, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10100));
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
            // Send Reduce Order Message on Ipc: order_id 2, symbol 'ZVZZT', quantity 50, short_sale 'T'
            {
                sim::ipc_ns::reduce_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
                m.short_sale.set(static_cast<std::remove_cvref_t<decltype(m.short_sale.get().value())>>('T'));
                send(sim::IpcType::ReduceOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Reduced Message, 1 or more, said after it: the outcome sends it on to PassReduced.
            const auto said_order_reduced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; });
            BOOST_REQUIRE_GE(said_order_reduced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop MatchReduce (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Canceled.
// When Field:Order.Remaining == 0.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderMatchReduceCanceled) {
    bool taken = false;
    // In the state ShortSaleTest.RemarkedShortSaleBelowThePermittedPriceIsCanceled sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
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
            marks.push_back(heard.ipc.size());
            // Send Reduce Order Message on Ipc: order_id 2, symbol 'ZVZZT', quantity 100, short_sale 'T'
            {
                sim::ipc_ns::reduce_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.short_sale.set(static_cast<std::remove_cvref_t<decltype(m.short_sale.get().value())>>('T'));
                send(sim::IpcType::ReduceOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to PassCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop PassCanceled (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderPassCanceledPassed) {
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

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to AnswerCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop PassCancelPending (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderPassCancelPendingPassed) {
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
            // Send Cancel Pending Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::cancel_pending_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::CancelPending, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CancelPending; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Cancel Pending Message, 1 or more, said after it: the outcome sends it on to AnswerCancelPending.
            const auto said_cancel_pending_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CancelPending; });
            BOOST_REQUIRE_GE(said_cancel_pending_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop PassReduced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderPassReducedPassed) {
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
            // Send Order Reduced Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_reduced_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderReduced, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Reduced Message, 1 or more, said after it: the outcome sends it on to AnswerReduced.
            const auto said_order_reduced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; });
            BOOST_REQUIRE_GE(said_order_reduced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchCancelOrder.Flow: hop PassReduceRefused (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderPassReduceRefusedPassed) {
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
            // Send Reduce Refused Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::reduce_refused_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::ReduceRefused, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceRefused; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Reduce Refused Message, 1 or more, said after it: the outcome sends it on to AnswerReduceRefused.
            const auto said_reduce_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceRefused; });
            BOOST_REQUIRE_GE(said_reduce_refused_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchModifyOrder.Flow: hop Sequence (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Sequenced.
BOOST_AUTO_TEST_CASE(VerifyOuchModifyOrderSequenceSequenced) {
    bool taken = false;
    if (!taken) {
        on_inbound([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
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
            // Send Reduce Order Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::reduce_order_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::ReduceOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceOrder; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Reduce Order Message, 1 or more, said after it: the outcome sends it on to Match.
            const auto said_reduce_order_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceOrder; });
            BOOST_REQUIRE_GE(said_reduce_order_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchModifyOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Reduced.
// When Field:Order.Remaining > 0.
BOOST_AUTO_TEST_CASE(VerifyOuchModifyOrderMatchReduced) {
    bool taken = false;
    // In the state ShortSaleTest.RemarkedShortSaleAtThePermittedPriceRests sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10100, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10100));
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
            // Send Reduce Order Message on Ipc: order_id 2, symbol 'ZVZZT', quantity 50, short_sale 'T'
            {
                sim::ipc_ns::reduce_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
                m.short_sale.set(static_cast<std::remove_cvref_t<decltype(m.short_sale.get().value())>>('T'));
                send(sim::IpcType::ReduceOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Reduced Message, 1 or more, said after it: the outcome sends it on to PassReduced.
            const auto said_order_reduced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; });
            BOOST_REQUIRE_GE(said_order_reduced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchModifyOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Canceled.
// When Field:Order.Remaining == 0.
BOOST_AUTO_TEST_CASE(VerifyOuchModifyOrderMatchCanceled) {
    bool taken = false;
    // In the state ShortSaleTest.RemarkedShortSaleBelowThePermittedPriceIsCanceled sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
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
            marks.push_back(heard.ipc.size());
            // Send Reduce Order Message on Ipc: order_id 2, symbol 'ZVZZT', quantity 100, short_sale 'T'
            {
                sim::ipc_ns::reduce_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.short_sale.set(static_cast<std::remove_cvref_t<decltype(m.short_sale.get().value())>>('T'));
                send(sim::IpcType::ReduceOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to PassCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchModifyOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Restricted.
BOOST_AUTO_TEST_CASE(VerifyOuchModifyOrderMatchRestricted) {
    bool taken = false;
    // In the state ShortSaleTest.RemarkedShortSaleBelowThePermittedPriceIsCanceled sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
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
            marks.push_back(heard.ipc.size());
            // Send Reduce Order Message on Ipc: order_id 2, symbol 'ZVZZT', quantity 100, short_sale 'T'
            {
                sim::ipc_ns::reduce_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.short_sale.set(static_cast<std::remove_cvref_t<decltype(m.short_sale.get().value())>>('T'));
                send(sim::IpcType::ReduceOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to PassCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchModifyOrder.Flow: hop PassCanceled (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchModifyOrderPassCanceledPassed) {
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

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to AnswerCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchModifyOrder.Flow: hop PassReduced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchModifyOrderPassReducedPassed) {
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
            // Send Order Reduced Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_reduced_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderReduced, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Reduced Message, 1 or more, said after it: the outcome sends it on to PublishReduced.
            const auto said_order_reduced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; });
            BOOST_REQUIRE_GE(said_order_reduced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchModifyOrder.Flow: hop PassReduceRefused (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchModifyOrderPassReduceRefusedPassed) {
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
            // Send Reduce Refused Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::reduce_refused_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::ReduceRefused, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceRefused; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Reduce Refused Message, 1 or more, said after it: the outcome sends it on to AnswerReduceRefused.
            const auto said_reduce_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceRefused; });
            BOOST_REQUIRE_GE(said_reduce_refused_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

