// The exchange tests of fix_invalid_clordid_length, fix_invalid_clordid_characters, fix_cancel_unmatched, fix_cancel_order, fix_replace_market_refused, fix_risk_share_size, fix_risk_notional, fix_risk_share_size_replace, fix_arc_gross_notional, fix_arc_net_notional, fix_cancel_on_disconnect_all, fix_rejected_busy, fix_replace_busy, as Iex.IexEquities.Equities.Complete.Fix.Gateway.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform fix_invalid_clordid_length: ClOrdIdLongerThanTwentyCharactersIsRejected
// Says (transform fix_invalid_clordid_length): Max length: 20 chars
BOOST_AUTO_TEST_CASE(VerifyFixInvalidClordidLengthClOrdIdLongerThanTwentyCharactersIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'ABCDEFGHIJKLMNOPQRSTU', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"ABCDEFGHIJKLMNOPQRSTU"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'ABCDEFGHIJKLMNOPQRST', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"ABCDEFGHIJKLMNOPQRST"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "ABCDEFGHIJKLMNOPQRSTU"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'ABCDEFGHIJKLMNOPQRSTU'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "BrokerOption"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'BrokerOption'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "ABCDEFGHIJKLMNOPQRST"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'ABCDEFGHIJKLMNOPQRST'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

// transform fix_invalid_clordid_characters: ClOrdIdHoldingAPipeIsRejected
// Says (transform fix_invalid_clordid_characters): ASCII characters not permitted
BOOST_AUTO_TEST_CASE(VerifyFixInvalidClordidCharactersClOrdIdHoldingAPipeIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'A|1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"A|1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'A-1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"A-1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "A|1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'A|1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "BrokerOption"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'BrokerOption'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "A-1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'A-1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

// transform fix_cancel_unmatched: CancelNamingAnotherQuantityIsRefused
// Says (transform fix_cancel_unmatched): Must match original order quantity
BOOST_AUTO_TEST_CASE(VerifyFixCancelUnmatchedCancelNamingAnotherQuantityIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C1', Symbol 'ZIEXT', Side '1', OrderQty '200'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C2', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "C1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'C1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "1"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Must match original order"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Must match original order'");
        }
    });
}

// transform fix_cancel_unmatched: CancelNamingAnotherSideIsRefused
// Says (transform fix_cancel_unmatched): Must align with original side.
// Judgement (transform fix_cancel_unmatched): CxlRejReason 2, Exchange Option, as for a replace that does not match
BOOST_AUTO_TEST_CASE(VerifyFixCancelUnmatchedCancelNamingAnotherSideIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '5', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', LocateReqd 'N'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"5"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 114, std::string_view{"N"});   // LocateReqd
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'S1', ClOrdID 'C1', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"S1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'S1', ClOrdID 'C2', Symbol 'ZIEXT', Side '5', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"S1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"5"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "C1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'C1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "S1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "1"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '1'");
        }
    });
}

// transform fix_cancel_unmatched: CancelOfAReplacedOrderMatchesItsNewQuantity
// Says (transform fix_cancel_unmatched): Must match original order quantity
// Judgement (transform fix_cancel_unmatched): the original order quantity is the order's as last accepted
BOOST_AUTO_TEST_CASE(VerifyFixCancelUnmatchedCancelOfAReplacedOrderMatchesItsNewQuantity) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'B2', Symbol 'ZIEXT', Side '1', OrderQty '300', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"B2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B2', ClOrdID 'C1', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B2"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B2', ClOrdID 'C2', Symbol 'ZIEXT', Side '1', OrderQty '300'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B2"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 3u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "5"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '5'");
        }
        {
            const std::string& m = maker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "C1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'C1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B2"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "1"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '1'");
        }
    });
}

// transform fix_cancel_order: CancelOfASellShortNamingSellLongCancelsIt
// Says (transform fix_cancel_order): If original order was Sell, cancel may be any of Sell Long, Sell Short, or Sell Short Exempt.
BOOST_AUTO_TEST_CASE(VerifyFixCancelOrderCancelOfASellShortNamingSellLongCancelsIt) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '5', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', LocateReqd 'N'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"5"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 114, std::string_view{"N"});   // LocateReqd
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'S1', ClOrdID 'C2', Symbol 'ZIEXT', Side '2', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"S1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
    });
}

// transform fix_replace_market_refused: ReplaceOfAQueuedMarketOrderIsRefused
// Says (transform fix_replace_market_refused): IEX accepts cancel requests for Market orders and orders marked with a TIF of IOC or FOK, however amendments are rejected for these types of orders
BOOST_AUTO_TEST_CASE(VerifyFixReplaceMarketRefusedReplaceOfAQueuedMarketOrderIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '1', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"1"});   // OrdType
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'M1', ClOrdID 'M2', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '1', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"M1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"M2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"1"});   // OrdType
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'M1', ClOrdID 'C1', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"M1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "M1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'M1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "M2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'M2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "M1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'M1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Market orders may not be amended"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Market orders may not be amended'");
        }
    });
}

// transform fix_risk_share_size: OrderAboveTheDefaultMaxShareSizeIsRejected
// Says (transform fix_risk_share_size): Max Order Share Size: (Default = 1,000,000 shares)
BOOST_AUTO_TEST_CASE(VerifyFixRiskShareSizeOrderAboveTheDefaultMaxShareSizeIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '1000001', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"1000001"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B2', Symbol 'ZIEXT', Side '1', OrderQty '1000000', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"1000000"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "3"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "ExceededMaxSharesPerOrder"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'ExceededMaxSharesPerOrder'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

// transform fix_risk_notional: OrderAboveTheDefaultMaxNotionalValueIsRejected
// Says (transform fix_risk_notional): Max Order Notional Value: (Default = $30,000,000)
BOOST_AUTO_TEST_CASE(VerifyFixRiskNotionalOrderAboveTheDefaultMaxNotionalValueIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '300001', OrdType '2', Price '100.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300001"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"100.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B2', Symbol 'ZIEXT', Side '1', OrderQty '300000', OrdType '2', Price '100.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300000"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"100.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "3"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "ExceededMaxNotionalPerOrder"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'ExceededMaxNotionalPerOrder'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

// transform fix_risk_share_size_replace: ReplaceAboveTheDefaultMaxShareSizeIsRefused
// Says (transform fix_risk_share_size_replace): Max Order Share Size: (Default = 1,000,000 shares)
// Judgement (transform fix_risk_share_size_replace): the form's limit holds of the order as the replace leaves it
BOOST_AUTO_TEST_CASE(VerifyFixRiskShareSizeReplaceReplaceAboveTheDefaultMaxShareSizeIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'B2', Symbol 'ZIEXT', Side '1', OrderQty '1000001', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"B2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"1000001"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C1', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "ExceededMaxSharesPerOrder"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'ExceededMaxSharesPerOrder'");
        }
    });
}

// transform fix_arc_gross_notional: AggregateRiskLimitExceededStopsAndCancels
// Says (transform fix_arc_gross_notional): If an ARC Limit is exceeded new orders will be automatically rejected and all open orders will be cancelled
// Says (transform fix_arc_gross_notional): There is no netting of buys and sales in the same symbol or across symbols
BOOST_AUTO_TEST_CASE(VerifyFixArcGrossNotionalAggregateRiskLimitExceededStopsAndCancels) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // ARCLIM logs on over Fix.
        std::vector<std::string> arclim_fix_told;
        std::string arclim_fix_pending;   // what the venue sent, not yet read by the client
        FixTold arclim_fix_handler{ arclim_fix_told };
        std::size_t arclim_fix_client = 0;
        std::function<void(const char*, std::size_t)> arclim_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(arclim_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> arclim_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ARCLIM", "IEXG" }, arclim_fix_to, arclim_fix_handler);
        arclim_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { arclim_fix_pending.append(b, n); });
        auto arclim_fix_read = [&] { while (!arclim_fix_pending.empty()) { std::string got; got.swap(arclim_fix_pending); arclim_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        arclim_fix_session.login(30, sim::clock::now_nanos());
        arclim_fix_read();
        BOOST_REQUIRE(arclim_fix_session.in_logged_on());
        // Send NewOrderSingle as ARCLIM on Fix: ClOrdID 'B0', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '0.90', TimeInForce '0'
        {
            arclim_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B0"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.90"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arclim_fix_session.message("D", body, sim::clock::now_nanos());
            arclim_fix_read();
        }
        // Send NewOrderSingle as ARCLIM on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            arclim_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arclim_fix_session.message("D", body, sim::clock::now_nanos());
            arclim_fix_read();
        }
        // Send NewOrderSingle as ARCLIM on Fix: ClOrdID 'B2', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            arclim_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arclim_fix_session.message("D", body, sim::clock::now_nanos());
            arclim_fix_read();
        }
        // Send NewOrderSingle as ARCLIM on Fix: ClOrdID 'B3', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            arclim_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B3"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arclim_fix_session.message("D", body, sim::clock::now_nanos());
            arclim_fix_read();
        }

        // Every ExecutionReport ARCLIM was told on Fix, in the order said.
        arclim_fix_read();
        auto arclim_fix_executionreport = said(arclim_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(arclim_fix_executionreport.size(), 7u);
        {
            const std::string& m = arclim_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B0"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = arclim_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = arclim_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        {
            const std::string& m = arclim_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = arclim_fix_executionreport[4];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        {
            const std::string& m = arclim_fix_executionreport[5];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B0"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        {
            const std::string& m = arclim_fix_executionreport[6];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B3"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Aggregate risk limit exceeded"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Aggregate risk limit exceeded'");
        }
    });
}

// transform fix_arc_net_notional: NetAggregateRiskLimitNetsBuysAgainstSells
// Says (transform fix_arc_net_notional): the absolute net sum of the notional value of all buy and sell trades
// Says (transform fix_arc_net_notional): If an ARC Limit is exceeded new orders will be automatically rejected and all open orders will be cancelled
BOOST_AUTO_TEST_CASE(VerifyFixArcNetNotionalNetAggregateRiskLimitNetsBuysAgainstSells) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '300', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '0.99', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.99"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // ARCNET logs on over Fix.
        std::vector<std::string> arcnet_fix_told;
        std::string arcnet_fix_pending;   // what the venue sent, not yet read by the client
        FixTold arcnet_fix_handler{ arcnet_fix_told };
        std::size_t arcnet_fix_client = 0;
        std::function<void(const char*, std::size_t)> arcnet_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(arcnet_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> arcnet_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "ARCNET", "IEXG" }, arcnet_fix_to, arcnet_fix_handler);
        arcnet_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { arcnet_fix_pending.append(b, n); });
        auto arcnet_fix_read = [&] { while (!arcnet_fix_pending.empty()) { std::string got; got.swap(arcnet_fix_pending); arcnet_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        arcnet_fix_session.login(30, sim::clock::now_nanos());
        arcnet_fix_read();
        BOOST_REQUIRE(arcnet_fix_session.in_logged_on());
        // Send NewOrderSingle as ARCNET on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            arcnet_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arcnet_fix_session.message("D", body, sim::clock::now_nanos());
            arcnet_fix_read();
        }
        // Send NewOrderSingle as ARCNET on Fix: ClOrdID 'A1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '0.99', TimeInForce '0'
        {
            arcnet_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"A1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.99"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arcnet_fix_session.message("D", body, sim::clock::now_nanos());
            arcnet_fix_read();
        }
        // Send NewOrderSingle as ARCNET on Fix: ClOrdID 'B0', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '0.90', TimeInForce '0'
        {
            arcnet_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B0"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.90"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arcnet_fix_session.message("D", body, sim::clock::now_nanos());
            arcnet_fix_read();
        }
        // Send NewOrderSingle as ARCNET on Fix: ClOrdID 'B2', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            arcnet_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arcnet_fix_session.message("D", body, sim::clock::now_nanos());
            arcnet_fix_read();
        }
        // Send NewOrderSingle as ARCNET on Fix: ClOrdID 'B3', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            arcnet_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B3"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arcnet_fix_session.message("D", body, sim::clock::now_nanos());
            arcnet_fix_read();
        }
        // Send NewOrderSingle as ARCNET on Fix: ClOrdID 'B4', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            arcnet_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B4"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            arcnet_fix_session.message("D", body, sim::clock::now_nanos());
            arcnet_fix_read();
        }

        // Every ExecutionReport ARCNET was told on Fix, in the order said.
        arcnet_fix_read();
        auto arcnet_fix_executionreport = said(arcnet_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(arcnet_fix_executionreport.size(), 11u);
        {
            const std::string& m = arcnet_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "A1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'A1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "A1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'A1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "0.99"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '0.99'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[4];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B0"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[5];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[6];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[7];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B3"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[8];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B3"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[9];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B0"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        {
            const std::string& m = arcnet_fix_executionreport[10];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B4"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Aggregate risk limit exceeded"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Aggregate risk limit exceeded'");
        }
    });
}

// transform fix_cancel_on_disconnect_all: DisconnectCancelsTheOpenOrdersOfAPortChoosingAll
// Says (transform fix_cancel_on_disconnect_all): All: Cancel all open orders (Continuous Book, On-Open, and On-Close).
// Judgement (transform fix_cancel_on_disconnect_all): a session ended by its own Logout is no disconnection
BOOST_AUTO_TEST_CASE(VerifyFixCancelOnDisconnectAllDisconnectCancelsTheOpenOrdersOfAPortChoosingAll) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // TAKER1 logs on over Fix.
        std::vector<std::string> taker1_fix_told;
        std::string taker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold taker1_fix_handler{ taker1_fix_told };
        std::size_t taker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> taker1_fix_to = [&](const char* b, std::size_t n) { gatewaytakerbasic.on_bytes(taker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> taker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "TAKER1", "IEXG" }, taker1_fix_to, taker1_fix_handler);
        taker1_fix_client = gatewaytakerbasic.connect([&](const char* b, std::size_t n) { taker1_fix_pending.append(b, n); });
        auto taker1_fix_read = [&] { while (!taker1_fix_pending.empty()) { std::string got; got.swap(taker1_fix_pending); taker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        taker1_fix_session.login(30, sim::clock::now_nanos());
        taker1_fix_read();
        BOOST_REQUIRE(taker1_fix_session.in_logged_on());
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.10', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.10"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }
        // MAKER1's session on Fix drops, without its Logout.
        maker1_fix_read();
        gatewaymakerbasic.disconnect(maker1_fix_client);

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 1u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
        }
        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZIEXT"));
        }
    });
}

// transform fix_rejected_busy: NewOrderPastTheBacklogLimitIsAnsweredBusy
// Judgement (transform fix_rejected_busy): holding more than its limit of messages unread, the gateway answers a new order itself, as busy, and it never reaches the engine
// Judgement (transform fix_rejected_busy): it is rejected as the order-quantity reject is, OrdRejReason 0, Broker option, its Text saying why
BOOST_AUTO_TEST_CASE(VerifyFixRejectedBusyNewOrderPastTheBacklogLimitIsAnsweredBusy) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        heard.backlog = 10001;   // the gateways hold 10001 message(s) unread from here on
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '10.00', TimeInForce '0', OrderCapacity 'A', TransactTime '20261210-14:30:00.000'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"10.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 47, std::string_view{"A"});   // OrderCapacity
            fix_put(body, 60, std::string_view{"20261210-14:30:00.000"});   // TransactTime
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        heard.backlog = 5000;   // the gateways hold 5000 message(s) unread from here on
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S2', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '10.01', TimeInForce '0', OrderCapacity 'A', TransactTime '20261210-14:30:00.000'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"10.01"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 47, std::string_view{"A"});   // OrderCapacity
            fix_put(body, 60, std::string_view{"20261210-14:30:00.000"});   // TransactTime
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        heard.backlog = 4999;   // the gateways hold 4999 message(s) unread from here on
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S3', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '10.02', TimeInForce '0', OrderCapacity 'A', TransactTime '20261210-14:30:00.000'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S3"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"10.02"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 47, std::string_view{"A"});   // OrderCapacity
            fix_put(body, 60, std::string_view{"20261210-14:30:00.000"});   // TransactTime
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 3u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Gateway busy"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Gateway busy'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Gateway busy"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Gateway busy'");
        }
        {
            const std::string& m = maker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S3"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        // Every Order Accepted Message the engine said, in the order said.
        auto ipc_order_accepted_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
        BOOST_REQUIRE_EQUAL(ipc_order_accepted_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_accepted_message::parse(reinterpret_cast<std::byte*>(ipc_order_accepted_message[0].data()) + 3);
        }
    });
}

// transform fix_replace_busy: ReplacePastTheBacklogLimitIsAnsweredBusy
// Judgement (transform fix_replace_busy): holding more than its limit of messages unread, the gateway answers a replace itself, as busy, and the order stands as it was
BOOST_AUTO_TEST_CASE(VerifyFixReplaceBusyReplacePastTheBacklogLimitIsAnsweredBusy) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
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
        // MAKER1 logs on over Fix.
        std::vector<std::string> maker1_fix_told;
        std::string maker1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold maker1_fix_handler{ maker1_fix_told };
        std::size_t maker1_fix_client = 0;
        std::function<void(const char*, std::size_t)> maker1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(maker1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> maker1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "MAKER1", "IEXG" }, maker1_fix_to, maker1_fix_handler);
        maker1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { maker1_fix_pending.append(b, n); });
        auto maker1_fix_read = [&] { while (!maker1_fix_pending.empty()) { std::string got; got.swap(maker1_fix_pending); maker1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        maker1_fix_session.login(30, sim::clock::now_nanos());
        maker1_fix_read();
        BOOST_REQUIRE(maker1_fix_session.in_logged_on());
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '10.00', TimeInForce '0', OrderCapacity 'A', TransactTime '20261210-14:30:00.000'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"10.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 47, std::string_view{"A"});   // OrderCapacity
            fix_put(body, 60, std::string_view{"20261210-14:30:00.000"});   // TransactTime
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        heard.backlog = 10001;   // the gateways hold 10001 message(s) unread from here on
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: ClOrdID 'S2', OrigClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '10.01', TimeInForce '0', OrderCapacity 'A', TransactTime '20261210-14:30:01.000'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S2"});   // ClOrdID
            fix_put(body, 41, std::string_view{"S1"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"10.01"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 47, std::string_view{"A"});   // OrderCapacity
            fix_put(body, 60, std::string_view{"20261210-14:30:01.000"});   // TransactTime
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        const std::size_t before_9_ipc = heard.ipc.size();
        // Send OrderCancelRequest as MAKER1 on Fix: ClOrdID 'C1', OrigClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', TransactTime '20261210-14:30:02.000'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"C1"});   // ClOrdID
            fix_put(body, 41, std::string_view{"S1"});   // OrigClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 60, std::string_view{"20261210-14:30:02.000"});   // TransactTime
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "Gateway busy"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'Gateway busy'");
        }
        // Every Order Accepted Message the engine said, in the order said.
        auto ipc_order_accepted_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
        BOOST_REQUIRE_EQUAL(ipc_order_accepted_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_accepted_message::parse(reinterpret_cast<std::byte*>(ipc_order_accepted_message[0].data()) + 3);
        }
        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_9_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

