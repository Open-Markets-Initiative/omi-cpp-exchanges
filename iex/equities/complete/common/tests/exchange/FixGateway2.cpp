// The exchange tests of fix_invalid_min_qty_routed_r, fix_invalid_min_qty_routed_s, fix_invalid_min_qty_routed_t, fix_replace_price_removed, as Iex.IexEquities.Equities.Complete.Fix.Gateway.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform fix_invalid_min_qty_routed_r: MinQtyOnRouterOrderMarkedRIsRejected
// Says (transform fix_invalid_min_qty_routed_r): "18=r, s, t, u", r, s and t being "accepted and converted to [u]" (pp. 6, 10), so each of the four is refused
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMinQtyRoutedRMinQtyOnRouterOrderMarkedRIsRejected) {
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

// transform fix_invalid_min_qty_routed_s: MinQtyOnRouterOrderMarkedSIsRejected
// Says (transform fix_invalid_min_qty_routed_s): "18=r, s, t, u", r, s and t being "accepted and converted to [u]" (pp. 6, 10), so each of the four is refused
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMinQtyRoutedSMinQtyOnRouterOrderMarkedSIsRejected) {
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

// transform fix_invalid_min_qty_routed_t: MinQtyOnRouterOrderMarkedTIsRejected
// Says (transform fix_invalid_min_qty_routed_t): "18=r, s, t, u", r, s and t being "accepted and converted to [u]" (pp. 6, 10), so each of the four is refused
BOOST_AUTO_TEST_CASE(VerifyFixInvalidMinQtyRoutedTMinQtyOnRouterOrderMarkedTIsRejected) {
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

