// The exchange tests of Iex.IexEquities.Equities.Complete.Deep.Feed.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform deep_trade: IsoFillIsFlaggedAnIntermarketSweep
// Says (transform deep_trade): Trade resulted from an ISO
// Says (transform deep_trade): f=ISO (executes on IEX)
BOOST_AUTO_TEST_CASE(VerifyDeepTradeIsoFillIsFlaggedAnIntermarketSweep) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '3'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_8_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 3, symbol 'ZIEXT', side 'B', price 10000, quantity 100, time_in_force '3', instruction 'f'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('f'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->aggressor_instruction.get().value()), 'i');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->aggressor_instruction.get().value()), 'f');
        }
        // Every Trade Report Message Deep published, in the order said.
        auto deep_trade_report_message = said(heard.deep, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(deep_ns::message_type::enum_type::trade_report_message); });
        BOOST_REQUIRE_EQUAL(deep_trade_report_message.size(), 2u);
        {
            const auto* m = deep_ns::trade_report_message::parse(reinterpret_cast<std::byte*>(deep_trade_report_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_extended_hours()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_odd_lot()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = deep_ns::trade_report_message::parse(reinterpret_cast<std::byte*>(deep_trade_report_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_extended_hours()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_odd_lot()), static_cast<std::int64_t>(0LL));
        }
        // Every Trade Report Message Tops published, in the order said.
        auto tops_trade_report_message = said(heard.tops, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(tops_ns::message_type::enum_type::trade_report_message); });
        BOOST_REQUIRE_EQUAL(tops_trade_report_message.size(), 2u);
        {
            const auto* m = tops_ns::trade_report_message::parse(reinterpret_cast<std::byte*>(tops_trade_report_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = tops_ns::trade_report_message::parse(reinterpret_cast<std::byte*>(tops_trade_report_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message DeepPlus published, in the order said.
        auto deepplus_order_executed_message = said(heard.deepplus, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(deepplus_ns::message_type::enum_type::order_executed_message); });
        BOOST_REQUIRE_EQUAL(deepplus_order_executed_message.size(), 2u);
        {
            const auto* m = deepplus_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(deepplus_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = deepplus_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(deepplus_order_executed_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sale_condition_flags.has_intermarket_sweep()), static_cast<std::int64_t>(1LL));
        }
        // No Order Refused Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_8_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size(), 0u);
    });
}

// transform deep_volatility_auction_information: VolatilityAuctionInformationSaysItsCollarAndExtensions
// Says (transform deep_volatility_auction_information): A Volatility Auction's (the rule VolatilityAuction): Auction Type V, its collar and how often it has been extended
BOOST_AUTO_TEST_CASE(VerifyDeepVolatilityAuctionInformationVolatilityAuctionInformationSaysItsCollarAndExtensions) {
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
        // Send New Order Message on Ipc: timestamp 1000000000, order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1000000000, order_id 2, symbol 'ZIEXT', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2000000000, order_id 3, symbol 'ZIEXT', side 'B', price 12000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(12000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Clock Message on Ipc: timestamp 17000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(17000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: timestamp 18000000000, order_id 4, symbol 'ZIEXT', side 'B', price 15000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(18000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(15000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 18000000000, order_id 5, symbol 'ZIEXT', side 'S', price 15000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(18000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(15000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Clock Message on Ipc: timestamp 19000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(19000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send Clock Message on Ipc: timestamp 317000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(317000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Auction Information Message Deep published, in the order said.
        auto deep_auction_information_message = said(heard.deep, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(deep_ns::message_type::enum_type::auction_information_message); });
        BOOST_REQUIRE_EQUAL(deep_auction_information_message.size(), 2u);
        {
            const auto* m = deep_ns::auction_information_message::parse(reinterpret_cast<std::byte*>(deep_auction_information_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.auction_type.get().value()), 'V');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.indicative_clearing_price.get().value()), static_cast<std::int64_t>(15000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.collar_reference_price.get().value()), static_cast<std::int64_t>(12000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.lower_auction_collar.get().value()), static_cast<std::int64_t>(8000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.upper_auction_collar.get().value()), static_cast<std::int64_t>(13500LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.extension_number.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = deep_ns::auction_information_message::parse(reinterpret_cast<std::byte*>(deep_auction_information_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.auction_type.get().value()), 'V');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.indicative_clearing_price.get().value()), static_cast<std::int64_t>(15000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.collar_reference_price.get().value()), static_cast<std::int64_t>(12000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.lower_auction_collar.get().value()), static_cast<std::int64_t>(8000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.upper_auction_collar.get().value()), static_cast<std::int64_t>(15000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.extension_number.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

