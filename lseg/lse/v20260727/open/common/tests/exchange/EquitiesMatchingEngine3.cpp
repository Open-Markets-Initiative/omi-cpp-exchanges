// The exchange tests of Lseg.Lse.Equities.MatchingEngine.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// rule FillOrKill: FillOrKillThatCannotFillExpiresWhole
// Says (rule FillOrKill): "Fill or Kill. Executed in full on entry or immediately expired."
BOOST_AUTO_TEST_CASE(VerifyFillOrKillFillOrKillThatCannotFillExpiresWhole) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_4_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'B', price 1000000000, quantity 150, time_in_force 4
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(4));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(150LL));
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_4_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule FillOrKill: FillOrKillThatCanFillTradesInFull
// Says (rule FillOrKill): "Fill or Kill. Executed in full on entry or immediately expired."
BOOST_AUTO_TEST_CASE(VerifyFillOrKillFillOrKillThatCanFillTradesInFull) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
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
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'B', price 1000000000, quantity 150, time_in_force 4
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(4));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
    });
}

// rule FillOrKill: FillOrKillInTheCrossingTradesInFullOrNotAtAll
// Says (rule FillOrKill): "Fill or Kill. Executed in full on entry or immediately expired."
BOOST_AUTO_TEST_CASE(VerifyFillOrKillFillOrKillInTheCrossingTradesInFullOrNotAtAll) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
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
        // Send New Order Message on Ipc: order_id 3, instrument_id 1, side 'S', price 99800000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 1, side 'B', price 99800000000, quantity 100, time_in_force 4
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(4));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, instrument_id 1, side 'B', price 99800000000, quantity 40, time_in_force 4
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(4));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'X');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule UntilUncross: AtTheOpeningOrderLeftByTheOpeningAuctionExpires
// Says (rule UntilUncross): Participates in the opening auction with any remaining volume expired after uncrossing
BOOST_AUTO_TEST_CASE(VerifyUntilUncrossAtTheOpeningOrderLeftByTheOpeningAuctionExpires) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1000000000, quantity 100, time_in_force 5
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(5));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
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

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(60LL));
        }
    });
}

// rule UntilUncross: AtTheOpeningOrderIsRefusedOnceTheOpeningHasPassed
// Says (rule UntilUncross): Order rejected if an instrument does not have a scheduled opening auction or uncrossing has passed that day
BOOST_AUTO_TEST_CASE(VerifyUntilUncrossAtTheOpeningOrderIsRefusedOnceTheOpeningHasPassed) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1000000000, quantity 100, time_in_force 5
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(5));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'O');
        }
    });
}

// rule Expiring: GoodTillTimeOrderExpiresAtItsTime
// Says (rule Expiring): GTT expiry times can be specified to the nearest second
BOOST_AUTO_TEST_CASE(VerifyExpiringGoodTillTimeOrderExpiresAtItsTime) {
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
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1000000000, quantity 100, time_in_force 8, expire_time 1791356460000000000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(8));
            m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(1791356460000000000));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356430000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356430000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356461000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356461000000000));
            send(sim::IpcType::Clock, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(40LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(60LL));
        }
    });
}

// rule Expiring: GoodTillTimeOrderWaitsForTheUncross
// Says (rule Expiring): will not be expired until after uncrossing has completed
BOOST_AUTO_TEST_CASE(VerifyExpiringGoodTillTimeOrderWaitsForTheUncross) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1000000000, quantity 100, time_in_force 8, expire_time 1791356430000000000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(8));
            m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(1791356430000000000));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Clock Message on Ipc: timestamp 1791356460000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356460000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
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

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(60LL));
        }
    });
}

// rule Expiring: GoodTillTimeOrderWhoseTimeHasComeIsRefused
// Says (rule Expiring): "Invalid expire time (elapsed)"
BOOST_AUTO_TEST_CASE(VerifyExpiringGoodTillTimeOrderWhoseTimeHasComeIsRefused) {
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
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1000000000, quantity 100, time_in_force 8, expire_time 1791356399000000000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(8));
            m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(1791356399000000000));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'E');
        }
    });
}

// rule Expiring: GoodTillTimeOrderForAnotherDayIsRefused
// Says (rule Expiring): "Invalid expire time (time is for a future date)"
BOOST_AUTO_TEST_CASE(VerifyExpiringGoodTillTimeOrderForAnotherDayIsRefused) {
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
        // Send Clock Message on Ipc: timestamp 1791356400000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356400000000000));
            send(sim::IpcType::Clock, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1000000000, quantity 100, time_in_force 8, expire_time 1791442800000000000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(8));
            m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(1791442800000000000));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'O');
        }
    });
}

// rule ClosingPriceCrossing: SecurityWhoseClosingAuctionExecutesNothingGoesStraightToPostClose
// Says (rule ClosingPriceCrossing): "If there is no closing auction execution due to an uncrossed book"
BOOST_AUTO_TEST_CASE(VerifyClosingPriceCrossingSecurityWhoseClosingAuctionExecutesNothingGoesStraightToPostClose) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99840000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99840000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'B', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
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
        // Send New Order Message on Ipc: order_id 5, instrument_id 1, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 12u);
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
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'U');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[11].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
    });
}

// rule ClosingPriceCrossing: ExtendedClosingCallThatFormsNoPriceGoesStraightToPostClose
// Says (rule ClosingPriceCrossing): "If there is no closing auction execution due to an uncrossed book"
BOOST_AUTO_TEST_CASE(VerifyClosingPriceCrossingExtendedClosingCallThatFormsNoPriceGoesStraightToPostClose) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', price 1050000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1050000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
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
        // Send Cancel Order Message on Ipc: order_id 2, instrument_id 4
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            send(sim::IpcType::CancelOrder, m);
        }
        const std::size_t before_9_ipc = heard.ipc.size();
        // Send Clock Message on Ipc: timestamp 1791356731000000000
        {
            sim::ipc_ns::clock_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1791356731000000000));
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
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'G');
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
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_9_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule ClosingPriceCrossing: OrderAtTheClosingPriceTradesInTheCrossing
// Says (rule ClosingPriceCrossing): "executions can only be executed at the closing auction price"
BOOST_AUTO_TEST_CASE(VerifyClosingPriceCrossingOrderAtTheClosingPriceTradesInTheCrossing) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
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
        // Send New Order Message on Ipc: order_id 3, instrument_id 1, side 'S', price 99800000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 1, side 'B', price 99800000000, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, instrument_id 1, side 'S', price 99800000000, quantity 20
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(20));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'X');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(20LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'X');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
        }
    });
}

// rule ClosingPriceCrossing: OrderAwayFromTheClosingPriceIsRefused
// Says (rule ClosingPriceCrossing): "Orders priced at any other value will be rejected."
BOOST_AUTO_TEST_CASE(VerifyClosingPriceCrossingOrderAwayFromTheClosingPriceIsRefused) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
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
        // Send New Order Message on Ipc: order_id 3, instrument_id 1, side 'S', price 99800000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 1, side 'B', price 99840000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99840000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, instrument_id 1, side 'B', price 99760000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99760000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'C');
        }
    });
}

// rule ClosingPriceCrossing: InactiveOrderTradesOnceAmendedToTheClosingPrice
// Says (rule ClosingPriceCrossing): "Inactive orders may be made active by amending limit price to closing auction price. Any other order amendments are rejected."
// Says (rule ClosingPriceCrossing): "The other remaining orders from the closing auction that are priced worse than the closing auction price will remain inactive throughout the CPX unless amended, expired or cancelled."
BOOST_AUTO_TEST_CASE(VerifyClosingPriceCrossingInactiveOrderTradesOnceAmendedToTheClosingPrice) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 1, side 'S', price 99880000000, quantity 50
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99880000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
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
        // Send New Order Message on Ipc: order_id 4, instrument_id 1, side 'B', price 99800000000, quantity 20
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(20));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 3, replacement_id 3, instrument_id 1, side 'S', price 99840000000, quantity 50
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99840000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 3, replacement_id 3, instrument_id 1, side 'S', price 99800000000, quantity 50
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(20LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'X');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'C');
        }
    });
}

// rule ClosingPriceCrossing: ImmediateOrderIsTakenInTheCrossing
// Says (rule ClosingPriceCrossing): "executions can only be executed at the closing auction price"
BOOST_AUTO_TEST_CASE(VerifyClosingPriceCrossingImmediateOrderIsTakenInTheCrossing) {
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
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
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
        // Send New Order Message on Ipc: order_id 3, instrument_id 1, side 'S', price 99800000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 1, side 'B', price 99800000000, quantity 100, time_in_force 3
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(3));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'X');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(60LL));
        }
    });
}

