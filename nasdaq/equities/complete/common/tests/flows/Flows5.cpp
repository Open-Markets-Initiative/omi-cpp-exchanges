// The unit tests of FixReplace, PhaseChange, Uncross:
// each run on its hop's part alone, which the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop Sequence (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Sequenced.
BOOST_AUTO_TEST_CASE(VerifyFixReplaceSequenceSequenced) {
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
            // Send Replace Order Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::replace_order_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::ReplaceOrder, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReplaceOrder; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Replace Order Message, 1 or more, said after it: the outcome sends it on to Match.
            const auto said_replace_order_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReplaceOrder; });
            BOOST_REQUIRE_GE(said_replace_order_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop PassRefused (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyFixReplacePassRefusedPassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop PassReplaced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyFixReplacePassReplacedPassed) {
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
            // Send Order Replaced Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::order_replaced_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::OrderReplaced, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Replaced Message, 1 or more, said after it: the outcome sends it on to AnswerReplaced.
            const auto said_order_replaced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; });
            BOOST_REQUIRE_GE(said_order_replaced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop PassTrade (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyFixReplacePassTradePassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop PublishFill (Publishes, Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed), outcome ReplacedTraded.
// When Field:Replaced Order Id != 0.
BOOST_AUTO_TEST_CASE(VerifyFixReplacePublishFillReplacedTraded) {
    bool taken = false;
    if (!taken) {
        on_totalview([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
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
            marks.push_back(heard.totalview.size());
            // Send Trade Message on Ipc: symbol 'ZVZZT', replaced_order_id 1
            {
                sim::ipc_ns::trade_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                m.replaced_order_id.set(static_cast<std::remove_cvref_t<decltype(m.replaced_order_id.get().value())>>(1));
                send(sim::IpcType::Trade, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.totalview, from, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::order_delete_message); }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Order Delete Message, 1 or more, said after it: the outcome sends it.
            const auto said_order_delete_message = said(heard.totalview, before, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::order_delete_message); });
            BOOST_REQUIRE_GE(said_order_delete_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop SequenceLowered (Sequences, Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer), outcome Sequenced.
BOOST_AUTO_TEST_CASE(VerifyFixReplaceSequenceLoweredSequenced) {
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

            // Reduce Order Message, 1 or more, said after it: the outcome sends it on to MatchLowered.
            const auto said_reduce_order_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceOrder; });
            BOOST_REQUIRE_GE(said_reduce_order_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop MatchLowered (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Lowered.
// When Field:Order.Remaining > 0.
BOOST_AUTO_TEST_CASE(VerifyFixReplaceMatchLoweredLowered) {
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

            // Order Reduced Message, 1 or more, said after it: the outcome sends it on to PassLowered.
            const auto said_order_reduced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; });
            BOOST_REQUIRE_GE(said_order_reduced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop MatchLowered (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Canceled.
// When Field:Order.Remaining == 0.
BOOST_AUTO_TEST_CASE(VerifyFixReplaceMatchLoweredCanceled) {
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

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to PassLoweredCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop PassLowered (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyFixReplacePassLoweredPassed) {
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

            // Order Reduced Message, 1 or more, said after it: the outcome sends it on to AnswerLowered.
            const auto said_order_reduced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReduced; });
            BOOST_REQUIRE_GE(said_order_reduced_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop PassLoweredCanceled (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyFixReplacePassLoweredCanceledPassed) {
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

            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to AnswerLoweredCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.FixReplace.Flow: hop PassLoweredRefused (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyFixReplacePassLoweredRefusedPassed) {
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

            // Reduce Refused Message, 1 or more, said after it: the outcome sends it on to AnswerLoweredRefused.
            const auto said_reduce_refused_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::ReduceRefused; });
            BOOST_REQUIRE_GE(said_reduce_refused_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.PhaseChange.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Started.
// When State:Closed.
BOOST_AUTO_TEST_CASE(VerifyPhaseChangeChangeStarted) {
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 2u; };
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 2u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 2 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 2u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.PhaseChange.Flow: hop PassAnnounced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyPhaseChangePassAnnouncedPassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Crossed/LeftOver/CrossOnly.
BOOST_AUTO_TEST_CASE(VerifyUncrossChangeCrossedLeftOverCrossOnly) {
    bool taken = false;
    // In the state CrossOnly.OnOpenOrderLeftAfterTheCrossIsCanceled sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 200, cross_type 'O'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
            // Trade Message, 1 or more, said after it: the outcome sends it on to PassTrade.
            const auto said_trade_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
            BOOST_REQUIRE_GE(said_trade_message.size(), 1u);
            // Cross Completed Message, 1 or more, said after it: the outcome sends it on to PassCross.
            const auto said_cross_completed_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
            BOOST_REQUIRE_GE(said_cross_completed_message.size(), 1u);
            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Crossed/LeftOver/ImbalanceOnly.
BOOST_AUTO_TEST_CASE(VerifyUncrossChangeCrossedLeftOverImbalanceOnly) {
    bool taken = false;
    // In the state ImbalanceOnly.OpeningImbalanceOnlyBuyIsPricedDownToTheBid sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 9800, quantity 100, time_in_force '5'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9800));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 100, cross_type 'O', imbalance_only 'Y'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('O'));
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('Y'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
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
            // Send Cancel Order Message on Ipc: order_id 1, symbol 'ZVZZT'
            {
                sim::ipc_ns::cancel_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::CancelOrder, m);
            }
            // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 9900, quantity 100, cross_type 'O'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9900));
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
            // Send New Order Message on Ipc: order_id 4, symbol 'ZVZZT', side 'S', price 9900, quantity 200, cross_type 'O'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9900));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
            // Trade Message, 1 or more, said after it: the outcome sends it on to PassTrade.
            const auto said_trade_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
            BOOST_REQUIRE_GE(said_trade_message.size(), 1u);
            // Cross Completed Message, 1 or more, said after it: the outcome sends it on to PassCross.
            const auto said_cross_completed_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
            BOOST_REQUIRE_GE(said_cross_completed_message.size(), 1u);
            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Crossed/Offset.
BOOST_AUTO_TEST_CASE(VerifyUncrossChangeCrossedOffset) {
    bool taken = false;
    // In the state ImbalanceOnly.OpeningImbalanceOnlyOffsetsAnEarlyMarketHoursOrder sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 200, time_in_force '0'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));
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
            // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10000, quantity 100, cross_type 'O', imbalance_only 'Y'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('O'));
                m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('Y'));
                m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
                m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size() >= 2u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
            // Trade Message, 2 or more, said after it: the outcome sends it on to PassTrade.
            const auto said_trade_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
            BOOST_REQUIRE_GE(said_trade_message.size(), 2u);
            // Cross Completed Message, 1 or more, said after it: the outcome sends it on to PassCross.
            const auto said_cross_completed_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
            BOOST_REQUIRE_GE(said_cross_completed_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Empty/LeftOver.
BOOST_AUTO_TEST_CASE(VerifyUncrossChangeEmptyLeftOver) {
    bool taken = false;
    // In the state ShortSaleTest.OpeningShortSaleIsPricedAboveTheBidAsTheCrossCollects sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 9000, quantity 100, short_sale 'T', cross_type 'O'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9000));
                m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
                m.short_sale.set(static_cast<std::remove_cvref_t<decltype(m.short_sale.get().value())>>('T'));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
            // Cross Completed Message, 1 or more, said after it: the outcome sends it on to PassCross.
            const auto said_cross_completed_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
            BOOST_REQUIRE_GE(said_cross_completed_message.size(), 1u);
            // Order Eliminated Message, 1 or more, said after it: the outcome sends it on to PassEliminated.
            const auto said_order_eliminated_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
            BOOST_REQUIRE_GE(said_order_eliminated_message.size(), 1u);
            // No Trade Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop Change (Matches, Nasdaq.NsmEquities.Equities.Complete.Matching.Engine), outcome Protected.
BOOST_AUTO_TEST_CASE(VerifyUncrossChangeProtected) {
    bool taken = false;
    // In the state OpeningCrossPriceTests.OpeningCrossPassingNoTestIsCanceled sets, which witnesses it.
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
            // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10800, quantity 100, cross_type 'O'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10800));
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
            // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10700, quantity 100, cross_type 'O'
            {
                sim::ipc_ns::new_order_message m{};
                m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
                m.symbol.set(std::string_view{"ZVZZT"});
                m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
                m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10700));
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

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; }).size() >= 1u && said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).empty(); };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Phase Announced Message, 1 or more, said after it: the outcome sends it on to PassAnnounced.
            const auto said_phase_announced_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
            BOOST_REQUIRE_GE(said_phase_announced_message.size(), 1u);
            // Order Canceled Message, 1 or more, said after it: the outcome sends it on to PassCanceled.
            const auto said_order_canceled_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
            BOOST_REQUIRE_GE(said_order_canceled_message.size(), 1u);
            // Cross Completed Message, 1 or more, said after it: the outcome sends it on to PassCross.
            const auto said_cross_completed_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
            BOOST_REQUIRE_GE(said_cross_completed_message.size(), 1u);
            // No Trade Message said after it: the outcome never sends it.
            BOOST_CHECK_EQUAL(said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop PassAnnounced (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyUncrossPassAnnouncedPassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop PassTrade (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyUncrossPassTradePassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop PassCross (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyUncrossPassCrossPassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop PassEliminated (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyUncrossPassEliminatedPassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop PassCanceled (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyUncrossPassCanceledPassed) {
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

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop PassPriceTest (Sequences, Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer), outcome Passed.
BOOST_AUTO_TEST_CASE(VerifyUncrossPassPriceTestPassed) {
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
            // Send Price Test Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::price_test_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::PriceTest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.ipc, from, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PriceTest; }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Price Test Message, 1 or more, said after it: the outcome sends it on to PublishPriceTest.
            const auto said_price_test_message = said(heard.ipc, before, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PriceTest; });
            BOOST_REQUIRE_GE(said_price_test_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

// Nasdaq.NsmEquities.Equities.Complete.Uncross.Flow: hop PublishPriceTest (Publishes, Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed), outcome Restricted.
BOOST_AUTO_TEST_CASE(VerifyUncrossPublishPriceTestRestricted) {
    bool taken = false;
    if (!taken) {
        on_totalview([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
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
            marks.push_back(heard.totalview.size());
            // Send Price Test Message on Ipc: symbol 'ZVZZT'
            {
                sim::ipc_ns::price_test_message m{};
                m.symbol.set(std::string_view{"ZVZZT"});
                send(sim::IpcType::PriceTest, m);
            }

            auto holds = [&](std::size_t from) { return said(heard.totalview, from, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::reg_sho_short_sale_price_test_restricted_indicator_message); }).size() >= 1u; };
            for (auto at = marks.rbegin(); at != marks.rend() && !taken; ++at) { taken = holds(*at); }
            if (taken || marks.empty()) { return; }
            const std::size_t before = marks.back();

            // Reg SHO Short Sale Price Test Restricted Indicator Message, 1 or more, said after it: the outcome sends it.
            const auto said_reg_sho_short_sale_price_test_restricted_indicator_message = said(heard.totalview, before, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::reg_sho_short_sale_price_test_restricted_indicator_message); });
            BOOST_REQUIRE_GE(said_reg_sho_short_sale_price_test_restricted_indicator_message.size(), 1u);
        });
    }
    BOOST_CHECK_MESSAGE(taken, "the part, in the state each witness sets, does not take this outcome");
}

