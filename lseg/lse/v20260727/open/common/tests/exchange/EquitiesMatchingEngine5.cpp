// The exchange tests of Lseg.Lse.Equities.MatchingEngine.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// rule MarketOrderSweep: MarketOrderTradesThroughThePricesAndItsRestExpires
// Says (rule MarketOrderSweep): "An order that will execute at the best available prices until it is fully filled. Any remainder will be expired."
BOOST_AUTO_TEST_CASE(VerifyMarketOrderSweepMarketOrderTradesThroughThePricesAndItsRestExpires) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'S', price 1005000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1005000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'B', order_type 'M', quantity 250
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(250));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1005000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
        }
    });
}

// rule MarketOrderSweep: MarketOrderMeetingNothingExpiresAndDoesNotRest
// Says (rule MarketOrderSweep): "Market Orders cannot persist on the order book during the regular scheduled trading session"
BOOST_AUTO_TEST_CASE(VerifyMarketOrderSweepMarketOrderMeetingNothingExpiresAndDoesNotRest) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_4_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_4_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule AuctionMarketOrders: MarketOrderHasPriorityOverAnyPriceInAnAuction
// Says (rule AuctionMarketOrders): "A Market Order is un-priced, and therefore not price forming, but has price priority over all priced orders."
BOOST_AUTO_TEST_CASE(VerifyAuctionMarketOrdersMarketOrderHasPriorityOverAnyPriceInAnAuction) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1020000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1020000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'B', order_type 'M', quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
    });
}

// rule AuctionMarketOrders: AuctionOfMarketOrdersAloneExecutesNothing
// Says (rule AuctionMarketOrders): "Where there are only Market Orders present on the book at an auction uncrossing, then no execution will occur, and any Market Orders will be expired following the end of the auction process."
BOOST_AUTO_TEST_CASE(VerifyAuctionMarketOrdersAuctionOfMarketOrdersAloneExecutesNothing) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', order_type 'M', quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_8_ipc = heard.ipc.size();
        // Send Clock Message on Ipc: timestamp 1791356551000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356551000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 13u);
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[6].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[7].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[8].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[9].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[10].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'I');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[11].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[12].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_8_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule AuctionMarketOrders: MarketOrderTradesAtTheClosingPriceInTheCrossing
// Says (rule AuctionMarketOrders): "During the CPX period, Market Orders and orders priced at the closing auction price are accepted."
BOOST_AUTO_TEST_CASE(VerifyAuctionMarketOrdersMarketOrderTradesAtTheClosingPriceInTheCrossing) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'B', order_type 'M', quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 4, side 'B', order_type 'M', quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 4, replacement_id 4, instrument_id 4, side 'B', order_type 'M', quantity 150
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, instrument_id 4, side 'S', price 1000000000, quantity 150
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
        }
    });
}

// rule AuctionMarketOrders: MarketOrderLoweredInTheCrossingKeepsItsPlace
// Says (rule AuctionMarketOrders): "During the CPX period, Market Orders and orders priced at the closing auction price are accepted."
// Does (rule AuctionMarketOrders): one only lowered keeps its place there
BOOST_AUTO_TEST_CASE(VerifyAuctionMarketOrdersMarketOrderLoweredInTheCrossingKeepsItsPlace) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'B', order_type 'M', quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 4, side 'B', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 3, replacement_id 3, instrument_id 4, side 'B', order_type 'M', quantity 50
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, instrument_id 4, side 'S', price 1000000000, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
        }
    });
}

// rule MarketOrderImbalance: MarketOrderLeftByAnAuctionExtendsItAndThenIsDeleted
// Says (rule MarketOrderImbalance): "A Market Order extension is triggered when at the end of the call period (or any preceding auction extension period) the indicative auction match price would result in Market Orders (un-priced) remaining unexecuted on the order book."
BOOST_AUTO_TEST_CASE(VerifyMarketOrderImbalanceMarketOrderLeftByAnAuctionExtendsItAndThenIsDeleted) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 300
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(300));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356551000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356551000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 7u);
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'H');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[6].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(200LL));
        }
    });
}

// rule MarketOrderImbalance: MarketOrderExtensionLetsItsOrdersBeMet
// Says (rule MarketOrderImbalance): "A Market Order extension is triggered when at the end of the call period (or any preceding auction extension period) the indicative auction match price would result in Market Orders (un-priced) remaining unexecuted on the order book."
BOOST_AUTO_TEST_CASE(VerifyMarketOrderImbalanceMarketOrderExtensionLetsItsOrdersBeMet) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356551000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356551000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 13u);
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[6].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[7].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[8].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[9].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[10].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'I');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[11].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[12].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'U');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
    });
}

// rule MarketOrderImbalance: AuctionMayBeExtendedForItsMarketOrdersAndThenForItsPrice
// Says (rule MarketOrderImbalance): "A Market Order extension is triggered when at the end of the call period (or any preceding auction extension period) the indicative auction match price would result in Market Orders (un-priced) remaining unexecuted on the order book."
BOOST_AUTO_TEST_CASE(VerifyMarketOrderImbalanceAuctionMayBeExtendedForItsMarketOrdersAndThenForItsPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1050000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1050000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356551000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356551000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356882000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356882000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 14u);
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[6].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[7].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[8].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[9].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[10].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'I');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[11].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[12].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'G');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[13].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'U');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1050000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform gtp_opening_extended: ExtendedOpeningCallSaysItsNewEndTime
// Says (transform gtp_opening_extended): status the call already has, its Session Change Reason 4
BOOST_AUTO_TEST_CASE(VerifyGtpOpeningExtendedExtendedOpeningCallSaysItsNewEndTime) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1060000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1060000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1060000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1060000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356731000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356731000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Instrument Status Message Gtp published, in the order said.
        auto gtp_instrument_status_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::instrument_status_message); });
        BOOST_REQUIRE_EQUAL(gtp_instrument_status_message.size(), 7u);
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.new_end_time.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.new_end_time.get_trimmed().value(), std::string_view("080500"));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform gtp_opening_extended: ExtendedOpeningCallIsAnInstrumentStatusPriceOutsideRange
// Says (transform gtp_opening_extended): status the call already has, its Session Change Reason 4
BOOST_AUTO_TEST_CASE(VerifyGtpOpeningExtendedExtendedOpeningCallIsAnInstrumentStatusPriceOutsideRange) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1060000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1060000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1060000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1060000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356731000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356731000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Instrument Status Message Gtp published, in the order said.
        auto gtp_instrument_status_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::instrument_status_message); });
        BOOST_REQUIRE_EQUAL(gtp_instrument_status_message.size(), 7u);
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(4LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform gtp_opening_extended_for_market_orders: CallExtendedForMarketOrdersSaysItsNewEndTime
// Says (transform gtp_opening_extended_for_market_orders): Change Reason 3, "Market Order Imbalance"
BOOST_AUTO_TEST_CASE(VerifyGtpOpeningExtendedForMarketOrdersCallExtendedForMarketOrdersSaysItsNewEndTime) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356551000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356551000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Instrument Status Message Gtp published, in the order said.
        auto gtp_instrument_status_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::instrument_status_message); });
        BOOST_REQUIRE_EQUAL(gtp_instrument_status_message.size(), 7u);
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->fields.new_end_time.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.new_end_time.get_trimmed().value(), std::string_view("080200"));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform gtp_opening_extended_for_market_orders: CallExtendedForMarketOrdersIsAnInstrumentStatusMarketOrderImbalance
// Says (transform gtp_opening_extended_for_market_orders): Change Reason 3, "Market Order Imbalance"
BOOST_AUTO_TEST_CASE(VerifyGtpOpeningExtendedForMarketOrdersCallExtendedForMarketOrdersIsAnInstrumentStatusMarketOrderImbalance) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356551000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356551000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Instrument Status Message Gtp published, in the order said.
        auto gtp_instrument_status_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::instrument_status_message); });
        BOOST_REQUIRE_EQUAL(gtp_instrument_status_message.size(), 7u);
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(3LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform gtp_closing_extended_for_market_orders: ClosingCallExtendedForMarketOrdersSaysItsNewEndTime
// Says (transform gtp_closing_extended_for_market_orders): its Session Change Reason 3, Market Order Imbalance
BOOST_AUTO_TEST_CASE(VerifyGtpClosingExtendedForMarketOrdersClosingCallExtendedForMarketOrdersSaysItsNewEndTime) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356551000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356551000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Instrument Status Message Gtp published, in the order said.
        auto gtp_instrument_status_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::instrument_status_message); });
        BOOST_REQUIRE_EQUAL(gtp_instrument_status_message.size(), 13u);
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[7].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[8].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[9].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'b');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[10].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->fields.new_end_time.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.new_end_time.get_trimmed().value(), std::string_view("080200"));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[11].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'b');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[12].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'u');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform gtp_closing_extended_for_market_orders: ClosingCallExtendedForMarketOrdersIsAnInstrumentStatusMarketOrderImbalance
// Says (transform gtp_closing_extended_for_market_orders): its Session Change Reason 3, Market Order Imbalance
BOOST_AUTO_TEST_CASE(VerifyGtpClosingExtendedForMarketOrdersClosingCallExtendedForMarketOrdersIsAnInstrumentStatusMarketOrderImbalance) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356551000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356551000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Instrument Status Message Gtp published, in the order said.
        auto gtp_instrument_status_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::instrument_status_message); });
        BOOST_REQUIRE_EQUAL(gtp_instrument_status_message.size(), 13u);
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[7].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[8].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[9].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'b');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[10].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(3LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[11].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'b');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[12].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'u');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

