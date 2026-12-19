// The unit tests of OuchEnterOrder:
// each run on its hop's part alone, which the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Sequence (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Sequenced.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderSequenceSequenced) {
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
            // Send New Order Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::new_order_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::NewOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::NewOrder; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // New Order Message, 1 or more, said after it: the outcome sends it on to Match.
            const auto said_new_order_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::NewOrder; });
            BOOST_REQUIRE_GE(said_new_order_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Refused/Pegging.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchRefusedPegging) {
    bool taken = false;
    // In the state Pegged.PegEnteredPostMarketIsRefusedPeggingNotAllowed sets, which witnesses it.
    if (!taken) {
        on_engine([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
            // Where what was said stood before each message the hop receives was handed to the part.
            std::vector<std::size_t> marks;
            // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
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
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
                send(sim::IpcType::Instrument, m);
            }
            // Send Instrument Message on Ipc: symbol 'ZWZZT', locate 13169, reference 10000, round_lot 100, round_lots_only 'N', market_category 'S', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 0, luld_tier ' ', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZWZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13169));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('S'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
                m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(' '));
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
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
                send(sim::IpcType::Instrument, m);
            }
            // Send Instrument Message on Ipc: symbol 'ZXZZT', locate 13172, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 10000, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 0, listed 3
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZXZZT"});
                m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13172));
                m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
                m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
                m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
                m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
                m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
                m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
                m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
                m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
                m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
                m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
                m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(10000));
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
                m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(0));
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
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
            // Send Phase Request Message on Ipc: phase_change 'L'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'X'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'F'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('F'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'C'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'W'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
        });
    }
    // In the state MidpointPegPostOnly.MidpointPegPostOnlyEnteredBeforeTheOpenIsRefused sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 111000, quantity 100, peg 'M', post_only 'P'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'W'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to PassRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
            // The last carries the reason: Field:Refusal Reason == W.
            {
                const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(said_order_refused_message.back().data())) + 3);
                BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'W');
            }
            // No Order Accepted Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Refused/Cross.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchRefusedCross) {
    bool taken = false;
    // In the state ImbalanceOnly.ImbalanceOnlyForNoCrossIsRefused sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100, imbalance_only 'Y'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('Y'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'C'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to PassRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
            // The last carries the reason: Field:Refusal Reason == C.
            {
                const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(said_order_refused_message.back().data())) + 3);
                BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'C');
            }
            // No Order Accepted Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Refused/Unreferenced.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchRefusedUnreferenced) {
    bool taken = false;
    // In the state LateLimitOrders.LateLimitOnCloseWithNoReferencePriceIsRefused sets, which witnesses it.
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
            // Send Phase Request Message on Ipc: phase_change 'L'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
                send(sim::IpcType::PhaseRequest, m);
            }
            // Send Phase Request Message on Ipc: phase_change 'X'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100, cross_type 'C'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('C'));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'N'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to PassRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
            // The last carries the reason: Field:Refusal Reason == N.
            {
                const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(said_order_refused_message.back().data())) + 3);
                BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'N');
            }
            // No Order Accepted Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Refused/FatFinger.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchRefusedFatFinger) {
    bool taken = false;
    // In the state FatFingerProtection.BuyTooFarThroughTheOfferIsRefused sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 12000, quantity 100, protection_percent 1000
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(12000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.protection_percent.set(static_cast<std::remove_cvref_t<decltype(m.protection_percent.get().value())>>(1000));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'F'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to PassRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
            // The last carries the reason: Field:Refusal Reason == F.
            {
                const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(said_order_refused_message.back().data())) + 3);
                BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'F');
            }
            // No Order Accepted Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Refused/LimitProtection.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchRefusedLimitProtection) {
    bool taken = false;
    // In the state LimitOrderProtection.BuyAboveTheThresholdIsRefused sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 100000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 110100, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110100));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'L'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
        });
    }
    // In the state LimitOrderProtection.BuyAboveTheDollarFloorIsRefused sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 20000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(20000));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 25100, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(25100));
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
            // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 25000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(25000));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'L'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
        });
    }
    // In the state LimitOrderProtection.SellBelowTheThresholdIsRefused sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 100000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 89900, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(89900));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'L'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to PassRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
            // The last carries the reason: Field:Refusal Reason == L.
            {
                const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(said_order_refused_message.back().data())) + 3);
                BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
            }
            // No Order Accepted Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Refused/Midpoint.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchRefusedMidpoint) {
    bool taken = false;
    // In the state Pegged.MidpointPegWithNoMidpointIsRejected sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'Q'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to PassRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
            // The last carries the reason: Field:Refusal Reason == Q.
            {
                const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(said_order_refused_message.back().data())) + 3);
                BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'Q');
            }
            // No Order Accepted Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Refused/Halt.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchRefusedHalt) {
    bool taken = false;
    // In the state MidpointPegPostOnly.MidpointPegPostOnlyEnteredInAHaltIsRefusedHalted sets, which witnesses it.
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
            // Send Phase Request Message on Ipc: phase_change 'H'
            {
                sim::ipc_ns::phase_request_message m{};
                m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
                send(sim::IpcType::PhaseRequest, m);
            }
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 111000, quantity 100, peg 'M', post_only 'P'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'H'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to PassRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
            // The last carries the reason: Field:Refusal Reason == H.
            {
                const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(said_order_refused_message.back().data())) + 3);
                BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'H');
            }
            // No Order Accepted Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Refused/Floor.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchRefusedFloor) {
    bool taken = false;
    // In the state MidpointPegPostOnly.MidpointPegPostOnlyAtOneDollarOrLessIsRefused sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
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
            marks.push_back(heard.ipc.size());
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M', post_only 'P'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u && [&] { const auto s = said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }); return !s.empty() && static_cast<char>(sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(s.back().data())) + 3)->refusal_reason.get().value()) == 'M'; }() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).empty() && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to PassRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
            // The last carries the reason: Field:Refusal Reason == M.
            {
                const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(const_cast<char*>(said_order_refused_message.back().data())) + 3);
                BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'M');
            }
            // No Order Accepted Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Accepted/Queued.
// When Field:Order.Cross != Continuous.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchAcceptedQueued) {
    bool taken = false;
    // In the state Discretion.DiscretionaryIocTradesInItsRangeAndIsNotPosted sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10200, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 400, discretion_price 10500, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(400));
                m.discretion_price.set(static_cast<std::remove_cvref_t<decltype(m.discretion_price.get().value())>>(10500));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Accepted Message, 1 or more, said after it: the outcome sends it on to PassAccepted.
            const auto said_order_accepted_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
            BOOST_REQUIRE_GE(said_order_accepted_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Accepted/Traded/Filled.
// When State:Crosses == true and Field:Order.Remaining == 0.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchAcceptedTradedFilled) {
    bool taken = false;
    // In the state Discretion.DiscretionaryIocTradesInItsRangeAndIsNotPosted sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10200, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 400, discretion_price 10500, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(400));
                m.discretion_price.set(static_cast<std::remove_cvref_t<decltype(m.discretion_price.get().value())>>(10500));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Accepted Message, 1 or more, said after it: the outcome sends it on to PassAccepted.
            const auto said_order_accepted_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
            BOOST_REQUIRE_GE(said_order_accepted_message.size(), 1u);
            // Trade Message, 1 or more, said after it: the outcome sends it on to PassTrade.
            const auto said_trade_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
            BOOST_REQUIRE_GE(said_trade_message.size(), 1u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Accepted/Traded/Eliminated.
// When State:Crosses == true and Field:Order.TimeInForce == Immediate.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchAcceptedTradedEliminated) {
    bool taken = false;
    // In the state Discretion.DiscretionaryIocTradesInItsRangeAndIsNotPosted sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10200, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 400, discretion_price 10500, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(400));
                m.discretion_price.set(static_cast<std::remove_cvref_t<decltype(m.discretion_price.get().value())>>(10500));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Accepted Message, 1 or more, said after it: the outcome sends it on to PassAccepted.
            const auto said_order_accepted_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
            BOOST_REQUIRE_GE(said_order_accepted_message.size(), 1u);
            // Trade Message, 1 or more, said after it: the outcome sends it on to PassTrade.
            const auto said_trade_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
            BOOST_REQUIRE_GE(said_trade_message.size(), 1u);
            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Accepted/SweptShortSale.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchAcceptedSweptShortSale) {
    bool taken = false;
    // In the state ShortSaleTest.SweepShortSaleUnderTheTestIsCanceledRatherThanRepriced sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100, short_sale 'T', instruction 'Y'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.short_sale.set(static_cast<std::remove_cvref_t<decltype(m.short_sale.get().value())>>('T'));
                m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('Y'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
                m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
                m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
                send(sim::IpcType::NewOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
        });
    }
    // In the state Discretion.DiscretionaryIocTradesInItsRangeAndIsNotPosted sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10200, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 400, discretion_price 10500, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(400));
                m.discretion_price.set(static_cast<std::remove_cvref_t<decltype(m.discretion_price.get().value())>>(10500));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Accepted Message, 1 or more, said after it: the outcome sends it on to PassAccepted.
            const auto said_order_accepted_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
            BOOST_REQUIRE_GE(said_order_accepted_message.size(), 1u);
            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Accepted/RepricedToBand.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchAcceptedRepricedToBand) {
    bool taken = false;
    // In the state PriceBand.ShownBuyAboveTheUpperBandIsPostedAtTheBand sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 15000, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(15000));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Accepted Message, 1 or more, said after it: the outcome sends it on to PassAccepted.
            const auto said_order_accepted_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
            BOOST_REQUIRE_GE(said_order_accepted_message.size(), 1u);
            // Order Rested Message, 1 or more, said after it: the outcome sends it on to PassRested.
            const auto said_order_rested_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
            BOOST_REQUIRE_GE(said_order_rested_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Accepted/PeggedBeyondBand.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchAcceptedPeggedBeyondBand) {
    bool taken = false;
    // In the state Discretion.DiscretionaryIocTradesInItsRangeAndIsNotPosted sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10200, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 400, discretion_price 10500, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(400));
                m.discretion_price.set(static_cast<std::remove_cvref_t<decltype(m.discretion_price.get().value())>>(10500));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Accepted Message, 1 or more, said after it: the outcome sends it on to PassAccepted.
            const auto said_order_accepted_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
            BOOST_REQUIRE_GE(said_order_accepted_message.size(), 1u);
            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop Match (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Accepted/Unfilled.
// When Field:Order.TimeInForce == Immediate and State:Crosses == false.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderMatchAcceptedUnfilled) {
    bool taken = false;
    // In the state Discretion.DiscretionaryIocTradesInItsRangeAndIsNotPosted sets, which witnesses it.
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10200, quantity 100
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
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
            marks.push_back(heard.ipc.size());
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 400, discretion_price 10500, time_in_force '3'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(400));
                m.discretion_price.set(static_cast<std::remove_cvref_t<decltype(m.discretion_price.get().value())>>(10500));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Accepted Message, 1 or more, said after it: the outcome sends it on to PassAccepted.
            const auto said_order_accepted_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
            BOOST_REQUIRE_GE(said_order_accepted_message.size(), 1u);
            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
            // No Order Rested Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop PassRefused (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPassRefusedPassed) {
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
            // Send Order Refused Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_refused_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderRefused, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Refused Message, 1 or more, said after it: the outcome sends it on to AnswerRefused.
            const auto said_order_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
            BOOST_REQUIRE_GE(said_order_refused_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop PassAccepted (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPassAcceptedPassed) {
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
            // Send Order Accepted Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_accepted_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderAccepted, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Accepted Message, 1 or more, said after it: the outcome sends it on to AnswerAccepted.
            const auto said_order_accepted_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
            BOOST_REQUIRE_GE(said_order_accepted_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop PassRested (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPassRestedPassed) {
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
            // Send Order Rested Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_rested_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderRested, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Rested Message, 1 or more, said after it: the outcome sends it on to PublishRested.
            const auto said_order_rested_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
            BOOST_REQUIRE_GE(said_order_rested_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop PassTrade (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPassTradePassed) {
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

            // Trade Message, 1 or more, said after it: the outcome sends it on to AnswerFill.
            const auto said_trade_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
            BOOST_REQUIRE_GE(said_trade_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop PassEliminated (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPassEliminatedPassed) {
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

            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to AnswerEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop PassCanceled (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPassCanceledPassed) {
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

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to AnswerPrevented.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop PassReduced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPassReducedPassed) {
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

            // Order Reduced Message, 1 or more, said after it: the outcome sends it on to AnswerPreventedReduced.
            const auto said_order_reduced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; });
            BOOST_REQUIRE_GE(said_order_reduced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: hop PassRestedAgain (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPassRestedAgainPassed) {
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
            // Send Order Rested Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_rested_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderRested, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Rested Message, 1 or more, said after it: the outcome sends it on to AnswerRested.
            const auto said_order_rested_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
            BOOST_REQUIRE_GE(said_order_rested_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

