// The exchange tests of fix_replace_busy, fix_invalid_min_qty, fix_replace_price_removed, fix_cancel_invalid_clordid, fix_replace_invalid_clordid, fix_replace_invalid_account, fix_replace_invalid_quantity, fix_replace_invalid_peg_difference, fix_replace_below_executed, fix_replace_order, fix_replace_too_late, as Iex.IexEquities.Equities.Complete.Fix.Gateway.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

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

// transform fix_invalid_min_qty: MinQtyOnRouterOrderMarkedRIsRejected
// Says (transform fix_invalid_min_qty): "18=r, s, t, u", r, s and t being "accepted and converted to [u]" (pp. 6, 10), so each of the four is refused
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMinQtyMinQtyOnRouterOrderMarkedRIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M1', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0', ExecInst 'r', MinQty '100', MaxFloor '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 18, std::string_view{"r"});   // ExecInst
            fix_put(body, 110, std::string_view{"100"});   // MinQty
            fix_put(body, 111, std::string_view{"0"});   // MaxFloor
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M2', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0', ExecInst 'r'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 18, std::string_view{"r"});   // ExecInst
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "M1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'M1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTagCombinationForMinQty"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTagCombinationForMinQty'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "M2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'M2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

// transform fix_invalid_min_qty: MinQtyOnRouterOrderMarkedSIsRejected
// Says (transform fix_invalid_min_qty): "18=r, s, t, u", r, s and t being "accepted and converted to [u]" (pp. 6, 10), so each of the four is refused
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMinQtyMinQtyOnRouterOrderMarkedSIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M1', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0', ExecInst 's', MinQty '100', MaxFloor '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 18, std::string_view{"s"});   // ExecInst
            fix_put(body, 110, std::string_view{"100"});   // MinQty
            fix_put(body, 111, std::string_view{"0"});   // MaxFloor
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M2', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0', ExecInst 's'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 18, std::string_view{"s"});   // ExecInst
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "M1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'M1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTagCombinationForMinQty"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTagCombinationForMinQty'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "M2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'M2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

// transform fix_invalid_min_qty: MinQtyOnRouterOrderMarkedTIsRejected
// Says (transform fix_invalid_min_qty): "18=r, s, t, u", r, s and t being "accepted and converted to [u]" (pp. 6, 10), so each of the four is refused
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMinQtyMinQtyOnRouterOrderMarkedTIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M1', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0', ExecInst 't', MinQty '100', MaxFloor '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 18, std::string_view{"t"});   // ExecInst
            fix_put(body, 110, std::string_view{"100"});   // MinQty
            fix_put(body, 111, std::string_view{"0"});   // MaxFloor
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M2', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0', ExecInst 't'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 18, std::string_view{"t"});   // ExecInst
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "M1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'M1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "8"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 103), "0"), "OrdRejReason (103) is '" << fix_wire::field(m, 103) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTagCombinationForMinQty"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTagCombinationForMinQty'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "M2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'M2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

// transform fix_replace_price_removed: ReplaceLeavingOutTheLimitPriceIsRefused
// Says (transform fix_replace_price_removed): No priced orders, Limit or Peg, can be amended to remove the price.
BOOST_AUTO_TEST_CASE(VerifyFixReplacePriceRemovedReplaceLeavingOutTheLimitPriceIsRefused) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'M1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"M1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'M1', ClOrdID 'M2', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"M1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"M2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidPrice"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidPrice'");
        }
    });
}

// transform fix_cancel_invalid_clordid: CancelWithClOrdIdHoldingAPipeIsRefused
// Says (transform fix_cancel_invalid_clordid): Max length: 20 chars
BOOST_AUTO_TEST_CASE(VerifyFixCancelInvalidClordidCancelWithClOrdIdHoldingAPipeIsRefused) {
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
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C|1', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C|1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            maker1_fix_session.message("F", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C9', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C9"});   // ClOrdID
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "C|1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'C|1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "1"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "BrokerOption"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'BrokerOption'");
        }
    });
}

// transform fix_replace_invalid_clordid: ReplaceWithClOrdIdLongerThanTwentyCharactersIsRefused
// Says (transform fix_replace_invalid_clordid): Max length: 20 chars
BOOST_AUTO_TEST_CASE(VerifyFixReplaceInvalidClordidReplaceWithClOrdIdLongerThanTwentyCharactersIsRefused) {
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
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'R12345678901234567890', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.01', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"R12345678901234567890"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.01"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C9', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C9"});   // ClOrdID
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R12345678901234567890"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R12345678901234567890'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "BrokerOption"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'BrokerOption'");
        }
    });
}

// transform fix_replace_invalid_account: ReplaceWithAccountLongerThanSixteenCharactersIsRefused
// Says (transform fix_replace_invalid_account): Max length: 16 chars
BOOST_AUTO_TEST_CASE(VerifyFixReplaceInvalidAccountReplaceWithAccountLongerThanSixteenCharactersIsRefused) {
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
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'R1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', Account 'ACCOUNT1234567890'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"R1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 1, std::string_view{"ACCOUNT1234567890"});   // Account
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C9', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C9"});   // ClOrdID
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "BrokerOption"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'BrokerOption'");
        }
    });
}

// transform fix_replace_invalid_quantity: ReplaceToZeroSharesIsRefused
// Says (transform fix_replace_invalid_quantity): 1-10,000,000
BOOST_AUTO_TEST_CASE(VerifyFixReplaceInvalidQuantityReplaceToZeroSharesIsRefused) {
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
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'R1', Symbol 'ZIEXT', Side '1', OrderQty '0', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"R1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"0"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C9', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C9"});   // ClOrdID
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidOrderQty"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidOrderQty'");
        }
    });
}

// transform fix_replace_invalid_peg_difference: ReplaceWithPegDifferenceAboveOneHundredIsRefused
// Says (transform fix_replace_invalid_peg_difference): The domain of values for PegDifference are: [-100.00 ... 100.00]
BOOST_AUTO_TEST_CASE(VerifyFixReplaceInvalidPegDifferenceReplaceWithPegDifferenceAboveOneHundredIsRefused) {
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
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'R1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', PegDifference '100.01'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"R1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 211, std::string_view{"100.01"});   // PegDifference
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'C9', Symbol 'ZIEXT', Side '1', OrderQty '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C9"});   // ClOrdID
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "BrokerOption"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'BrokerOption'");
        }
    });
}

// transform fix_replace_below_executed: ReplaceBelowTheExecutedQuantityIsRefused
// Says (transform fix_replace_below_executed): Cannot be less than currently executed quantity
BOOST_AUTO_TEST_CASE(VerifyFixReplaceBelowExecutedReplaceBelowTheExecutedQuantityIsRefused) {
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
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '300', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'R1', Symbol 'ZIEXT', Side '1', OrderQty '50', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"R1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"50"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'R2', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"R2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 14), "100"), "CumQty (14) is '" << fix_wire::field(m, 14) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "200"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '200'");
        }
        {
            const std::string& m = maker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "5"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '5'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "5"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '5'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 38), "200"), "OrderQty (38) is '" << fix_wire::field(m, 38) << "', not '200'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 14), "100"), "CumQty (14) is '" << fix_wire::field(m, 14) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "100"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '100'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "2"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidOrderQty"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidOrderQty'");
        }
    });
}

// transform fix_replace_order: ReplaceStatingAnotherAccountOverwritesItsAccount
// Says (transform fix_replace_order): will overwrite
BOOST_AUTO_TEST_CASE(VerifyFixReplaceOrderReplaceStatingAnotherAccountOverwritesItsAccount) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', Account 'FIRST'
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
            fix_put(body, 1, std::string_view{"FIRST"});   // Account
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'R1', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '0', Account 'SECOND'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"R1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 1, std::string_view{"SECOND"});   // Account
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send OrderCancelRequest as MAKER1 on Fix: OrigClOrdID 'R1', ClOrdID 'C1', Symbol 'ZIEXT', Side '1', OrderQty '200'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"R1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"C1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 1), "FIRST"), "Account (1) is '" << fix_wire::field(m, 1) << "', not 'FIRST'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "5"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '5'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 1), "SECOND"), "Account (1) is '" << fix_wire::field(m, 1) << "', not 'SECOND'");
        }
        {
            const std::string& m = maker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 1), "SECOND"), "Account (1) is '" << fix_wire::field(m, 1) << "', not 'SECOND'");
        }
    });
}

// transform fix_replace_too_late: ReplaceOfAnOnOpenOrderAfterTheLockInIsRefused
// Says (transform fix_replace_too_late): Cancel / Replace requests are rejected for specific order types after an auction's Lock-In time
BOOST_AUTO_TEST_CASE(VerifyFixReplaceTooLateReplaceOfAnOnOpenOrderAfterTheLockInIsRefused) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '2'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"2"});   // TimeInForce
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send OrderCancelReplaceRequest as MAKER1 on Fix: OrigClOrdID 'B1', ClOrdID 'R1', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.00', TimeInForce '2'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 41, std::string_view{"B1"});   // OrigClOrdID
            fix_put(body, 11, std::string_view{"R1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"2"});   // TimeInForce
            maker1_fix_session.message("G", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 1u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        // Every OrderCancelReject MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_ordercancelreject = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "9"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_ordercancelreject.size(), 1u);
        {
            const std::string& m = maker1_fix_ordercancelreject[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "R1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'R1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 41), "B1"), "OrigClOrdID (41) is '" << fix_wire::field(m, 41) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 102), "0"), "CxlRejReason (102) is '" << fix_wire::field(m, 102) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 434), "2"), "CxlRejResponseTo (434) is '" << fix_wire::field(m, 434) << "', not '2'");
        }
    });
}

