// The exchange tests of Lot, MarketProtection, OrderPublication, MarketOrderBound, LimitPriceProtection, as NseIndia.NseFo.FuturesAndOptions.MatchingEngine.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// rule Lot: AQuantityOrADisclosedQuantityOffTheLotIsRefused
// Says (rule Lot): "Quantity is not equal to multiples of regular lot."
// Says (rule Lot): "Disclosed Quantity is not equal to multiples of regular lot."
// Says (rule Lot): "Quantity less than the minimum lot size."
// Says (rule Lot): "Disclose quantity less than the minimum lot size."
// Judgement (rule Lot): The lot is 30, of 25 and 30, the multiples of 5 that give a contract value of Rs. 15 to 20 lakhs
BOOST_AUTO_TEST_CASE(VerifyLotAQuantityOrADisclosedQuantityOffTheLotIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6350880, quantity 45
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(45));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 15
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(15));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350880, quantity 315
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(315));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'B', price 6350880, quantity 300, disclosed_quantity 45
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.disclosed_quantity.set(static_cast<std::remove_cvref_t<decltype(m.disclosed_quantity.get().value())>>(45));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'B', price 6350880, quantity 300, disclosed_quantity 15
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.disclosed_quantity.set(static_cast<std::remove_cvref_t<decltype(m.disclosed_quantity.get().value())>>(15));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, token 78753, side 'B', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 6, replacement_id 6, token 78753, side 'B', price 6350880, quantity 285
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(285));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send New Order Message on Ipc: order_id 7, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(7));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 6u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'M');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'U');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'M');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'E');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'F');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'M');
        }
        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(7LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
    });
}

// rule MarketProtection: AMarketOrderIsRefusedUntilTheContractHasTraded
// Says (rule MarketProtection): "'Market' price orders shall not be allowed in a contract which has not traded for the day i.e. LTP is not available for the day."
BOOST_AUTO_TEST_CASE(VerifyMarketProtectionAMarketOrderIsRefusedUntilTheContractHasTraded) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 0, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350480, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350480));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 2, replacement_id 2, token 78753, side 'B', price 0, quantity 30
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'S', price 6350900, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350900));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_12_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 6, token 78753, side 'B', price 0, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'N');
        }
        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350480LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350900LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350900LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_12_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

// rule OrderPublication: LimitOrderIsPublishedAsItArrivesThoughItTradesAtOnce
// Says (rule OrderPublication): "All new order requests will be sent, including the active orders."
BOOST_AUTO_TEST_CASE(VerifyOrderPublicationLimitOrderIsPublishedAsItArrivesThoughItTradesAtOnce) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 450
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(450));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350880, quantity 240, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(240));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Published Message the engine said, in the order said.
        auto ipc_order_published_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderPublished; });
        BOOST_REQUIRE_EQUAL(ipc_order_published_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(450LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(240LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'N');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(90LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->display.get().value()), 'Y');
        }
    });
}

// rule OrderPublication: BuyAndSellOrderOfATradeAreToldByTheSideOfItsAggressor
// Says (rule OrderPublication): the "Number for Buy-Side Order" and its Sell Order ID the "Number for Sell-Side Order"
BOOST_AUTO_TEST_CASE(VerifyOrderPublicationBuyAndSellOrderOfATradeAreToldByTheSideOfItsAggressor) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 450
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(450));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350880, quantity 240, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(240));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Published Message the engine said, in the order said.
        auto ipc_order_published_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderPublished; });
        BOOST_REQUIRE_EQUAL(ipc_order_published_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(450LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(240LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->aggressor_side.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->aggressor_side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'N');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(90LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->display.get().value()), 'Y');
        }
    });
}

// rule OrderPublication: MarketOrderIsNeverPublished
// Says (rule OrderPublication): "Yes, this scenario is possible as market orders are not being sent. In such scenario the particular Order Id should be ignored by the client application."
BOOST_AUTO_TEST_CASE(VerifyOrderPublicationMarketOrderIsNeverPublished) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350880, quantity 150
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'B', price 0, quantity 240, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(240));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Published Message the engine said, in the order said.
        auto ipc_order_published_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderPublished; });
        BOOST_REQUIRE_EQUAL(ipc_order_published_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(90LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->display.get().value()), 'N');
        }
    });
}

// rule OrderPublication: OrdersThePreOpenCollectsArePublishedOnceItHasEnded
// Says (rule OrderPublication): "Pre-open orders will not be sent out on the MTBT Feed in the Order Collection phase of Pre-open Session. The Trades occurring in the Matching Phase of the Pre-open Session will be sent out on the feed."
// Says (rule OrderPublication): "The Pending Orders which will be carried forward to the Normal Market Session will be sent out as normal orders after the Pre-open Session ends."
// Judgement (rule OrderPublication): That the orders carried are published buys and then sells, by price and then by time
BOOST_AUTO_TEST_CASE(VerifyOrderPublicationOrdersThePreOpenCollectsArePublishedOnceItHasEnded) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 0, quantity 450
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(450));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350480, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350480));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 3, replacement_id 3, token 78753, side 'B', price 6350080, quantity 300
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350080));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'S', price 6351280, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6351280));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Cancel Order Message on Ipc: order_id 5, token 78753
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            send(sim::IpcType::CancelOrder, m);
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Cancel Order Message on Ipc: order_id 3, token 78753
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->display.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->display.get().value()), 'Y');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // Every Order Published Message the engine said, in the order said.
        auto ipc_order_published_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderPublished; });
        BOOST_REQUIRE_EQUAL(ipc_order_published_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350080LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
    });
}

// rule OrderPublication: StopLossOrderIsPublishedOnlyAsItIsReleased
// Says (rule StopLoss): "Currently Stop Loss Orders are not sent to clients."
// Says (rule OrderPublication): "All new order requests will be sent, including the active orders."
BOOST_AUTO_TEST_CASE(VerifyOrderPublicationStopLossOrderIsPublishedOnlyAsItIsReleased) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6351280, quantity 150, trigger_price 6351080
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6351280));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(6351080));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6351080, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6351080));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6351080, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6351080));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Published Message the engine said, in the order said.
        auto ipc_order_published_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderPublished; });
        BOOST_REQUIRE_EQUAL(ipc_order_published_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6351080LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6351080LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6351280LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
        }
    });
}

// rule MarketOrderBound: MarketOrderTradesOnlyUpToItsBoundAndWhatIsLeftIsCancelled
// Says (rule MarketOrderBound): Market Orders shall be allowed to be traded only up to the Mark-up/down of X% above/below LTP
// Says (rule MarketOrderBound): Shall be cancelled automatically, if counter orders are outstanding beyond mark-up/down price on opposite side of book
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyMarketOrderBoundMarketOrderTradesOnlyUpToItsBoundAndWhatIsLeftIsCancelled) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6414000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6414000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6414400, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6414400));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'B', price 0, quantity 90
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(90));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, token 78753, side 'B', price 6414400, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6414400));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6414000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6414400LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->open_quantity.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->elimination_reason.get().value()), 'B');
        }
    });
}

// rule MarketOrderBound: DayMarketOrderRestsAtTheBestPriceOfItsOwnSide
// Says (rule MarketOrderBound): Additionally, if the market order is placed with day condition
// Says (rule MarketOrderBound): Shall be passivated at best price at same side, based on price time priority, if no counter orders are outstanding beyond mark-up/down price on opposite side of book
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyMarketOrderBoundDayMarketOrderRestsAtTheBestPriceOfItsOwnSide) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_11_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'B', price 0, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, token 78753, side 'S', price 6350840, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 4u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350840LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350840LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Replaced Message the engine said, in the order said.
        auto ipc_order_replaced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; });
        BOOST_REQUIRE_EQUAL(ipc_order_replaced_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_replaced_message::parse(reinterpret_cast<std::byte*>(ipc_order_replaced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350840LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->open_quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Published Message the engine said, in the order said.
        auto ipc_order_published_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderPublished; });
        BOOST_REQUIRE_EQUAL(ipc_order_published_message.size(), 6u);
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350840LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350840LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::order_published_message::parse(reinterpret_cast<std::byte*>(ipc_order_published_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350840LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(60LL));
        }
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_11_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

// rule MarketOrderBound: DayMarketOrderRestsAtTheLastTradedPriceWhereNothingElseRests
// Says (rule MarketOrderBound): Additionally, if the market order is placed with day condition
// Says (rule MarketOrderBound): Shall be passivated at LTP of the day (trade price of last trade of the day), if no orders are outstanding on both the side of book
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyMarketOrderBoundDayMarketOrderRestsAtTheLastTradedPriceWhereNothingElseRests) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_9_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 0, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Replaced Message the engine said, in the order said.
        auto ipc_order_replaced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; });
        BOOST_REQUIRE_EQUAL(ipc_order_replaced_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_replaced_message::parse(reinterpret_cast<std::byte*>(ipc_order_replaced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->open_quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_9_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

// rule MarketOrderBound: ImmediateMarketOrderNeverRests
// Says (rule MarketOrderBound): Additionally, if the market order is placed with day condition
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyMarketOrderBoundImmediateMarketOrderNeverRests) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_9_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 0, quantity 30, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->open_quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->elimination_reason.get().value()), 'N');
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_9_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

// rule MarketOrderBound: StopLossMarketOrderIsBoundToTheLastTradeAsItIsReleased
// Says (rule MarketOrderBound): shall be determined based on LTP of the contract when SL order gets triggered.
// Says (rule MarketOrderBound): Shall be cancelled automatically, if counter orders are outstanding beyond mark-up/down price on opposite side of book
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyMarketOrderBoundStopLossMarketOrderIsBoundToTheLastTradeAsItIsReleased) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 0, quantity 30, trigger_price 6410000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(6410000));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6474120, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6474120));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'S', price 6410000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6410000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, token 78753, side 'B', price 6410000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6410000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6410000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Triggered Message the engine said, in the order said.
        auto ipc_order_triggered_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderTriggered; });
        BOOST_REQUIRE_EQUAL(ipc_order_triggered_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_triggered_message::parse(reinterpret_cast<std::byte*>(ipc_order_triggered_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->open_quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->elimination_reason.get().value()), 'B');
        }
    });
}

// rule LimitPriceProtection: OrderPricedBeyondTheProtectionRangeIsRefused
// Says (rule LimitPriceProtection): Any incoming Limit order placed beyond LPP range shall automatically be rejected by the Exchange
// Says (rule LimitPriceProtection): The LPP validation shall also be applicable for the order modification requests.
// Says (rule LimitPriceProtection): reference price shall be base price of the contract.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyLimitPriceProtectionOrderPricedBeyondTheProtectionRangeIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6223860, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6223860));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6477900, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477900));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6000000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6600000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6600000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_12_ipc = heard.ipc.size();
        // Send Replace Order Message on Ipc: order_id 3, replacement_id 3, token 78753, side 'B', price 6477900, quantity 30
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477900));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'B', price 6477880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, token 78753, side 'S', price 6223880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6223880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'X');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'X');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'X');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6477880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_12_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

// rule LimitPriceProtection: ReferencePriceIsTheAverageOfEachThirtySecondsTrades
// Says (rule LimitPriceProtection): it shall be the simple average of trade prices of that contract in the last 30 seconds.
// Says (rule LimitPriceProtection): shall continue to remain in the order book even if the LPP range has moved
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyLimitPriceProtectionReferencePriceIsTheAverageOfEachThirtySecondsTrades) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: timestamp 1000000000, phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 1, token 78753, side 'S', price 6350000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 2, token 78753, side 'B', price 6350000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 3, token 78753, side 'S', price 6360000, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6360000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 4, token 78753, side 'B', price 6360000, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6360000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 30000000000, order_id 5, token 78753, side 'B', price 6482100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(30000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6482100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 31000000000, order_id 6, token 78753, side 'B', price 6482120, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(31000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6482120));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 31000000000, order_id 7, token 78753, side 'B', price 6482100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(31000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(7));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6482100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 95000000000, order_id 8, token 78753, side 'B', price 6482100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(95000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(8));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6482100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 95000000000, order_id 9, token 78753, side 'S', price 6482100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(95000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(9));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6482100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6360000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(60LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(9LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(7LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6482100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'X');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'X');
        }
    });
}

// rule LimitPriceProtection: ReferencePriceIsTheBasePriceAgainAfterFifteenMinutesWithoutATrade
// Says (rule LimitPriceProtection): in case contract remains untraded for continuous 15 mins from last reference price update event
// Says (rule LimitPriceProtection): reference price shall be base price of the contract.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyLimitPriceProtectionReferencePriceIsTheBasePriceAgainAfterFifteenMinutesWithoutATrade) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: timestamp 1000000000, phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1000000000));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 1, token 78753, side 'S', price 6355000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6355000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 2, token 78753, side 'B', price 6355000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6355000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 930000000000, order_id 3, token 78753, side 'B', price 6482100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(930000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6482100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 931000000000, order_id 4, token 78753, side 'B', price 6482100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(931000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6482100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 931000000000, order_id 5, token 78753, side 'S', price 6482100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(931000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6482100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6355000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6482100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'X');
        }
    });
}

// rule LimitPriceProtection: StopReleasedBeyondTheProtectionRangeIsCancelled
// Says (rule LimitPriceProtection): For the SL-Limit orders, aforesaid validation shall be applicable post trigger of the order while releasing in the RL book, considering prevailing LPP limits.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyLimitPriceProtectionStopReleasedBeyondTheProtectionRangeIsCancelled) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6480000, quantity 30, trigger_price 6470000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6480000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(6470000));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6470000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6470000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_8_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6470000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6470000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6470000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Triggered Message the engine said, in the order said.
        auto ipc_order_triggered_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderTriggered; });
        BOOST_REQUIRE_EQUAL(ipc_order_triggered_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_triggered_message::parse(reinterpret_cast<std::byte*>(ipc_order_triggered_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->open_quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->elimination_reason.get().value()), 'P');
        }
        // No Order Refused Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_8_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; }).size(), 0u);
    });
}

// rule LimitPriceProtection: ProtectionRangeIsByTheKindOfContractAndItsPrice
// Says (rule LimitPriceProtection): Any incoming Limit order placed beyond LPP range shall automatically be rejected by the Exchange
// Says (rule LimitPriceProtection): Its table, by the reference price: FUTIDX up to 10000, Rs 200, and above, 2%; FUTSTK up to 50, Rs 1.5, and above, 3%.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
// Written for Instrument/Symbol MARUTI26DEC, as the venue declares it.
// Written for Instrument/Reference 1362600, as the venue declares it.
// Written for Instrument/Symbol SUZLON26DEC, as the venue declares it.
// Written for Instrument/Reference 3396, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyLimitPriceProtectionProtectionRangeIsByTheKindOfContractAndItsPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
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
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78755, side 'B', price 1403500, quantity 50
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78755));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1403500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78755, side 'B', price 1403400, quantity 50
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78755));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1403400));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78755, side 'S', price 1403400, quantity 50
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78755));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1403400));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78756, side 'B', price 3547, quantity 19050
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78756));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(3547));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(19050));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78756, side 'B', price 3546, quantity 19050
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78756));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(3546));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(19050));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, token 78756, side 'S', price 3546, quantity 19050
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78756));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(3546));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(19050));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'X');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'X');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1403400LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(6LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(3546LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(19050LL));
        }
    });
}

