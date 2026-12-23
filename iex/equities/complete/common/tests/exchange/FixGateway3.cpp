// The exchange tests of Iex.IexEquities.Equities.Complete.Fix.Gateway.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform fix_invalid_display_inst: PostOnlyIocIsRejected
// Says (transform fix_invalid_display_inst): A DisplayInst the protocol does not take with the order's other fields
BOOST_AUTO_TEST_CASE(VerifyFixInvalidDisplayInstPostOnlyIocIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.02', TimeInForce '3', DisplayInst 'P'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.02"});   // Price
            fix_put(body, 59, std::string_view{"3"});   // TimeInForce
            fix_put(body, 9140, std::string_view{"P"});   // DisplayInst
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTagCombinationForPostOnlyOrder"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTagCombinationForPostOnlyOrder'");
        }
    });
}

// transform fix_invalid_display_inst: PostOnlyMidpointPegIsRejected
// Says (transform fix_invalid_display_inst): A DisplayInst the protocol does not take with the order's other fields
BOOST_AUTO_TEST_CASE(VerifyFixInvalidDisplayInstPostOnlyMidpointPegIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType 'P', Price '1.02', TimeInForce '0', ExecInst 'M', DisplayInst 'P'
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
            fix_put(body, 9140, std::string_view{"P"});   // DisplayInst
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTagCombinationForPostOnlyOrder"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTagCombinationForPostOnlyOrder'");
        }
    });
}

// transform fix_invalid_routing_inst: TradeNowOnALimitOrderIsRejected
// Says (transform fix_invalid_routing_inst): A RoutingInst N on an order that is not a Midpoint, Offset or Market Peg
BOOST_AUTO_TEST_CASE(VerifyFixInvalidRoutingInstTradeNowOnALimitOrderIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.02', TimeInForce '0', RoutingInst 'N'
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
            fix_put(body, 9303, std::string_view{"N"});   // RoutingInst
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTradeNowInstruction"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTradeNowInstruction'");
        }
    });
}

// transform fix_invalid_extended_exec_inst: FixedPegOnAnOffsetPegIsRejected
// Says (transform fix_invalid_extended_exec_inst): An ExtendedExecInst F on an order that is not a Midpoint Peg
BOOST_AUTO_TEST_CASE(VerifyFixInvalidExtendedExecInstFixedPegOnAnOffsetPegIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType 'P', Price '1.02', TimeInForce '0', ExecInst 'o', PegDifference '-0.01', ExtendedExecInst 'F'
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
            fix_put(body, 18, std::string_view{"o"});   // ExecInst
            fix_put(body, 211, std::string_view{"-0.01"});   // PegDifference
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTagCombinationForMidpointPeg"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTagCombinationForMidpointPeg'");
        }
    });
}

// transform fix_invalid_max_floor: MaxFloorOnAMarketOrderIsRejected
// Says (transform fix_invalid_max_floor): A MaxFloor the protocol does not take with the order
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMaxFloorMaxFloorOnAMarketOrderIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '300', OrdType '1', TimeInForce '0', MaxFloor '100'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"1"});   // OrdType
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 111, std::string_view{"100"});   // MaxFloor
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "BrokerOption"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'BrokerOption'");
        }
    });
}

// transform fix_invalid_market_price: PriceOnAMarketOrderIsRejected
// Says (transform fix_invalid_market_price): A Price on a market order
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMarketPricePriceOnAMarketOrderIsRejected) {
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
        // Send NewOrderSingle as MAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '300', OrdType '1', TimeInForce '0', Price '10.00'
        {
            maker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"1"});   // OrdType
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 44, std::string_view{"10.00"});   // Price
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
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "InvalidTagCombinationForMarketOrder"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'InvalidTagCombinationForMarketOrder'");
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

// transform fix_aiq_restated_reported: DecrementLargerRestatesTheLargerOrder
// Says (transform fix_aiq_restated_reported): The larger of two orders of one AIQ group lowered by the smaller's size
BOOST_AUTO_TEST_CASE(VerifyFixAiqRestatedReportedDecrementLargerRestatesTheLargerOrder) {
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
        // Send NewOrderSingle as AIQDF1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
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
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqdf1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqdf1_fix_read();
        }
        // Send NewOrderSingle as AIQDF1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '300', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABD'
        {
            aiqdf1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABD"});   // AntiInternalizationQualifiersAIQID
            aiqdf1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqdf1_fix_read();
        }

        // Every ExecutionReport AIQDF1 was told on Fix, in the order said.
        aiqdf1_fix_read();
        auto aiqdf1_fix_executionreport = said(aiqdf1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqdf1_fix_executionreport.size(), 4u);
        {
            const std::string& m = aiqdf1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqdf1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqdf1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "SelfTradePrevention"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'SelfTradePrevention'");
        }
        {
            const std::string& m = aiqdf1_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "D"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not 'D'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 378), "4"), "ExecRestatementReason (378) is '" << fix_wire::field(m, 378) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 38), "200"), "OrderQty (38) is '" << fix_wire::field(m, 38) << "', not '200'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "200"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '200'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
        }
    });
}

// transform fix_aiq_restated: DecrementLargerRestatementCarriesNoAiqFieldsUnlessOptedIn
// Says (transform fix_aiq_restated): A port that did not opt in to "Report AIQ Fields" hears the restatement with LastPx and LastShares 0
BOOST_AUTO_TEST_CASE(VerifyFixAiqRestatedDecrementLargerRestatementCarriesNoAiqFieldsUnlessOptedIn) {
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
        // Send NewOrderSingle as AIQMA1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '300', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABD'
        {
            aiqma1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"300"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABD"});   // AntiInternalizationQualifiersAIQID
            aiqma1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqma1_fix_read();
        }

        // Every ExecutionReport AIQMA1 was told on Fix, in the order said.
        aiqma1_fix_read();
        auto aiqma1_fix_executionreport = said(aiqma1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqma1_fix_executionreport.size(), 4u);
        {
            const std::string& m = aiqma1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqma1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqma1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "SelfTradePrevention"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'SelfTradePrevention'");
        }
        {
            const std::string& m = aiqma1_fix_executionreport[3];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "D"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not 'D'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 38), "200"), "OrderQty (38) is '" << fix_wire::field(m, 38) << "', not '200'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "200"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '200'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "0"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "0"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '0'");
        }
    });
}

// transform fix_aiq_canceled_reported: AiqCancelReportsWhatWouldHaveTradedToAPortOptedIn
// Says (transform fix_aiq_canceled_reported): "Report AIQ Fields", an opt-in "at firm or port level"
BOOST_AUTO_TEST_CASE(VerifyFixAiqCanceledReportedAiqCancelReportsWhatWouldHaveTradedToAPortOptedIn) {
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
        // Send NewOrderSingle as AIQDF1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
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
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqdf1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqdf1_fix_read();
        }
        // Send NewOrderSingle as AIQDF1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqdf1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqdf1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqdf1_fix_read();
        }

        // Every ExecutionReport AIQDF1 was told on Fix, in the order said.
        aiqdf1_fix_read();
        auto aiqdf1_fix_executionreport = said(aiqdf1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqdf1_fix_executionreport.size(), 3u);
        {
            const std::string& m = aiqdf1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqdf1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqdf1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "SelfTradePrevention"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'SelfTradePrevention'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "100"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '100'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "1.00"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '1.00'");
        }
    });
}

// transform fix_aiq_canceled: AiqCancelCarriesNoAiqFieldsUnlessOptedIn
// Says (transform fix_aiq_canceled): A port that did not opt in to "Report AIQ Fields" hears the AIQ cancel with LastPx and LastShares 0
BOOST_AUTO_TEST_CASE(VerifyFixAiqCanceledAiqCancelCarriesNoAiqFieldsUnlessOptedIn) {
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
        // Send NewOrderSingle as AIQMA1 on Fix: ClOrdID 'S1', Symbol 'ZIEXT', Side '2', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '0', AntiInternalizationQualifiersAIQID 'ABN'
        {
            aiqma1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"S1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"2"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"0"});   // TimeInForce
            fix_put(body, 7928, std::string_view{"ABN"});   // AntiInternalizationQualifiersAIQID
            aiqma1_fix_session.message("D", body, sim::clock::now_nanos());
            aiqma1_fix_read();
        }

        // Every ExecutionReport AIQMA1 was told on Fix, in the order said.
        aiqma1_fix_read();
        auto aiqma1_fix_executionreport = said(aiqma1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(aiqma1_fix_executionreport.size(), 3u);
        {
            const std::string& m = aiqma1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqma1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "0"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '0'");
        }
        {
            const std::string& m = aiqma1_fix_executionreport[2];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "S1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'S1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 39), "4"), "OrdStatus (39) is '" << fix_wire::field(m, 39) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "SelfTradePrevention"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'SelfTradePrevention'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 32), "0"), "LastShares (32) is '" << fix_wire::field(m, 32) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 31), "0"), "LastPx (31) is '" << fix_wire::field(m, 31) << "', not '0'");
        }
    });
}

// transform fix_unmatched_ioc: UnmatchedIocIsCanceledSayingSo
// Says (transform fix_unmatched_ioc): The description of the reject or cancel will be sent back by IEX via "Text" (tag 58).
BOOST_AUTO_TEST_CASE(VerifyFixUnmatchedIocUnmatchedIocIsCanceledSayingSo) {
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
        // Send NewOrderSingle as TAKER1 on Fix: ClOrdID 'B1', Symbol 'ZIEXT', Side '1', OrderQty '100', OrdType '2', Price '1.00', TimeInForce '3'
        {
            taker1_fix_read();
            std::string body;
            fix_put(body, 11, std::string_view{"B1"});   // ClOrdID
            fix_put(body, 55, std::string_view{"ZIEXT"});   // Symbol
            fix_put(body, 54, std::string_view{"1"});   // Side
            fix_put(body, 38, std::string_view{"100"});   // OrderQty
            fix_put(body, 40, std::string_view{"2"});   // OrdType
            fix_put(body, 44, std::string_view{"1.00"});   // Price
            fix_put(body, 59, std::string_view{"3"});   // TimeInForce
            taker1_fix_session.message("D", body, sim::clock::now_nanos());
            taker1_fix_read();
        }

        // Every ExecutionReport TAKER1 was told on Fix, in the order said.
        taker1_fix_read();
        auto taker1_fix_executionreport = said(taker1_fix_told, 0, [](const std::string& m) { return fix_wire::field(m, 35) == "8"; });
        BOOST_REQUIRE_EQUAL(taker1_fix_executionreport.size(), 2u);
        {
            const std::string& m = taker1_fix_executionreport[0];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "0"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '0'");
        }
        {
            const std::string& m = taker1_fix_executionreport[1];
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 11), "B1"), "ClOrdID (11) is '" << fix_wire::field(m, 11) << "', not 'B1'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 150), "4"), "ExecType (150) is '" << fix_wire::field(m, 150) << "', not '4'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 151), "0"), "LeavesQty (151) is '" << fix_wire::field(m, 151) << "', not '0'");
            BOOST_CHECK_MESSAGE(fix_said(fix_wire::field(m, 58), "UnmatchedIOC"), "Text (58) is '" << fix_wire::field(m, 58) << "', not 'UnmatchedIOC'");
        }
    });
}

