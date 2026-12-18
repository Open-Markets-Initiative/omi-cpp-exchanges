// The exchange tests of AuctionPriority, MarketOrderCarry, LimitOnly, EntryClose, AuctionEligibility, PreOpenBroadcasts, ImmediateOrCancel, as NseIndia.NseFo.FuturesAndOptions.MatchingEngine.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// rule AuctionPriority: MarketOrdersMatchEachOtherBeforeLimitOrders
// Says (rule AuctionPriority): Market orders shall be given priority over limit orders.
// Says (rule AuctionPriority): a) Eligible market orders shall be matched with eligible market orders in the order of time priority at the equilibrium price.
// Says (rule AuctionPriority): c) Remaining limit orders shall be matched with limit orders in the order of price-time priority.
BOOST_AUTO_TEST_CASE(VerifyAuctionPriorityMarketOrdersMatchEachOtherBeforeLimitOrders) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6351080, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6351080));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6351080, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6351080));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 0, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 0, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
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

        // Every Cross Completed Message the engine said, in the order said.
        auto ipc_cross_completed_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
        BOOST_REQUIRE_EQUAL(ipc_cross_completed_message.size(), 6u);
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6351080LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(600LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6351080LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6351080LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
    });
}

// rule AuctionPriority: AMarketOrderTradesBeforeAnEarlierLimitOrder
// Says (rule AuctionPriority): b) Residual eligible market orders, in the order of time priority, shall be matched with limit orders in the order of price-time priority.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyAuctionPriorityAMarketOrderTradesBeforeAnEarlierLimitOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6351280, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6351280));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 0, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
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

        // Every Cross Completed Message the engine said, in the order said.
        auto ipc_cross_completed_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
        BOOST_REQUIRE_EQUAL(ipc_cross_completed_message.size(), 6u);
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
    });
}

// rule MarketOrderCarry: WhatIsLeftOfAMarketOrderRestsAtTheEquilibriumPriceBehindTheLimitOrders
// Says (rule MarketOrderCarry): "All unmatched / outstanding limit orders will be moved to the normal market retaining the original time stamp. All unmatched / outstanding market orders will be modified to assign discovered equilibrium price and moved to normal market as limit orders with such modified time stamp."
// Says (rule MarketOrderCarry): "For unmatched ATO orders which are carried forward, derived price will be assigned, response for these orders will be sent to traders as "Unsolicited" modification response."
BOOST_AUTO_TEST_CASE(VerifyMarketOrderCarryWhatIsLeftOfAMarketOrderRestsAtTheEquilibriumPriceBehindTheLimitOrders) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 0, quantity 600
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(600));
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
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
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
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Cross Completed Message the engine said, in the order said.
        auto ipc_cross_completed_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
        BOOST_REQUIRE_EQUAL(ipc_cross_completed_message.size(), 6u);
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Order Replaced Message the engine said, in the order said.
        auto ipc_order_replaced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; });
        BOOST_REQUIRE_EQUAL(ipc_order_replaced_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_replaced_message::parse(reinterpret_cast<std::byte*>(ipc_order_replaced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->replacement_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
    });
}

// rule MarketOrderCarry: WithNoEquilibriumPriceAMarketOrderIsCarriedAtTheBasePrice
// Says (rule MarketOrderCarry): "In a situation where no equilibrium price is discovered in the pre-open session, all market orders are moved to normal market at base price following price time priority."
// Judgement (rule MarketOrderCarry): An equilibrium price is discovered where the auction matched any quantity, as the Session chart judges.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyMarketOrderCarryWithNoEquilibriumPriceAMarketOrderIsCarriedAtTheBasePrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 0, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350480, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350480));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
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
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350480, quantity 450
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350480));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(450));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Cross Completed Message the engine said, in the order said.
        auto ipc_cross_completed_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
        BOOST_REQUIRE_EQUAL(ipc_cross_completed_message.size(), 6u);
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Order Replaced Message the engine said, in the order said.
        auto ipc_order_replaced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; });
        BOOST_REQUIRE_EQUAL(ipc_order_replaced_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_replaced_message::parse(reinterpret_cast<std::byte*>(ipc_order_replaced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->replacement_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350480LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
        }
    });
}

// rule MarketOrderCarry: NoOrderLeftIsCancelledBeforeTheNormalMarket
// Says (rule MarketOrderCarry): "Order modification and/or cancellation of all unmatched / outstanding orders shall not be permitted before start of normal market session."
// Says (rule EntryClose): "During order matching period order modification, order cancellation, trade modification and trade cancellation are not allowed."
// Says (rule EntryClose): "Order Entry/ Modification/Cancellation attempted during buffer period", "The markets have not been opened for trading.", 16278.
BOOST_AUTO_TEST_CASE(VerifyMarketOrderCarryNoOrderLeftIsCancelledBeforeTheNormalMarket) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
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
        const std::size_t before_6_ipc = heard.ipc.size();
        // Send Cancel Order Message on Ipc: order_id 1, token 78753
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Cancel Refused Message the engine said, in the order said.
        auto ipc_cancel_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CancelRefused; });
        BOOST_REQUIRE_EQUAL(ipc_cancel_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::cancel_refused_message::parse(reinterpret_cast<std::byte*>(ipc_cancel_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cancel_refusal_reason.get().value()), 'B');
        }
        // No Order Canceled Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size(), 0u);
    });
}

// rule LimitOnly: AMarketOrderIsRefusedAndALimitOrderTaken
// Says (rule LimitOnly): "During Order entry period when market orders are restricted, any market order placed shall be rejected by the Exchange with an appropriate error message on NEAT: "Market orders are currently not allowed""
// Says (rule LimitOnly): "Order entry, Modification and Cancellation for limit orders only"
BOOST_AUTO_TEST_CASE(VerifyLimitOnlyAMarketOrderIsRefusedAndALimitOrderTaken) {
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
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 0, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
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

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'T');
        }
        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
    });
}

// rule LimitOnly: ModifyingAnOrderToAMarketOrderIsRefused
// Says (rule LimitOnly): "Order entry, Modification and Cancellation for limit orders only"
BOOST_AUTO_TEST_CASE(VerifyLimitOnlyModifyingAnOrderToAMarketOrderIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_4_ipc = heard.ipc.size();
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 1, token 78753, side 'B', price 0, quantity 300
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'T');
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_4_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

// rule LimitOnly: AMarketOrderCollectedBeforeCannotBeCancelled
// Says (rule LimitOnly): "No modification/ cancellation allowed for market orders"
// Says (rule LimitOnly): "Modification / Cancellation of ATO orders are currently not allowed."
BOOST_AUTO_TEST_CASE(VerifyLimitOnlyAMarketOrderCollectedBeforeCannotBeCancelled) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 0, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_4_ipc = heard.ipc.size();
        // Send Cancel Order Message on Ipc: order_id 1, token 78753
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Cancel Refused Message the engine said, in the order said.
        auto ipc_cancel_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CancelRefused; });
        BOOST_REQUIRE_EQUAL(ipc_cancel_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::cancel_refused_message::parse(reinterpret_cast<std::byte*>(ipc_cancel_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cancel_refusal_reason.get().value()), 'A');
        }
        // No Order Canceled Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_4_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size(), 0u);
    });
}

// rule LimitOnly: AMarketOrderCollectedBeforeCannotBeModified
// Says (rule LimitOnly): "No modification/ cancellation allowed for market orders"
// Says (rule LimitOnly): "Modification / Cancellation of ATO orders are currently not allowed."
BOOST_AUTO_TEST_CASE(VerifyLimitOnlyAMarketOrderCollectedBeforeCannotBeModified) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 0, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_4_ipc = heard.ipc.size();
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 1, token 78753, side 'B', price 6350480, quantity 300
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350480));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 1, token 78753, side 'B', price 0, quantity 150
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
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

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'A');
        }
        // Every Cross Completed Message the engine said, in the order said.
        auto ipc_cross_completed_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
        BOOST_REQUIRE_EQUAL(ipc_cross_completed_message.size(), 6u);
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_4_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

// rule EntryClose: AnOrderIsRefusedOnceOrderEntryCloses
// Says (rule EntryClose): "(*) Order matching period will start immediately after completion of order entry period."
// Judgement (rule EntryClose): That a new order is refused from the close of order entry is the Session chart's
// Says (rule EntryClose): "Order Entry/ Modification/Cancellation attempted during buffer period", "The markets have not been opened for trading.", 16278.
// Judgement (rule EntryClose): That the order matching period, 9:10 to 9:12, and what is left of order entry once it has closed answer as the buffer period does, under 16278
BOOST_AUTO_TEST_CASE(VerifyEntryCloseAnOrderIsRefusedOnceOrderEntryCloses) {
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
        const std::size_t before_4_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'B');
        }
        // No Order Rested Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_4_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
    });
}

// rule EntryClose: AModificationIsRefusedOnceOrderEntryCloses
// Says (rule EntryClose): "Order collection period ends by system driven random closure in the last 2 minutes."
// Says (rule EntryClose): "During order matching period order modification, order cancellation, trade modification and trade cancellation are not allowed."
// Says (rule EntryClose): "Order Entry/ Modification/Cancellation attempted during buffer period", "The markets have not been opened for trading.", 16278.
// Judgement (rule EntryClose): That the order matching period, 9:10 to 9:12, and what is left of order entry once it has closed answer as the buffer period does, under 16278
BOOST_AUTO_TEST_CASE(VerifyEntryCloseAModificationIsRefusedOnceOrderEntryCloses) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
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
        const std::size_t before_5_ipc = heard.ipc.size();
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 1, token 78753, side 'B', price 6350920, quantity 300
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350920));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'M'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('M'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 1, token 78753, side 'B', price 6350920, quantity 300
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350920));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6350920, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350920));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'B');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_5_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

// rule AuctionEligibility: OrderForANextMonthContractIsRefusedWhilePreOpenCollects
// Says (rule AuctionEligibility): "Security is not eligible to trade in Preopen."
BOOST_AUTO_TEST_CASE(VerifyAuctionEligibilityOrderForANextMonthContractIsRefusedWhilePreOpenCollects) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78757, side 'B', price 6393220, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78757));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6393220));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78757, side 'B', price 6393220, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78757));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6393220));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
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
        // Send New Order Message on Ipc: order_id 3, token 78757, side 'B', price 6393220, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78757));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6393220));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78757, side 'S', price 6393220, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78757));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6393220));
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
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'Y');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'Y');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6393220LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
    });
}

// rule PreOpenBroadcasts: TheDayAnnouncesEachChangeOfThePreOpen
// Says (rule PreOpenBroadcasts): "Pre-Open session has started in F&O segment for DD MMM YYYY." "Market orders are now restricted during pre-open session" "Pre-Open session has ended in F&O segment."
// Judgement (rule PreOpenBroadcasts): Pre-Open session has ended is announced as the call auction has matched
BOOST_AUTO_TEST_CASE(VerifyPreOpenBroadcastsTheDayAnnouncesEachChangeOfThePreOpen) {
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

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 24u);
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'P');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'P');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'P');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'P');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'P');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'P');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[6].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[7].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[8].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[9].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[10].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[11].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[12].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[13].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[14].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[15].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[16].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[17].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'N');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[18].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[19].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[20].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[21].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[22].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[23].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
    });
}

// rule ImmediateOrCancel: AnIocOrderTradesWhatItCanAndTheRestIsCancelled
// Says (rule ImmediateOrCancel): "Immediate or Cancel (IOC): This term forces the order to match immediately, else be cancelled. If the order trades partially, the remaining part is cancelled."
BOOST_AUTO_TEST_CASE(VerifyImmediateOrCancelAnIocOrderTradesWhatItCanAndTheRestIsCancelled) {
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
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 450, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(450));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350840, quantity 30, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6350840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
        }
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350840LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
    });
}

// rule ImmediateOrCancel: AnIocOrderIsRefusedWhilePreOpenCollects
// Says (rule ImmediateOrCancel): "Both Limit and market order are allowed. Special term orders like Stop loss and IOC shall not be allowed."
// Judgement (rule ImmediateOrCancel): That a modification stating IOC in pre-open is refused, and under 16419, is the Session chart's
// Judgement (rule ImmediateOrCancel): An IOC market order once pre-open takes limit orders alone is refused for how long it lives rather than for its type
BOOST_AUTO_TEST_CASE(VerifyImmediateOrCancelAnIocOrderIsRefusedWhilePreOpenCollects) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_2_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6350880, quantity 300, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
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
        // Send Replace Order Message on Ipc: order_id 2, replacement_id 2, token 78753, side 'B', price 6350840, quantity 300, time_in_force 1
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350880, quantity 300, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 0, quantity 300, time_in_force 1
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(0));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 2, replacement_id 2, token 78753, side 'B', price 6350840, quantity 300, time_in_force 1
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'S', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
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

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 5u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'O');
        }
        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'B');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // Every Cross Completed Message the engine said, in the order said.
        auto ipc_cross_completed_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
        BOOST_REQUIRE_EQUAL(ipc_cross_completed_message.size(), 6u);
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78754LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78755LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78756LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78757LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78758LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->cross.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_2_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_2_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

// rule ImmediateOrCancel: OrderModifiedToImmediateIsNotLeftResting
// Says (rule ImmediateOrCancel): "Immediate or Cancel (IOC): This term forces the order to match immediately, else be cancelled.
// Judgement (rule ImmediateOrCancel): A modification stating IOC in the normal market makes the order one
BOOST_AUTO_TEST_CASE(VerifyImmediateOrCancelOrderModifiedToImmediateIsNotLeftResting) {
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
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6350880, quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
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
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 1, token 78753, side 'B', price 6350880, quantity 150, time_in_force 1
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(1));
            send(sim::IpcType::ReplaceOrder, m);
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

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
        }
    });
}

