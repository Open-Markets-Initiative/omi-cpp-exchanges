// The exchange tests of fix_restated, fix_rejected_aiq, fix_rejected_quantity, fix_eliminated, fix_duplicate_ignored, fix_replace_unmatched, fix_replace_lowered, fix_replace_lowered_refused, fix_rejected_price, fix_purge_orders, fix_rejected_disabled, as Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform fix_restated: DecrementOfOneOwnerOverFixIsARestatementOfNoFill
// Says (transform fix_restated): its LastShares (32) "will always be "0""
BOOST_AUTO_TEST_CASE(VerifyFixRestatedDecrementOfOneOwnerOverFixIsARestatementOfNoFill) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'A1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '300', OrdType '2', Price '1.00', TimeInForce '0', AIQStrategy 'D'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"A1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"D"});   // AIQStrategy
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'A2', HandlInst '1', Symbol 'ZVZZT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AIQStrategy 'D'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"A2"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"D"});   // AIQStrategy
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 4u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "A1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'A1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "A2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'A2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "A1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'A1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "D"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not 'D'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 38), "200"), "OrderQty (38) is '" << fix_wire::field(m, 38) << "', not '200'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "200"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '200'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 14), "0"), "CumQty (14) is '" << fix_wire::field(m, 14) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "0"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "0"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 378), "5"), "ExecRestatementReason (378) is '" << fix_wire::field(m, 378) << "', not '5'");
        }
        {
            const std::string& m = asker1_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "A2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'A2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Q"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Q'");
        }
    });
}

// transform fix_rejected_aiq: AiqStrategyOutsideItsValuesOverFixIsRejected
// Judgement (transform fix_rejected_aiq): INET FIX states no reason for it
BOOST_AUTO_TEST_CASE(VerifyFixRejectedAiqAiqStrategyOutsideItsValuesOverFixIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'B1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AIQStrategy 'Q'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"Q"});   // AIQStrategy
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 1u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 22204), "0x0040"), "ExtendedReasonCode (22204) is '" << fix_wire::field(m, 22204) << "', not '0x0040'");
        }
    });
}

// transform fix_rejected_quantity: OrderOfNoSharesOverFixIsRejectedInvalidOrderQty
// Says (transform fix_rejected_quantity): its Text Q "Invalid order qty"
BOOST_AUTO_TEST_CASE(VerifyFixRejectedQuantityOrderOfNoSharesOverFixIsRejectedInvalidOrderQty) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'C1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '0', OrdType '2', Price '1.00', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"C1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"0"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 1u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "C1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'C1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Q"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Q'");
        }
    });
}

// transform fix_eliminated: IocRemainderOverFixIsCanceledImmediateOrCancel
// Says (transform fix_eliminated): I "Immediate or Cancel Order" for an IOC's remainder
BOOST_AUTO_TEST_CASE(VerifyFixEliminatedIocRemainderOverFixIsCanceledImmediateOrCancel) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'D1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '3'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"D1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"3"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "D1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'D1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "D1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'D1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "I"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'I'");
        }
    });
}

// transform fix_duplicate_ignored: NewOrderNamingAClOrdIdAlreadyUsedOverFixIsIgnored
// Says (transform fix_duplicate_ignored): "New Order messages received with a duplicate ClOrdID will be ignored, regardless if the PossResend flag is set"
BOOST_AUTO_TEST_CASE(VerifyFixDuplicateIgnoredNewOrderNamingAClOrdIdAlreadyUsedOverFixIsIgnored) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'E1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"E1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'E1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '0.99', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"E1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.99"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'E2', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '0.98', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"E2"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.98"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "E1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'E1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 44), "1.00"), "Price (44) is '" << fix_wire::field(m, 44) << "', not '1.00'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "E2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'E2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 44), "0.98"), "Price (44) is '" << fix_wire::field(m, 44) << "', not '0.98'");
        }
    });
}

// transform fix_replace_unmatched: ReplaceNamingAnotherSideOverFixIsRefused
// Says (transform fix_replace_unmatched): "Must match original side" (Order Cancel/Replace Request, p. 9)
BOOST_AUTO_TEST_CASE(VerifyFixReplaceUnmatchedReplaceNamingAnotherSideOverFixIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as ASKER1 on Fix: OrigClOrdID 'F1', ClOrdID 'F2', HandlInst '1', Symbol 'ZVZZT', Side '2', OrderQty '100', OrdType '2', Price '1.01'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"F2"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.01"});   // Price
            asker1_fix_session.message("G", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 1u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        // Every OrderCancelReject ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_ordercancelreject = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = asker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "I"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'I'");
        }
    });
}

// transform fix_replace_lowered: ReplaceLoweringOnlyOrderQtyOverFixKeepsItsPlace
// Says (transform fix_replace_lowered): "Any change will result in your order losing time priority with the exception of a reduction in OrdQty only" (2. Cancel and Replace - Order Modification, p. 1)
BOOST_AUTO_TEST_CASE(VerifyFixReplaceLoweredReplaceLoweringOnlyOrderQtyOverFixKeepsItsPlace) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // TAKER1 logs on over Fix.
        std::vector<std::string> taker1_fix_told;
        std::string taker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold taker1_fix_handler{ taker1_fix_told };
        std::size_t taker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> taker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(taker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> taker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "TAKER1", "INET" }, taker1_fix_to, taker1_fix_handler);
        taker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { taker1_fix_pending.append(b, n); });
        auto taker1_fix_read = [&] { while (!taker1_fix_pending.empty()) { std::string got; got.swap(taker1_fix_pending); taker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        taker1_fix_session.login(30, sim::clock::now_nanos());
        taker1_fix_read();
        BOOST_REQUIRE(taker1_fix_session.in_logged_on());
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'G1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"G1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as ASKER1 on Fix: OrigClOrdID 'F1', ClOrdID 'F2', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '60', OrdType '2', Price '1.00'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"F2"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"60"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            asker1_fix_session.message("G", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'G2', HandlInst '1', Symbol 'ZVZZT', Side '2', OrderQty '60', OrdType '2', Price '1.00', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"G2"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"60"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 3u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "5"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '5'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 38), "60"), "OrderQty (38) is '" << fix_wire::field(m, 38) << "', not '60'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "60"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '60'");
        }
        {
            const std::string& m = asker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "2"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "2"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "60"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '60'");
        }
        // Every ExecutionReport TAKER1 was told on Fix, in the order said.
        taker1_fix_read();
        auto taker1_fix_executionreport = said(taker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(taker1_fix_executionreport.size(), 3u);
        {
            const std::string& m = taker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "G1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'G1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "G2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'G2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "G2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'G2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "2"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "60"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '60'");
        }
    });
}

// transform fix_replace_lowered: ClOrdIdALoweringReplacedNamesNoOrder
// Says (transform fix_replace_lowered): The order stands under the number it has, and is known from here on by the replace's ClOrdID
BOOST_AUTO_TEST_CASE(VerifyFixReplaceLoweredClOrdIdALoweringReplacedNamesNoOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as ASKER1 on Fix: ClOrdID 'F2', OrigClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '60', OrdType '2', Price '1.00', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F2"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"60"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("G", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'F3', OrigClOrdID 'F1', Symbol 'ZVZZT', Side '1', OrderQty '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F3"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // TAKER1 logs on over Fix.
        std::vector<std::string> taker1_fix_told;
        std::string taker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold taker1_fix_handler{ taker1_fix_told };
        std::size_t taker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> taker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(taker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> taker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "TAKER1", "INET" }, taker1_fix_to, taker1_fix_handler);
        taker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { taker1_fix_pending.append(b, n); });
        auto taker1_fix_read = [&] { while (!taker1_fix_pending.empty()) { std::string got; got.swap(taker1_fix_pending); taker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        taker1_fix_session.login(30, sim::clock::now_nanos());
        taker1_fix_read();
        BOOST_REQUIRE(taker1_fix_session.in_logged_on());
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'T1', HandlInst '1', Symbol 'ZVZZT', Side '2', OrderQty '60', OrdType '2', Price '1.00', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"T1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"60"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'F4', OrigClOrdID 'F1', Symbol 'ZVZZT', Side '1', OrderQty '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F4"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'F5', OrigClOrdID 'F2', Symbol 'ZVZZT', Side '1', OrderQty '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F5"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F2"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 3u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "5"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '5'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "60"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '60'");
        }
        {
            const std::string& m = asker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "2"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "60"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '60'");
        }
        // Every OrderCancelReject ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_ordercancelreject = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_ordercancelreject.size(), 3u);
        {
            const std::string& m = asker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F3"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 37), "Unknown"), "OrderID (37) is '" << fix_wire::field(m, 37) << "', not 'Unknown'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "1"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "1"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '1'");
        }
        {
            const std::string& m = asker1_fix_ordercancelreject[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F4"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 37), "Unknown"), "OrderID (37) is '" << fix_wire::field(m, 37) << "', not 'Unknown'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "1"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "1"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '1'");
        }
        {
            const std::string& m = asker1_fix_ordercancelreject[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F5"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F5'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F2"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "0"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '0'");
        }
    });
}

// transform fix_replace_lowered: LoweringUnderTheClOrdIdItHasLeavesItsOrderNamedByIt
// Says (transform fix_replace_lowered): The order stands under the number it has, and is known from here on by the replace's ClOrdID
BOOST_AUTO_TEST_CASE(VerifyFixReplaceLoweredLoweringUnderTheClOrdIdItHasLeavesItsOrderNamedByIt) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as ASKER1 on Fix: ClOrdID 'F1', OrigClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '60', OrdType '2', Price '1.00', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F1"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"60"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("G", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'F2', OrigClOrdID 'F1', Symbol 'ZVZZT', Side '1', OrderQty '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F2"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 3u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "5"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '5'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "60"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '60'");
        }
        {
            const std::string& m = asker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
    });
}

// transform fix_replace_lowered: LoweredReserveShownAgainIsNamedByItsLatestClOrdIdAlone
// Says (transform fix_replace_lowered): The order stands under the number it has, and is known from here on by the replace's ClOrdID
BOOST_AUTO_TEST_CASE(VerifyFixReplaceLoweredLoweredReserveShownAgainIsNamedByItsLatestClOrdIdAlone) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '300', OrdType '2', Price '1.00', TimeInForce '0', MaxFloor '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 111, std::string_view{"100"});   // MaxFloor
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as ASKER1 on Fix: ClOrdID 'F2', OrigClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0', MaxFloor '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F2"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 111, std::string_view{"100"});   // MaxFloor
            asker1_fix_session.message("G", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // TAKER1 logs on over Fix.
        std::vector<std::string> taker1_fix_told;
        std::string taker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold taker1_fix_handler{ taker1_fix_told };
        std::size_t taker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> taker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(taker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> taker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "TAKER1", "INET" }, taker1_fix_to, taker1_fix_handler);
        taker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { taker1_fix_pending.append(b, n); });
        auto taker1_fix_read = [&] { while (!taker1_fix_pending.empty()) { std::string got; got.swap(taker1_fix_pending); taker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        taker1_fix_session.login(30, sim::clock::now_nanos());
        taker1_fix_read();
        BOOST_REQUIRE(taker1_fix_session.in_logged_on());
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'T1', HandlInst '1', Symbol 'ZVZZT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"T1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'F3', OrigClOrdID 'F1', Symbol 'ZVZZT', Side '1', OrderQty '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F3"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'F4', OrigClOrdID 'F2', Symbol 'ZVZZT', Side '1', OrderQty '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F4"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F2"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 4u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "5"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '5'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "200"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '200'");
        }
        {
            const std::string& m = asker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "1"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
        }
        {
            const std::string& m = asker1_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F4"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        // Every OrderCancelReject ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_ordercancelreject = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = asker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F3"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 37), "Unknown"), "OrderID (37) is '" << fix_wire::field(m, 37) << "', not 'Unknown'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "1"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "1"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '1'");
        }
    });
}

// transform fix_replace_lowered_refused: ClOrdIdOfALoweringRefusedNamesNoOrder
// Says (transform fix_replace_lowered_refused): The gateway then knows the order by the ClOrdID it had again
BOOST_AUTO_TEST_CASE(VerifyFixReplaceLoweredRefusedClOrdIdOfALoweringRefusedNamesNoOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '2'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"2"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send Phase Request Message on Ipc: phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send OrderCancelReplaceRequest as ASKER1 on Fix: ClOrdID 'F2', OrigClOrdID 'F1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '60', OrdType '2', Price '1.00', TimeInForce '2'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F2"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"60"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"2"});   // TimeInForce
            asker1_fix_session.message("G", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'F3', OrigClOrdID 'F2', Symbol 'ZVZZT', Side '1', OrderQty '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F3"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F2"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'F4', OrigClOrdID 'F1', Symbol 'ZVZZT', Side '1', OrderQty '100'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"F4"});   // ClOrdID
            fix_put(body, 41, std::string_view{"F1"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
        }
        // Every OrderCancelReject ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_ordercancelreject = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_ordercancelreject.size(), 3u);
        {
            const std::string& m = asker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "0x0010"), "Text (58) is '" << fix_wire::field(m, 58) << "', not '0x0010'");
        }
        {
            const std::string& m = asker1_fix_ordercancelreject[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F3"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F2"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 37), "Unknown"), "OrderID (37) is '" << fix_wire::field(m, 37) << "', not 'Unknown'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "1"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "1"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '1'");
        }
        {
            const std::string& m = asker1_fix_ordercancelreject[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "F4"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'F4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "F1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'F1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "0"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '0'");
        }
    });
}

// transform fix_rejected_price: PriceUpToTheMaximumOverFixIsTaken
// Says (transform fix_rejected_unpriced): a price beyond OUCH's, $199,999.99
BOOST_AUTO_TEST_CASE(VerifyFixRejectedPricePriceUpToTheMaximumOverFixIsTaken) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'P1', HandlInst '1', Symbol 'ZVZZT', Side '2', OrderQty '100', OrdType '2', Price '199999.50', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"P1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"199999.50"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'P2', HandlInst '1', Symbol 'ZVZZT', Side '2', OrderQty '100', OrdType '2', Price '200000', TimeInForce '0'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"P2"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"200000"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "P1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'P1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "P2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'P2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "X"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'X'");
        }
    });
}

// transform fix_purge_orders: OrderPurgeOverFixCancelsTheOrdersOfTheSymbolItNames
// Says (transform fix_purge_orders): the cancellation of one or more orders that are currently booked at the exchange if they match the criteria specified in the request
BOOST_AUTO_TEST_CASE(VerifyFixPurgeOrdersOrderPurgeOverFixCancelsTheOrdersOfTheSymbolItNames) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'D1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '0.90'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"D1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.90"});   // Price
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'D2', HandlInst '1', Symbol 'ZWZZT', Side '1', OrderQty '100', OrdType '2', Price '0.90'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"D2"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZWZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.90"});   // Price
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderPurgeRequest as ASKER1 on Fix: Account 'ASKER1', PurgeRequestType '1', ClientID 'ASKR', Symbol 'ZVZZT', ClOrdID 'P1'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 1, std::string_view{"ASKER1"});   // Account
            fix_put(body, 22202, std::string_view{"1"});   // PurgeRequestType
            fix_put(body, 109, std::string_view{"ASKR"});   // ClientID
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 11, std::string_view{"P1"});   // ClOrdID
            asker1_fix_session.message("PQ", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderCancelRequest as ASKER1 on Fix: ClOrdID 'C2', OrigClOrdID 'D2', Symbol 'ZWZZT', Side '1'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"C2"});   // ClOrdID
            fix_put(body, 41, std::string_view{"D2"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZWZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            asker1_fix_session.message("F", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 4u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "D1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'D1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "D2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'D2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = asker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "D1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'D1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        {
            const std::string& m = asker1_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "C2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'C2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderPurgeResponse ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_orderpurgeresponse = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "PR"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_orderpurgeresponse.size(), 1u);
        {
            const std::string& m = asker1_fix_orderpurgeresponse[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "P1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'P1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 22202), "1"), "PurgeRequestType (22202) is '" << fix_wire::field(m, 22202) << "', not '1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 22203), "1"), "PurgeRequestResponse (22203) is '" << fix_wire::field(m, 22203) << "', not '1'");
        }
    });
}

// transform fix_rejected_disabled: DisabledPortOverFixRejectsNewOrdersUntilEnabled
// Says (transform fix_disabled): submissions of new orders on a particular account
BOOST_AUTO_TEST_CASE(VerifyFixRejectedDisabledDisabledPortOverFixRejectsNewOrdersUntilEnabled) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& gatewayfixmaker) {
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
        // ASKER1 logs on over Fix.
        std::vector<std::string> asker1_fix_told;
        std::string asker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold asker1_fix_handler{ asker1_fix_told };
        std::size_t asker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> asker1_fix_to = [&](const char* b, std::size_t n) { gatewayfixmaker.on_bytes(asker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> asker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ASKER1", "INET" }, asker1_fix_to, asker1_fix_handler);
        asker1_fix_client = gatewayfixmaker.connect([&](const char* b, std::size_t n) { asker1_fix_pending.append(b, n); });
        auto asker1_fix_read = [&] { while (!asker1_fix_pending.empty()) { std::string got; got.swap(asker1_fix_pending); asker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        asker1_fix_session.login(30, sim::clock::now_nanos());
        asker1_fix_read();
        BOOST_REQUIRE(asker1_fix_session.in_logged_on());
        // Send OrderPurgeRequest as ASKER1 on Fix: Account 'ASKER1', PurgeRequestType '2', ClientID 'ASKR', ClOrdID 'P1'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 1, std::string_view{"ASKER1"});   // Account
            fix_put(body, 22202, std::string_view{"2"});   // PurgeRequestType
            fix_put(body, 109, std::string_view{"ASKR"});   // ClientID
            fix_put(body, 11, std::string_view{"P1"});   // ClOrdID
            asker1_fix_session.message("PQ", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'D1', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '0.90'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"D1"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.90"});   // Price
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send OrderPurgeRequest as ASKER1 on Fix: Account 'ASKER1', PurgeRequestType '3', ClientID 'ASKR', ClOrdID 'P2'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 1, std::string_view{"ASKER1"});   // Account
            fix_put(body, 22202, std::string_view{"3"});   // PurgeRequestType
            fix_put(body, 109, std::string_view{"ASKR"});   // ClientID
            fix_put(body, 11, std::string_view{"P2"});   // ClOrdID
            asker1_fix_session.message("PQ", body, sim::clock::now_nanos());
            asker1_fix_read();
        }
        // Send NewOrderSingle as ASKER1 on Fix: ClOrdID 'D2', HandlInst '1', Symbol 'ZVZZT', Side '1', OrderQty '100', OrdType '2', Price '0.90'
        {
            asker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"D2"});   // ClOrdID
            fix_put(body, 21, std::string_view{"1"});   // HandlInst
            fix_put(body, 55, std::string_view{"ZVZZT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.90"});   // Price
            asker1_fix_session.message("D", body, sim::clock::now_nanos());
            asker1_fix_read();
        }

        // Every OrderPurgeResponse ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_orderpurgeresponse = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "PR"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_orderpurgeresponse.size(), 2u);
        {
            const std::string& m = asker1_fix_orderpurgeresponse[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "P1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'P1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 22202), "2"), "PurgeRequestType (22202) is '" << fix_wire::field(m, 22202) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 22203), "1"), "PurgeRequestResponse (22203) is '" << fix_wire::field(m, 22203) << "', not '1'");
        }
        {
            const std::string& m = asker1_fix_orderpurgeresponse[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "P2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'P2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 22202), "3"), "PurgeRequestType (22202) is '" << fix_wire::field(m, 22202) << "', not '3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 22203), "1"), "PurgeRequestResponse (22203) is '" << fix_wire::field(m, 22203) << "', not '1'");
        }
        // Every ExecutionReport ASKER1 was told on Fix, in the order said.
        asker1_fix_read();
        auto asker1_fix_executionreport = said(asker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(asker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = asker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "D1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'D1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "L"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'L'");
        }
        {
            const std::string& m = asker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "D2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'D2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

