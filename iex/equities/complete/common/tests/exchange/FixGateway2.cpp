// The exchange tests of Iex.IexEquities.Equities.Complete.Fix.Gateway.Exchange.Verification, run on the venue Fixture.cpp builds.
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

// transform fix_invalid_min_qty: FixedPegWithMinQtyIsRejected
// Says (transform fix_invalid_min_qty): A MinQty the protocol does not take with the order
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMinQtyFixedPegWithMinQtyIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType 'P', Price '1.02', TimeInForce '0', ExecInst 'M', MinQty '50', ExtendedExecInst 'F'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"P"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 18, std::string_view{"M"});   // ExecInst
            fix_put(body, 110, std::string_view{"50"});   // MinQty
            fix_put(body, 9416, std::string_view{"F"});   // ExtendedExecInst
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 1u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "8"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '8'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTagCombinationForMinQty"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTagCombinationForMinQty'");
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

// transform fix_new_order: PostOnlyBuyOverFixPostsAnIncrementBelowTheOffer
// Says (transform fix_new_order): Its DisplayInst (9140) P makes it a Post Only order
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderPostOnlyBuyOverFixPostsAnIncrementBelowTheOffer) {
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
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.02', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.02', TimeInForce '0', DisplayInst 'P'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 9140, std::string_view{"P"});   // DisplayInst
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'S2', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.01', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.01"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }

        // Every ExecutionReport TAKER1 was told on Fix, in the order said.
        taker1_fix_read();
        auto taker1_fix_executionreport = said(taker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(taker1_fix_executionreport.size(), 3u);
        {
            const std::string& m = taker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.01"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.01'");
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.01"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.01'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 14), "100"), "CumQty (14) is '" << fix_wire::field(m, 14) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
    });
}

// transform fix_new_order: ReserveOverFixHearsItsFillsOnceShownAgain
// Says (transform fix_new_order): Its MaxFloor (111) above zero and below its OrderQty makes it a reserve order
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderReserveOverFixHearsItsFillsOnceShownAgain) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '300', OrdType '2', Price '1.02', TimeInForce '0', MaxFloor '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 111, std::string_view{"100"});   // MaxFloor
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
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.02', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'B2', Symbol 'ZIEXT', Side '1', OrderQty '200', OrdType '2', Price '1.02', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"200"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }

        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 4u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.02"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.02'");
        }
        {
            const std::string& m = maker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.02"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.02'");
        }
        {
            const std::string& m = maker1_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.02"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.02'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        // Every ExecutionReport TAKER1 was told on Fix, in the order said.
        taker1_fix_read();
        auto taker1_fix_executionreport = said(taker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(taker1_fix_executionreport.size(), 5u);
        {
            const std::string& m = taker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.02"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.02'");
        }
        {
            const std::string& m = taker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.02"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.02'");
        }
        {
            const std::string& m = taker1_fix_executionreport[4];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.02"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.02'");
        }
    });
}

// transform fix_new_order: MinExecWithCancelRemainingOverFixCancelsWhatIsLeft
// Says (transform fix_new_order): How its minimum is met: its MinQtyInstruction (9500)
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderMinExecWithCancelRemainingOverFixCancelsWhatIsLeft) {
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
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '600', OrdType '2', Price '1.02', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"600"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '900', OrdType '2', Price '1.02', TimeInForce '0', MaxFloor '0', MinQty '500', MinQtyInstruction 'M'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"900"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 111, std::string_view{"0"});   // MaxFloor
            fix_put(body, 110, std::string_view{"500"});   // MinQty
            fix_put(body, 9500, std::string_view{"M"});   // MinQtyInstruction
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }

        // Every ExecutionReport TAKER1 was told on Fix, in the order said.
        taker1_fix_read();
        auto taker1_fix_executionreport = said(taker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(taker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = taker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "600"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '600'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.02"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.02'");
        }
        // Every ExecutionReport MAKER1 was told on Fix, in the order said.
        maker1_fix_read();
        auto maker1_fix_executionreport = said(maker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(maker1_fix_executionreport.size(), 3u);
        {
            const std::string& m = maker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "600"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '600'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.02"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.02'");
        }
        {
            const std::string& m = maker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
        }
    });
}

// transform fix_new_order: FixedMidpointPegOverFixIsCanceledOnceTheMidpointMoves
// Says (transform fix_new_order): its ExtendedExecInst (9416) F makes a Midpoint Peg a Fixed
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderFixedMidpointPegOverFixIsCanceledOnceTheMidpointMoves) {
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
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'B0', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '0.98', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B0"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.98"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.02', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType 'P', Price '1.01', TimeInForce '0', ExecInst 'M', ExtendedExecInst 'F'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"P"});   // OrdType
            fix_put(body, 44, std::string_view{"1.01"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 18, std::string_view{"M"});   // ExecInst
            fix_put(body, 9416, std::string_view{"F"});   // ExtendedExecInst
            maker1_fix_session.message("D", body, sim::clock::now_nanos());
            maker1_fix_read();
        }
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'B2', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '0.99', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B2"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.99"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'B3', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '0.97', TimeInForce '0'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B3"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"0.97"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }

        // Every ExecutionReport TAKER1 was told on Fix, in the order said.
        taker1_fix_read();
        auto taker1_fix_executionreport = said(taker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(taker1_fix_executionreport.size(), 4u);
        {
            const std::string& m = taker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B0"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B2"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B2'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B3"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B3'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 9416), "F"), "ExtendedExecInst (9416) is '" << fix_wire::field(m, 9416) << "', not 'F'");
        }
        {
            const std::string& m = maker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 9416), "F"), "ExtendedExecInst (9416) is '" << fix_wire::field(m, 9416) << "', not 'F'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 14), "0"), "CumQty (14) is '" << fix_wire::field(m, 14) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
    });
}

// transform fix_new_order: MemberLevelKeepsApartTwoMpidsOfOneMember
// Says (transform fix_new_order): "Users have the choice of setting AIQ on a Member Affiliate, User or MPID basis"
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderMemberLevelKeepsApartTwoMpidsOfOneMember) {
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
        // AIQMA1 logs on over Fix.
        std::vector<std::string> aiqma1_fix_told;
        std::string aiqma1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqma1_fix_handler{ aiqma1_fix_told };
        std::size_t aiqma1_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqma1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqma1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqma1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQMA1", "IEXG" }, aiqma1_fix_to, aiqma1_fix_handler);
        aiqma1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqma1_fix_pending.append(b, n); });
        auto aiqma1_fix_read = [&] { while (!aiqma1_fix_pending.empty()) { std::string got; got.swap(aiqma1_fix_pending); aiqma1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqma1_fix_session.login(30, sim::clock::now_nanos());
        aiqma1_fix_read();
        BOOST_REQUIRE(aiqma1_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQMA1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqma1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqma1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqma1_fix_read();
        }
        // AIQMA2 logs on over Fix.
        std::vector<std::string> aiqma2_fix_told;
        std::string aiqma2_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqma2_fix_handler{ aiqma2_fix_told };
        std::size_t aiqma2_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqma2_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqma2_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqma2_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQMA2", "IEXG" }, aiqma2_fix_to, aiqma2_fix_handler);
        aiqma2_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqma2_fix_pending.append(b, n); });
        auto aiqma2_fix_read = [&] { while (!aiqma2_fix_pending.empty()) { std::string got; got.swap(aiqma2_fix_pending); aiqma2_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqma2_fix_session.login(30, sim::clock::now_nanos());
        aiqma2_fix_read();
        BOOST_REQUIRE(aiqma2_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQMA2 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqma2_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqma2_fix_session.message("D", body, sim::clock::now_nanos());
            aiqma2_fix_read();
        }

        // Every ExecutionReport AIQMA1 was told on Fix, in the order said.
        aiqma1_fix_read();
        auto aiqma1_fix_executionreport = said(aiqma1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqma1_fix_executionreport.size(), 1u);
        {
            const std::string& m = aiqma1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        // Every ExecutionReport AIQMA2 was told on Fix, in the order said.
        aiqma2_fix_read();
        auto aiqma2_fix_executionreport = said(aiqma2_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqma2_fix_executionreport.size(), 2u);
        {
            const std::string& m = aiqma2_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqma2_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "SelfTradePrevention"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'SelfTradePrevention'");
        }
    });
}

// transform fix_new_order: OrdersStatingNoQualifiersTakeTheirPortsDefaultIdentifier
// Says (transform fix_new_order): "the Exchange may mark orders with a default AIQ identifier by FIX session, i.e., order entry port"
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderOrdersStatingNoQualifiersTakeTheirPortsDefaultIdentifier) {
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
        // AIQDF1 logs on over Fix.
        std::vector<std::string> aiqdf1_fix_told;
        std::string aiqdf1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqdf1_fix_handler{ aiqdf1_fix_told };
        std::size_t aiqdf1_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqdf1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqdf1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqdf1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQDF1", "IEXG" }, aiqdf1_fix_to, aiqdf1_fix_handler);
        aiqdf1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqdf1_fix_pending.append(b, n); });
        auto aiqdf1_fix_read = [&] { while (!aiqdf1_fix_pending.empty()) { std::string got; got.swap(aiqdf1_fix_pending); aiqdf1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqdf1_fix_session.login(30, sim::clock::now_nanos());
        aiqdf1_fix_read();
        BOOST_REQUIRE(aiqdf1_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQDF1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            aiqdf1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            aiqdf1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqdf1_fix_read();
        }
        // AIQDF2 logs on over Fix.
        std::vector<std::string> aiqdf2_fix_told;
        std::string aiqdf2_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqdf2_fix_handler{ aiqdf2_fix_told };
        std::size_t aiqdf2_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqdf2_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqdf2_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqdf2_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQDF2", "IEXG" }, aiqdf2_fix_to, aiqdf2_fix_handler);
        aiqdf2_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqdf2_fix_pending.append(b, n); });
        auto aiqdf2_fix_read = [&] { while (!aiqdf2_fix_pending.empty()) { std::string got; got.swap(aiqdf2_fix_pending); aiqdf2_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqdf2_fix_session.login(30, sim::clock::now_nanos());
        aiqdf2_fix_read();
        BOOST_REQUIRE(aiqdf2_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQDF2 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0'
        {
            aiqdf2_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            aiqdf2_fix_session.message("D", body, sim::clock::now_nanos());
            aiqdf2_fix_read();
        }

        // Every ExecutionReport AIQDF1 was told on Fix, in the order said.
        aiqdf1_fix_read();
        auto aiqdf1_fix_executionreport = said(aiqdf1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqdf1_fix_executionreport.size(), 2u);
        {
            const std::string& m = aiqdf1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqdf1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "SelfTradePrevention"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'SelfTradePrevention'");
        }
        // Every ExecutionReport AIQDF2 was told on Fix, in the order said.
        aiqdf2_fix_read();
        auto aiqdf2_fix_executionreport = said(aiqdf2_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqdf2_fix_executionreport.size(), 1u);
        {
            const std::string& m = aiqdf2_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
    });
}

// transform fix_new_order: MemberAffiliateLevelKeepsApartTwoMembers
// Says (transform fix_new_order): "Users have the choice of setting AIQ on a Member Affiliate, User or MPID basis"
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderMemberAffiliateLevelKeepsApartTwoMembers) {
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
        // AIQOR1 logs on over Fix.
        std::vector<std::string> aiqor1_fix_told;
        std::string aiqor1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqor1_fix_handler{ aiqor1_fix_told };
        std::size_t aiqor1_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqor1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqor1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqor1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQOR1", "IEXG" }, aiqor1_fix_to, aiqor1_fix_handler);
        aiqor1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqor1_fix_pending.append(b, n); });
        auto aiqor1_fix_read = [&] { while (!aiqor1_fix_pending.empty()) { std::string got; got.swap(aiqor1_fix_pending); aiqor1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqor1_fix_session.login(30, sim::clock::now_nanos());
        aiqor1_fix_read();
        BOOST_REQUIRE(aiqor1_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQOR1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqor1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqor1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqor1_fix_read();
        }
        // AIQOR2 logs on over Fix.
        std::vector<std::string> aiqor2_fix_told;
        std::string aiqor2_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqor2_fix_handler{ aiqor2_fix_told };
        std::size_t aiqor2_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqor2_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqor2_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqor2_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQOR2", "IEXG" }, aiqor2_fix_to, aiqor2_fix_handler);
        aiqor2_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqor2_fix_pending.append(b, n); });
        auto aiqor2_fix_read = [&] { while (!aiqor2_fix_pending.empty()) { std::string got; got.swap(aiqor2_fix_pending); aiqor2_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqor2_fix_session.login(30, sim::clock::now_nanos());
        aiqor2_fix_read();
        BOOST_REQUIRE(aiqor2_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQOR2 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqor2_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqor2_fix_session.message("D", body, sim::clock::now_nanos());
            aiqor2_fix_read();
        }

        // Every ExecutionReport AIQOR1 was told on Fix, in the order said.
        aiqor1_fix_read();
        auto aiqor1_fix_executionreport = said(aiqor1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqor1_fix_executionreport.size(), 1u);
        {
            const std::string& m = aiqor1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        // Every ExecutionReport AIQOR2 was told on Fix, in the order said.
        aiqor2_fix_read();
        auto aiqor2_fix_executionreport = said(aiqor2_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqor2_fix_executionreport.size(), 2u);
        {
            const std::string& m = aiqor2_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqor2_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "SelfTradePrevention"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'SelfTradePrevention'");
        }
    });
}

// transform fix_new_order: MpidLevelLetsTwoMpidsOfOneMemberTrade
// Says (transform fix_new_order): "Users have the choice of setting AIQ on a Member Affiliate, User or MPID basis"
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderMpidLevelLetsTwoMpidsOfOneMemberTrade) {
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
        // AIQMP1 logs on over Fix.
        std::vector<std::string> aiqmp1_fix_told;
        std::string aiqmp1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqmp1_fix_handler{ aiqmp1_fix_told };
        std::size_t aiqmp1_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqmp1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqmp1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqmp1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQMP1", "IEXG" }, aiqmp1_fix_to, aiqmp1_fix_handler);
        aiqmp1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqmp1_fix_pending.append(b, n); });
        auto aiqmp1_fix_read = [&] { while (!aiqmp1_fix_pending.empty()) { std::string got; got.swap(aiqmp1_fix_pending); aiqmp1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqmp1_fix_session.login(30, sim::clock::now_nanos());
        aiqmp1_fix_read();
        BOOST_REQUIRE(aiqmp1_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQMP1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqmp1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqmp1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqmp1_fix_read();
        }
        // AIQMP2 logs on over Fix.
        std::vector<std::string> aiqmp2_fix_told;
        std::string aiqmp2_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqmp2_fix_handler{ aiqmp2_fix_told };
        std::size_t aiqmp2_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqmp2_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqmp2_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqmp2_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQMP2", "IEXG" }, aiqmp2_fix_to, aiqmp2_fix_handler);
        aiqmp2_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqmp2_fix_pending.append(b, n); });
        auto aiqmp2_fix_read = [&] { while (!aiqmp2_fix_pending.empty()) { std::string got; got.swap(aiqmp2_fix_pending); aiqmp2_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqmp2_fix_session.login(30, sim::clock::now_nanos());
        aiqmp2_fix_read();
        BOOST_REQUIRE(aiqmp2_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQMP2 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqmp2_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqmp2_fix_session.message("D", body, sim::clock::now_nanos());
            aiqmp2_fix_read();
        }

        // Every ExecutionReport AIQMP1 was told on Fix, in the order said.
        aiqmp1_fix_read();
        auto aiqmp1_fix_executionreport = said(aiqmp1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqmp1_fix_executionreport.size(), 2u);
        {
            const std::string& m = aiqmp1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqmp1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        // Every ExecutionReport AIQMP2 was told on Fix, in the order said.
        aiqmp2_fix_read();
        auto aiqmp2_fix_executionreport = said(aiqmp2_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqmp2_fix_executionreport.size(), 2u);
        {
            const std::string& m = aiqmp2_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqmp2_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
    });
}

// transform fix_new_order: PortsSetAtTwoLevelsTrade
// Says (transform fix_new_order): "Users have the choice of setting AIQ on a Member Affiliate, User or MPID basis"
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderPortsSetAtTwoLevelsTrade) {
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
        // AIQMA1 logs on over Fix.
        std::vector<std::string> aiqma1_fix_told;
        std::string aiqma1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqma1_fix_handler{ aiqma1_fix_told };
        std::size_t aiqma1_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqma1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqma1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqma1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQMA1", "IEXG" }, aiqma1_fix_to, aiqma1_fix_handler);
        aiqma1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqma1_fix_pending.append(b, n); });
        auto aiqma1_fix_read = [&] { while (!aiqma1_fix_pending.empty()) { std::string got; got.swap(aiqma1_fix_pending); aiqma1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqma1_fix_session.login(30, sim::clock::now_nanos());
        aiqma1_fix_read();
        BOOST_REQUIRE(aiqma1_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQMA1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqma1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqma1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqma1_fix_read();
        }
        // AIQOR1 logs on over Fix.
        std::vector<std::string> aiqor1_fix_told;
        std::string aiqor1_fix_pending;   // what the venue sent, not yet read by the client
        FixTold aiqor1_fix_handler{ aiqor1_fix_told };
        std::size_t aiqor1_fix_client = 0;
        std::function<void(const char*, std::size_t)> aiqor1_fix_to = [&](const char* b, std::size_t n) { gatewaymakerbasic.on_bytes(aiqor1_fix_client, b, n); };
        fix_wire::Initiator<std::function<void(const char*, std::size_t)>, FixTold&> aiqor1_fix_session(fix_wire::InitiatorConfig{ "FIX.4.2", "AIQOR1", "IEXG" }, aiqor1_fix_to, aiqor1_fix_handler);
        aiqor1_fix_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { aiqor1_fix_pending.append(b, n); });
        auto aiqor1_fix_read = [&] { while (!aiqor1_fix_pending.empty()) { std::string got; got.swap(aiqor1_fix_pending); aiqor1_fix_session.on_bytes(got.data(), got.size(), sim::clock::now_nanos()); } };
        aiqor1_fix_session.login(30, sim::clock::now_nanos());
        aiqor1_fix_read();
        BOOST_REQUIRE(aiqor1_fix_session.in_logged_on());
        // Send NewOrderSingle as AIQOR1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqor1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqor1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqor1_fix_read();
        }

        // Every ExecutionReport AIQMA1 was told on Fix, in the order said.
        aiqma1_fix_read();
        auto aiqma1_fix_executionreport = said(aiqma1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqma1_fix_executionreport.size(), 2u);
        {
            const std::string& m = aiqma1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqma1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
        // Every ExecutionReport AIQOR1 was told on Fix, in the order said.
        aiqor1_fix_read();
        auto aiqor1_fix_executionreport = said(aiqor1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqor1_fix_executionreport.size(), 2u);
        {
            const std::string& m = aiqor1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqor1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
        }
    });
}

