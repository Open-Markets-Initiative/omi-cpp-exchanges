// The exchange tests of StopLimitRange, SelfMatchPrevention, TradeCancellation, as NseIndia.NseFo.FuturesAndOptions.MatchingEngine.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// rule StopLimitRange: StopWhoseLimitIsFurtherFromItsTriggerThanTheRangeIsRefused
// Says (rule StopLimitRange): Incoming SL-Limit order having difference between trigger price & limit price of greater than permissible limit, shall be rejected by the Exchange.
// Says (rule StopLimitRange): The aforesaid validation shall be applicable for SL-Limit order modification request as well.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyStopLimitRangeStopWhoseLimitIsFurtherFromItsTriggerThanTheRangeIsRefused) {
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
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6487220, quantity 30, trigger_price 6360000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6487220));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(6360000));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6232780, quantity 30, trigger_price 6360000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6232780));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(6360000));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6487200, quantity 30, trigger_price 6360000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6487200));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(6360000));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_12_ipc = heard.ipc.size();
        // Send Replace Order Message on Ipc: order_id 3, replacement_id 3, token 78753, side 'B', price 6487220, quantity 30, trigger_price 6360000
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6487220));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(6360000));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'G');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'G');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'G');
        }
        // Every Order Accepted Message the engine said, in the order said.
        auto ipc_order_accepted_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
        BOOST_REQUIRE_EQUAL(ipc_order_accepted_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_accepted_message::parse(reinterpret_cast<std::byte*>(ipc_order_accepted_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_12_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

// rule SelfMatchPrevention: ArrivingOrderOfOnePanIsCancelledWithItsBitSet
// Says (rule SelfMatchPrevention): then the active or passive order (full or partial as the case may be) as per the option set in order entry shall be cancelled by the Exchange
// Says (rule SelfMatchPrevention): Cancel active order resulting in self trade
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifySelfMatchPreventionArrivingOrderOfOnePanIsCancelledWithItsBitSet) {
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
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30, owner_group 7, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(7));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6350880, quantity 30, owner_group 5, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350880, quantity 60, owner_group 5, self_match_action 'W'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('W'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'B', price 6350880, quantity 30, owner_group 7, self_match_action 'W'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(7));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('W'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->prevented.get().value()), 'Y');
        }
    });
}

// rule SelfMatchPrevention: RestingOrderOfOnePanIsCancelledWithTheArrivingOnesBitClear
// Says (rule SelfMatchPrevention): Cancel order resulting in self trade as per default action by the exchange
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifySelfMatchPreventionRestingOrderOfOnePanIsCancelledWithTheArrivingOnesBitClear) {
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
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30, owner_group 5, self_match_action 'W'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('W'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6350880, quantity 30, owner_group 7, self_match_action 'W'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(7));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('W'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350880, quantity 30, owner_group 5, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->prevented.get().value()), 'Y');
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
    });
}

// rule SelfMatchPrevention: OrderOfOnePanArrivingAsPreOpenCollectsIsCancelledWhateverItsBit
// Says (rule SelfMatchPrevention): the active order shall be cancelled by default irrespective of option set in the active order
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifySelfMatchPreventionOrderOfOnePanArrivingAsPreOpenCollectsIsCancelledWhateverItsBit) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'B', price 6350880, quantity 30, owner_group 5, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6350880, quantity 30, owner_group 5, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'S', price 6350980, quantity 30, owner_group 5, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350980));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6350880, quantity 30, owner_group 7, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(7));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 3, replacement_id 3, token 78753, side 'S', price 6350880, quantity 30, owner_group 5, self_match_action 'O'
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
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

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->prevented.get().value()), 'Y');
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'J');
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
    });
}

// rule SelfMatchPrevention: StopIsHeldToTheBitItWasEnteredWithAsItIsReleased
// Says (rule SelfMatchPrevention): In case of triggered stop loss order, bit selected during order entry will be considered
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifySelfMatchPreventionStopIsHeldToTheBitItWasEnteredWithAsItIsReleased) {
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
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 30, owner_group 1, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(1));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 30, owner_group 2, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(2));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350980, quantity 30, trigger_price 6350920, owner_group 5, self_match_action 'W'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350980));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(6350920));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('W'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, token 78753, side 'S', price 6350980, quantity 30, owner_group 5, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350980));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(5));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, token 78753, side 'S', price 6350920, quantity 30, owner_group 1, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350920));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(1));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, token 78753, side 'B', price 6350920, quantity 30, owner_group 2, self_match_action 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350920));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.owner_group.set(static_cast<std::remove_cvref_t<decltype(m.owner_group.get().value())>>(2));
            m.self_match_action.set(static_cast<std::remove_cvref_t<decltype(m.self_match_action.get().value())>>('O'));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350920LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Order Triggered Message the engine said, in the order said.
        auto ipc_order_triggered_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderTriggered; });
        BOOST_REQUIRE_EQUAL(ipc_order_triggered_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_triggered_message::parse(reinterpret_cast<std::byte*>(ipc_order_triggered_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->prevented.get().value()), 'Y');
        }
    });
}

// rule TradeCancellation: TradeTheExchangeCancelsIsToldAgainAndTheBookStands
// Says (rule TradeCancellation): The F&O Segment of the Exchange may cancel a trade suo moto without any request by either of the parties to the trade
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyTradeCancellationTradeTheExchangeCancelsIsToldAgainAndTheBookStands) {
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
        // Send New Order Message on Ipc: order_id 1, token 78753, side 'S', price 6350880, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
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
        // Send Break Trade Message on Ipc: execution_id 1, break_reason 'X'
        {
            sim::ipc_ns::break_trade_message m{};
            m.execution_id.set(static_cast<std::remove_cvref_t<decltype(m.execution_id.get().value())>>(1));
            m.break_reason.set(static_cast<std::remove_cvref_t<decltype(m.break_reason.get().value())>>('X'));
            send(sim::IpcType::BreakTrade, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
        }
        // Every Trade Broken Message the engine said, in the order said.
        auto ipc_trade_broken_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::TradeBroken; });
        BOOST_REQUIRE_EQUAL(ipc_trade_broken_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_broken_message::parse(reinterpret_cast<std::byte*>(ipc_trade_broken_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->execution_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(6350880LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->aggressor_side.get().value()), 'B');
        }
    });
}

