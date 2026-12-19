// The exchange tests of fix_expired, fix_canceled, fix_cancel_refused_phase, fix_order_rejected, fix_new_order, as Odx.OdxSecurityToken.SecurityToken.MatchingEngine.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform fix_expired: WhatSessionOneLeavesIsCarriedIntoSessionTwo
// Says (transform fix_expired): What Session 1's itayose leaves "is carried into Session 2 unless instructed otherwise"
BOOST_AUTO_TEST_CASE(VerifyFixExpiredWhatSessionOneLeavesIsCarriedIntoSessionTwo) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 100000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'B', price 100000, quantity 50
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook 'ST01', side 'B', price 100000, quantity 50
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_8_ipc = heard.ipc.size();
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_8_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

// transform fix_expired: SessionTwoExpiresWhatIsLeft
// Says (transform fix_expired): after Session 2's "every order not executed expires (全て失効します)"
BOOST_AUTO_TEST_CASE(VerifyFixExpiredSessionTwoExpiresWhatIsLeft) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 101000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(101000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(101000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform fix_expired: SessionOneOnlyOrderExpiresAtSessionOnesItayose
// Says (transform fix_expired): An order for Session 1 only is instructed otherwise: what Session 1's itayose leaves of it expires then, told so too.
BOOST_AUTO_TEST_CASE(VerifyFixExpiredSessionOneOnlyOrderExpiresAtSessionOnesItayose) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 101000, quantity 100, time_in_force '2'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(101000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('2'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'S', price 102000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(102000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->time_in_force.get().value()), '2');
        }
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->time_in_force.get().value()), '0');
        }
    });
}

// transform fix_canceled: CancelWhileASessionTakesOrdersIsTaken
// Says (transform fix_canceled): A cancel is taken while a session takes orders
BOOST_AUTO_TEST_CASE(VerifyFixCanceledCancelWhileASessionTakesOrdersIsTaken) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 100000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Cancel Order Message on Ipc: order_id 1
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            send(sim::IpcType::CancelOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'B', price 100000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_7_ipc = heard.ipc.size();
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_7_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// transform fix_cancel_refused_phase: CancelInTheNoCancelPeriodIsRefused
// Says (transform fix_cancel_refused_phase): 「発注済みの注文の取消し、価格変更、発注数量変更は行えないこととする」
// Says (transform fix_order_rejected): A new order is taken in a No Cancel Period: "新規発注は可能です".
BOOST_AUTO_TEST_CASE(VerifyFixCancelRefusedPhaseCancelInTheNoCancelPeriodIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 100000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_5_ipc = heard.ipc.size();
        // Send Cancel Order Message on Ipc: order_id 1
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            send(sim::IpcType::CancelOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'B', price 100000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Cancel Refused Message the engine said, in the order said.
        auto ipc_cancel_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CancelRefused; });
        BOOST_REQUIRE_EQUAL(ipc_cancel_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::cancel_refused_message::parse(reinterpret_cast<std::byte*>(ipc_cancel_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // No Order Canceled Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_5_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size(), 0u);
    });
}

// transform fix_cancel_refused_phase: CancelBetweenTheSessionsIsRefused
// Says (transform fix_cancel_refused_phase): or outside order acceptance
// Judgement (transform fix_cancel_refused_phase): The order stands.
BOOST_AUTO_TEST_CASE(VerifyFixCancelRefusedPhaseCancelBetweenTheSessionsIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 101000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(101000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_6_ipc = heard.ipc.size();
        // Send Cancel Order Message on Ipc: order_id 1
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Cancel Refused Message the engine said, in the order said.
        auto ipc_cancel_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CancelRefused; });
        BOOST_REQUIRE_EQUAL(ipc_cancel_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::cancel_refused_message::parse(reinterpret_cast<std::byte*>(ipc_cancel_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Order Canceled Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; }).size(), 0u);
    });
}

// transform fix_order_rejected: OrderOutsideOrderAcceptanceIsRefused
// Says (transform fix_order_rejected): before the day, between the sessions and after Session 2 it is refused for the phase
BOOST_AUTO_TEST_CASE(VerifyFixOrderRejectedOrderOutsideOrderAcceptanceIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'B', price 100000, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'B', price 100000, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook 'ST01', side 'B', price 100000, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 4, orderbook 'ST01', side 'B', price 100000, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'E'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('E'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_11_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 5, orderbook 'ST01', side 'B', price 100000, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 5u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        // No Order Accepted Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_11_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
    });
}

// transform fix_order_rejected: PriceBeyondTheLimitsIsRefused
// Says (transform fix_order_rejected): One priced beyond the limits is rejected 16, "Price exceeds current price band"
BOOST_AUTO_TEST_CASE(VerifyFixOrderRejectedPriceBeyondTheLimitsIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'B', price 250100, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(250100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'S', price 50, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(50));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook 'ST01', side 'B', price 250000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(250000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
    });
}

// transform fix_order_rejected: PriceLimitsFollowTheBase
// Says (transform fix_order_rejected): One priced beyond the limits is rejected 16, "Price exceeds current price band"
// Says (transform itch_price_tick_size): which follows the base from day to day
BOOST_AUTO_TEST_CASE(VerifyFixOrderRejectedPriceLimitsFollowTheBase) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 101000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(101000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'B', price 101000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(101000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'E'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('E'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook 'ST01', side 'B', price 251100, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(251100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, orderbook 'ST01', side 'S', price 251000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(251000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, orderbook 'ST01', side 'B', price 251000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(251000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(101000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(251000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
    });
}

// transform fix_new_order: SessionTwoOnlyOrderIsRefusedInSessionOne
// Says (transform fix_new_order): is Session 2 only (Data File Formats 1.4, "Only session2")
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderSessionTwoOnlyOrderIsRefusedInSessionOne) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_3_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'B', price 100000, quantity 100, order_type '2', time_in_force '7'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('7'));
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        // No Order Accepted Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_3_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
    });
}

// transform fix_new_order: SessionTwoOnlyOrderCrossesAtSessionTwosItayose
// Says (transform fix_new_order): it is entered as a market or a limit order whose time in force is At the Close (7)
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderSessionTwoOnlyOrderCrossesAtSessionTwosItayose) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 100000, quantity 100, order_type '2', time_in_force '7'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('7'));
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'B', price 100000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
    });
}

// transform fix_new_order: SessionOneOnlyOrderIsRefusedInSessionTwo
// Says (transform fix_new_order): 2 (At the opening) is Session 1 only
BOOST_AUTO_TEST_CASE(VerifyFixNewOrderSessionOneOnlyOrderIsRefusedInSessionTwo) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'N'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('N'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_6_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'B', price 100000, quantity 100, time_in_force '2'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('2'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        // No Order Accepted Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; }).size(), 0u);
    });
}

