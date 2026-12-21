// The unit tests of SupervisoryCancel, OperatorChange, AdjustSchedule, ListInstrument:
// each run on its hop's part alone, which the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// Nasdaq.NsmEquities.Equities.Complete.SupervisoryCancel.Flow: hop Forward (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Asked.
BOOST_AUTO_TEST_CASE(VerifySupervisoryCancelForwardAsked) {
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
            // Send Withdraw Orders Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::withdraw_orders_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::WithdrawOrders, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::WithdrawOrders; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Withdraw Orders Message, 1 or more, said after it: the outcome sends it on to Sequence.
            const auto said_withdraw_orders_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::WithdrawOrders; });
            BOOST_REQUIRE_GE(said_withdraw_orders_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.SupervisoryCancel.Flow: hop Sequence (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Sequenced.
BOOST_AUTO_TEST_CASE(VerifySupervisoryCancelSequenceSequenced) {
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
            // Send Withdraw Orders Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::withdraw_orders_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::WithdrawOrders, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::WithdrawOrders; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Withdraw Orders Message, 1 or more, said after it: the outcome sends it on to Withdraw.
            const auto said_withdraw_orders_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::WithdrawOrders; });
            BOOST_REQUIRE_GE(said_withdraw_orders_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.SupervisoryCancel.Flow: hop PassCanceled (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifySupervisoryCancelPassCanceledPassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.OperatorChange.Flow: hop Forward (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Asked.
BOOST_AUTO_TEST_CASE(VerifyOperatorChangeForwardAsked) {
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
            // Send Make Change Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::make_change_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::MakeChange, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::MakeChange; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Make Change Message, 1 or more, said after it: the outcome sends it on to Sequence.
            const auto said_make_change_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::MakeChange; });
            BOOST_REQUIRE_GE(said_make_change_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.AdjustSchedule.Flow: hop Forward (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Asked.
BOOST_AUTO_TEST_CASE(VerifyAdjustScheduleForwardAsked) {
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
            // Send Adjust Schedule Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::adjust_schedule_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::AdjustSchedule, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::AdjustSchedule; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Adjust Schedule Message, 1 or more, said after it: the outcome sends it on to Sequence.
            const auto said_adjust_schedule_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::AdjustSchedule; });
            BOOST_REQUIRE_GE(said_adjust_schedule_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.AdjustSchedule.Flow: hop Sequence (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Moved.
// When Field:Due != Suspended.
BOOST_AUTO_TEST_CASE(VerifyAdjustScheduleSequenceMoved) {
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
            // Send Adjust Schedule Message on Ipc: symbol 'ZVZZT', due '4294967295'
            {
                sim::ipc_ns::adjust_schedule_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.due.set(static_cast<std::remove_cvref_t<decltype(m.due.get().value())>>(4294967295));
                send(sim::IpcType::AdjustSchedule, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::AdjustSchedule; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Adjust Schedule Message, 1 or more, said after it: the outcome sends it on to Take.
            const auto said_adjust_schedule_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::AdjustSchedule; });
            BOOST_REQUIRE_GE(said_adjust_schedule_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.AdjustSchedule.Flow: hop Sequence (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Held.
// When Field:Due == Suspended.
BOOST_AUTO_TEST_CASE(VerifyAdjustScheduleSequenceHeld) {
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
            // Send Adjust Schedule Message on Ipc: symbol 'ZVZZT', due '4294967295'
            {
                sim::ipc_ns::adjust_schedule_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.due.set(static_cast<std::remove_cvref_t<decltype(m.due.get().value())>>(4294967295));
                send(sim::IpcType::AdjustSchedule, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::AdjustSchedule; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Adjust Schedule Message, 1 or more, said after it: the outcome sends it on to Take.
            const auto said_adjust_schedule_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::AdjustSchedule; });
            BOOST_REQUIRE_GE(said_adjust_schedule_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.ListInstrument.Flow: hop Sequence (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Sequenced.
BOOST_AUTO_TEST_CASE(VerifyListInstrumentSequenceSequenced) {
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
            // Send Instrument Message on Ipc: symbol 'ZVZZT', issue_sub_type 'Z', market_maker 'SIMM'
            {
                sim::ipc_ns::instrument_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
                m.market_maker.set(std::string_view{"SIMM"});
                m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(2));   // unstated: every instrument the test lists
                send(sim::IpcType::Instrument, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Instrument; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Instrument Message, 1 or more, said after it: the outcome sends it on to Take.
            const auto said_instrument_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Instrument; });
            BOOST_REQUIRE_GE(said_instrument_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

