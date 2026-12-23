// The exchange tests of NseIndia.NseFo.FuturesAndOptions.MatchingEngine.Exchange.Verification, run on the venue Fixture.cpp builds.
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

// rule Halt: SuspendedContractRefusesOrdersAndModifications
// Says (rule Halt): The F&O Segment of the Exchange may at its discretion suspend trading in derivatives contracts
// Judgement (rule Halt): That a modification is refused under 16330
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyHaltSuspendedContractRefusesOrdersAndModifications) {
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
        // Send Market State Decision Message on Ipc: market_decision 1, market_action 'H', market_scope 'S', symbol 'BANKNIFTY26DEC', halt_id 1, halt_reason 'I'
        {
            sim::ipc_ns::market_state_decision_message m{};
            m.market_decision.set(static_cast<std::remove_cvref_t<decltype(m.market_decision.get().value())>>(1));
            m.market_action.set(static_cast<std::remove_cvref_t<decltype(m.market_action.get().value())>>('H'));
            m.market_scope.set(static_cast<std::remove_cvref_t<decltype(m.market_scope.get().value())>>('S'));
            m.symbol.set(std::string_view{"BANKNIFTY26DEC"});
            m.halt_id.set(static_cast<std::remove_cvref_t<decltype(m.halt_id.get().value())>>(1));
            m.halt_reason.set(static_cast<std::remove_cvref_t<decltype(m.halt_reason.get().value())>>('I'));
            send(sim::IpcType::MarketStateDecision, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'B', price 6350880, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_10_ipc = heard.ipc.size();
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 1, token 78753, side 'S', price 6350900, quantity 60
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350900));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'H');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'H');
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_10_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
        // No Order Replaced Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_10_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderReplaced; }).size(), 0u);
    });
}

// rule Halt: SuspendedContractKeepsItsOrdersAndTradesThemOnceRevoked
// Says (rule Halt): The F&O Segment of the Exchange may at its discretion suspend trading in derivatives contracts
// Says (rule Halt): The F&O Segment of the Exchange may also revoke suspension of trading in derivatives contracts at any time.
// Judgement (rule Halt): That a cancellation is taken
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyHaltSuspendedContractKeepsItsOrdersAndTradesThemOnceRevoked) {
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
        // Send New Order Message on Ipc: order_id 2, token 78753, side 'S', price 6350900, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350900));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Market State Decision Message on Ipc: market_decision 1, market_action 'H', market_scope 'S', symbol 'BANKNIFTY26DEC', halt_id 1, halt_reason 'I'
        {
            sim::ipc_ns::market_state_decision_message m{};
            m.market_decision.set(static_cast<std::remove_cvref_t<decltype(m.market_decision.get().value())>>(1));
            m.market_action.set(static_cast<std::remove_cvref_t<decltype(m.market_action.get().value())>>('H'));
            m.market_scope.set(static_cast<std::remove_cvref_t<decltype(m.market_scope.get().value())>>('S'));
            m.symbol.set(std::string_view{"BANKNIFTY26DEC"});
            m.halt_id.set(static_cast<std::remove_cvref_t<decltype(m.halt_id.get().value())>>(1));
            m.halt_reason.set(static_cast<std::remove_cvref_t<decltype(m.halt_reason.get().value())>>('I'));
            send(sim::IpcType::MarketStateDecision, m);
        }
        // Send Cancel Order Message on Ipc: order_id 2, token 78753
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            send(sim::IpcType::CancelOrder, m);
        }
        // Send Market State Decision Message on Ipc: market_decision 2, market_action 'L', market_scope 'S', symbol 'BANKNIFTY26DEC', halt_id 1, halt_reason 'I'
        {
            sim::ipc_ns::market_state_decision_message m{};
            m.market_decision.set(static_cast<std::remove_cvref_t<decltype(m.market_decision.get().value())>>(2));
            m.market_action.set(static_cast<std::remove_cvref_t<decltype(m.market_action.get().value())>>('L'));
            m.market_scope.set(static_cast<std::remove_cvref_t<decltype(m.market_scope.get().value())>>('S'));
            m.symbol.set(std::string_view{"BANKNIFTY26DEC"});
            m.halt_id.set(static_cast<std::remove_cvref_t<decltype(m.halt_id.get().value())>>(1));
            m.halt_reason.set(static_cast<std::remove_cvref_t<decltype(m.halt_reason.get().value())>>('I'));
            send(sim::IpcType::MarketStateDecision, m);
        }
        // Send New Order Message on Ipc: order_id 3, token 78753, side 'B', price 6350880, quantity 60
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(60));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(60LL));
        }
    });
}

// rule Halt: SuspensionIsAnnouncedThenItsRevocation
// Says (rule Halt): The F&O Segment of the Exchange may at its discretion suspend trading in derivatives contracts
// Does (rule Halt): Revoked, it is told Trading and goes on in the period the day is in.
BOOST_AUTO_TEST_CASE(VerifyHaltSuspensionIsAnnouncedThenItsRevocation) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Market State Decision Message on Ipc: market_decision 1, market_action 'H', market_scope 'S', symbol 'BANKNIFTY26DEC', halt_id 1, halt_reason 'I'
        {
            sim::ipc_ns::market_state_decision_message m{};
            m.market_decision.set(static_cast<std::remove_cvref_t<decltype(m.market_decision.get().value())>>(1));
            m.market_action.set(static_cast<std::remove_cvref_t<decltype(m.market_action.get().value())>>('H'));
            m.market_scope.set(static_cast<std::remove_cvref_t<decltype(m.market_scope.get().value())>>('S'));
            m.symbol.set(std::string_view{"BANKNIFTY26DEC"});
            m.halt_id.set(static_cast<std::remove_cvref_t<decltype(m.halt_id.get().value())>>(1));
            m.halt_reason.set(static_cast<std::remove_cvref_t<decltype(m.halt_reason.get().value())>>('I'));
            send(sim::IpcType::MarketStateDecision, m);
        }
        // Send Market State Decision Message on Ipc: market_decision 2, market_action 'L', market_scope 'S', symbol 'BANKNIFTY26DEC', halt_id 1, halt_reason 'I'
        {
            sim::ipc_ns::market_state_decision_message m{};
            m.market_decision.set(static_cast<std::remove_cvref_t<decltype(m.market_decision.get().value())>>(2));
            m.market_action.set(static_cast<std::remove_cvref_t<decltype(m.market_action.get().value())>>('L'));
            m.market_scope.set(static_cast<std::remove_cvref_t<decltype(m.market_scope.get().value())>>('S'));
            m.symbol.set(std::string_view{"BANKNIFTY26DEC"});
            m.halt_id.set(static_cast<std::remove_cvref_t<decltype(m.halt_id.get().value())>>(1));
            m.halt_reason.set(static_cast<std::remove_cvref_t<decltype(m.halt_reason.get().value())>>('I'));
            send(sim::IpcType::MarketStateDecision, m);
        }

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 8u);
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
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'V');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[7].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->token.get().value()), static_cast<std::int64_t>(78753LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'T');
        }
    });
}

// rule HaltScope: SuspensionOfOneContractLeavesTheOthersTrading
// Says (rule HaltScope): The F&O Segment of the Exchange may at its discretion suspend trading in derivatives contracts
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyHaltScopeSuspensionOfOneContractLeavesTheOthersTrading) {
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
        // Send Market State Decision Message on Ipc: market_decision 1, market_action 'H', market_scope 'S', symbol 'BANKNIFTY26DEC', halt_id 1, halt_reason 'I'
        {
            sim::ipc_ns::market_state_decision_message m{};
            m.market_decision.set(static_cast<std::remove_cvref_t<decltype(m.market_decision.get().value())>>(1));
            m.market_action.set(static_cast<std::remove_cvref_t<decltype(m.market_action.get().value())>>('H'));
            m.market_scope.set(static_cast<std::remove_cvref_t<decltype(m.market_scope.get().value())>>('S'));
            m.symbol.set(std::string_view{"BANKNIFTY26DEC"});
            m.halt_id.set(static_cast<std::remove_cvref_t<decltype(m.halt_id.get().value())>>(1));
            m.halt_reason.set(static_cast<std::remove_cvref_t<decltype(m.halt_reason.get().value())>>('I'));
            send(sim::IpcType::MarketStateDecision, m);
        }
        // Send New Order Message on Ipc: order_id 1, token 78754, side 'S', price 2573320, quantity 65
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78754));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(2573320));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(65));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, token 78754, side 'B', price 2573320, quantity 65
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78754));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(2573320));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(65));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(2573320LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(65LL));
        }
    });
}

// rule BandFlexing: NoFlexIsMadeWithFewerDifferentClientsThanAsked
// Says (rule BandFlexing): A minimum of 50 trades must be executed with 10 different UCCs and 3 unique trading members on each side of the trade at or above 9.90 % or more of the base price.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyBandFlexingNoFlexIsMadeWithFewerDifferentClientsThanAsked) {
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
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 1, token 78753, side 'S', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 2, token 78753, side 'B', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 3, token 78753, side 'S', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 4, token 78753, side 'B', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 5, token 78753, side 'S', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 6, token 78753, side 'B', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 7, token 78753, side 'S', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(7));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 8, token 78753, side 'B', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(8));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 9, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(9));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 10, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(10));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 11, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(11));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 12, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(12));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 13, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(13));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 14, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(14));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 15, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(15));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 16, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(16));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 17, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(17));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 18, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(18));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 19, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(19));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 20, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(20));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 21, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(21));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 22, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(22));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 23, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(23));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 24, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(24));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 25, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(25));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 26, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(26));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 27, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(27));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 28, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(28));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 29, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(29));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 30, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(30));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 31, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(31));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 32, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(32));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 33, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(33));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 34, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(34));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 35, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(35));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 36, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(36));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 37, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(37));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 38, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(38));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 39, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(39));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 40, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(40));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 41, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(41));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 42, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(42));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 43, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(43));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 44, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(44));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 45, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(45));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 46, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(46));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 47, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(47));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 48, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(48));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 49, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(49));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 50, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(50));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 51, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(51));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 52, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(52));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 53, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(53));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 54, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(54));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 55, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(55));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 56, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(56));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 57, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(57));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 58, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(58));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 59, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(59));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 60, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(60));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 61, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(61));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 62, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(62));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 63, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(63));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 64, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(64));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 65, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(65));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 66, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(66));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 67, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(67));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 68, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(68));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 730000000000, order_id 69, token 78753, side 'S', price 6980000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(730000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(69));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 730000000000, order_id 70, token 78753, side 'B', price 6980000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(730000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(70));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1031000000000, order_id 71, token 78753, side 'B', price 7000000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(71));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(71LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
    });
}

// rule BandFlexing: RangeFlexesAfterTheCoolingOffAndAnOrderLeftOutsideItIsCancelled
// Says (rule BandFlexing): A minimum of 50 trades must be executed with 10 different UCCs and 3 unique trading members on each side of the trade at or above 9.90 % or more of the base price.
// Says (rule BandFlexing): If the last trade occurs at 9.90 % or more of the base price, the dynamic price band shall be relaxed to 15%.
// Says (rule BandFlexing): For the first two instances of flexing, the price band would be flexed by 5% of yesterday's closing price after the cooling off period.
// Says (rule BandFlexing): if the dynamic price band of a futures contract is flexed in one direction, the price band on the other side would be flexed concurrently by equivalent amount in the direction of price movement. Accordingly, orders pending with limit prices beyond the new price band would be cancelled by the Exchange.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyBandFlexingRangeFlexesAfterTheCoolingOffAndAnOrderLeftOutsideItIsCancelled) {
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
        // Send New Order Message on Ipc: timestamp 5000000000, order_id 1, token 78753, side 'B', price 5900000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(5900000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 2, token 78753, side 'S', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 3, token 78753, side 'B', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 4, token 78753, side 'S', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 5, token 78753, side 'B', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 6, token 78753, side 'S', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 7, token 78753, side 'B', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(7));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 8, token 78753, side 'S', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(8));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 9, token 78753, side 'B', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(9));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 10, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(10));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 11, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(11));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 12, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(12));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 13, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(13));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 14, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(14));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 15, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(15));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 16, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(16));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 17, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(17));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 18, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(18));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 19, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(19));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 20, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(20));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 21, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(21));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 22, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(22));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 23, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(23));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 24, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(24));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 25, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(25));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 26, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(26));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 27, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(27));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 28, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(28));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 29, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(29));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 30, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(30));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 31, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(31));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 32, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(32));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 33, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(33));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 34, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(34));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 35, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(35));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 36, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(36));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 37, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(37));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 38, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(38));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 39, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(39));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 40, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(40));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 41, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(41));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 42, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(42));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 43, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(43));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 44, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(44));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 45, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(45));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 46, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(46));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 47, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(47));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 48, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(48));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 49, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(49));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 50, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(50));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 51, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(51));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 52, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(52));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 53, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(53));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 54, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(54));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 55, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(55));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 56, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(56));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 57, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(57));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 58, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(58));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 59, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(59));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 60, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(60));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 61, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(61));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 62, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(62));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 63, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(63));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 64, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(64));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 65, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(65));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 66, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(66));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 67, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(67));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 68, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(68));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 69, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(69));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 430000000000, order_id 70, token 78753, side 'B', price 7000000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(430000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(70));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 730000000000, order_id 71, token 78753, side 'S', price 6980000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(730000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(71));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 730000000000, order_id 72, token 78753, side 'B', price 6980000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(730000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(72));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1031000000000, order_id 73, token 78753, side 'B', price 7000000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(73));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1031000000000, order_id 74, token 78753, side 'B', price 7303520, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(74));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303520));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1031000000000, order_id 75, token 78753, side 'B', price 6033320, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(75));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6033320));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1031000000000, order_id 76, token 78753, side 'B', price 6033340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(76));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6033340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(70LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(74LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(75LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->open_quantity.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->elimination_reason.get().value()), 'R');
        }
    });
}

// rule BandFlexing: AStopLossOrderHeldAsideOutsideTheFlexedRangeIsNotCancelled
// Says (rule BandFlexing): However outstanding(not yet triggered) Stop Loss (SL) orders falling outside of such new price band shall not be cancelled.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyBandFlexingAStopLossOrderHeldAsideOutsideTheFlexedRangeIsNotCancelled) {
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
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 1, token 78753, side 'S', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 2, token 78753, side 'B', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 12000000000, order_id 3, token 78753, side 'S', price 5900000, quantity 30, trigger_price 5910000
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(12000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(5900000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(5910000));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 4, token 78753, side 'S', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 5, token 78753, side 'B', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 6, token 78753, side 'S', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 7, token 78753, side 'B', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(7));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 8, token 78753, side 'S', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(8));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 9, token 78753, side 'B', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(9));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 10, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(10));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 11, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(11));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 12, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(12));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 13, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(13));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 14, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(14));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 15, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(15));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 16, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(16));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 17, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(17));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 18, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(18));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 19, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(19));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 20, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(20));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 21, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(21));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 22, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(22));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 23, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(23));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 24, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(24));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 25, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(25));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 26, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(26));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 27, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(27));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 28, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(28));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 29, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(29));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 30, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(30));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 31, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(31));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 32, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(32));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 33, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(33));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 34, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(34));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 35, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(35));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 36, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(36));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 37, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(37));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 38, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(38));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 39, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(39));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 40, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(40));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 41, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(41));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 42, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(42));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 43, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(43));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 44, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(44));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 45, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(45));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 46, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(46));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 47, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(47));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 48, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(48));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 49, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(49));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 50, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(50));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 51, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(51));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 52, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(52));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 53, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(53));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 54, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(54));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 55, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(55));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 56, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(56));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 57, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(57));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 58, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(58));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 59, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(59));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 60, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(60));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 61, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(61));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 62, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(62));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 63, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(63));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 64, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(64));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 65, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(65));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 66, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(66));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 67, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(67));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 68, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(68));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 69, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(69));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 730000000000, order_id 70, token 78753, side 'S', price 6980000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(730000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(70));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 730000000000, order_id 71, token 78753, side 'B', price 6980000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(730000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(71));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1031000000000, order_id 72, token 78753, side 'B', price 7000000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(72));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_78_ipc = heard.ipc.size();
        // Send Cancel Order Message on Ipc: timestamp 1032000000000, order_id 3, token 78753
        {
            sim::ipc_ns::cancel_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1032000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->trigger_price.get().value()), static_cast<std::int64_t>(5910000LL));
        }
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_78_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

// rule BandFlexing: AnImpendingFlexIsDroppedByTradesThroughTheMidpoint
// Says (rule BandFlexing): the impending flex would be cancelled if the such price movement breaches the midpoint of the price band (and also satisfies the objective criteria as per point 1c mentioned above of flexing, at or beyond the midpoint) before such impending flex is applied.
// Says (rule BandFlexing): Mid-Point = (High Band + Low Band)/2
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyBandFlexingAnImpendingFlexIsDroppedByTradesThroughTheMidpoint) {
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
        // Send New Order Message on Ipc: timestamp 5000000000, order_id 1, token 78753, side 'B', price 5900000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(5900000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 2, token 78753, side 'S', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 3, token 78753, side 'B', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 4, token 78753, side 'S', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 5, token 78753, side 'B', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 6, token 78753, side 'S', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 7, token 78753, side 'B', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(7));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 8, token 78753, side 'S', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(8));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 9, token 78753, side 'B', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(9));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 10, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(10));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 11, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(11));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 12, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(12));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 13, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(13));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 14, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(14));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 15, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(15));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 16, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(16));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 17, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(17));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 18, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(18));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 19, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(19));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 20, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(20));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 21, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(21));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 22, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(22));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 23, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(23));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 24, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(24));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 25, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(25));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 26, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(26));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 27, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(27));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 28, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(28));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 29, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(29));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 30, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(30));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 31, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(31));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 32, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(32));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 33, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(33));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 34, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(34));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 35, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(35));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 36, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(36));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 37, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(37));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 38, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(38));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 39, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(39));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 40, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(40));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 41, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(41));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 42, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(42));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 43, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(43));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 44, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(44));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 45, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(45));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 46, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(46));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 47, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(47));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 48, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(48));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 49, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(49));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 50, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(50));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 51, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(51));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 52, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(52));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 53, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(53));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 54, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(54));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 55, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(55));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 56, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(56));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 57, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(57));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 58, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(58));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 59, token 78753, side 'S', price 6980000, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(59));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 60, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(60));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 61, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(61));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 62, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(62));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 63, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(63));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 64, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(64));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 65, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(65));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 66, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(66));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 67, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(67));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 68, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(68));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 69, token 78753, side 'B', price 6980000, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(69));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6980000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 160000000000, order_id 70, token 78753, side 'B', price 6840440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(160000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(70));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6840440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 160000000000, order_id 71, token 78753, side 'S', price 6840440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(160000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(71));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6840440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 190000000000, order_id 72, token 78753, side 'B', price 6703680, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(190000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(72));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6703680));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 190000000000, order_id 73, token 78753, side 'S', price 6703680, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(190000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(73));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6703680));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 220000000000, order_id 74, token 78753, side 'B', price 6569660, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(220000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(74));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6569660));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 220000000000, order_id 75, token 78753, side 'S', price 6569660, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(220000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(75));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6569660));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 250000000000, order_id 76, token 78753, side 'B', price 6438320, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(250000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(76));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6438320));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 250000000000, order_id 77, token 78753, side 'S', price 6438320, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(250000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(77));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6438320));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 78, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(78));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 79, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(79));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 80, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(80));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 81, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(81));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 82, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(82));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 83, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(83));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 84, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(84));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 85, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(85));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 86, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(86));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 87, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(87));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 88, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(88));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 89, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(89));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 90, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(90));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 91, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(91));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 92, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(92));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 93, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(93));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 94, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(94));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 95, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(95));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 96, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(96));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 97, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(97));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 98, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(98));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 99, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(99));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 100, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(100));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 101, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(101));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 102, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(102));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 103, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(103));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 104, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(104));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 105, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(105));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 106, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(106));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 107, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(107));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 108, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(108));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 109, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(109));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 110, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(110));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 111, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(111));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 112, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(112));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 113, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(113));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 114, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(114));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 115, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(115));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 116, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(116));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 117, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(117));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 118, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(118));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 119, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(119));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 120, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(120));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 121, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(121));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 122, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(122));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 123, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(123));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 124, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(124));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 125, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(125));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 126, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(126));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 127, token 78753, side 'B', price 6350880, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(127));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 128, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(128));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 129, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(129));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 130, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(130));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 131, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(131));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 132, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(132));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 133, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(133));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 134, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(134));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 135, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(135));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 136, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(136));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 280000000000, order_id 137, token 78753, side 'S', price 6350880, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(280000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(137));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 610000000000, order_id 138, token 78753, side 'B', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(610000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(138));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 610000000000, order_id 139, token 78753, side 'S', price 6350880, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(610000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(139));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6350880));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_145_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: timestamp 1031000000000, order_id 140, token 78753, side 'B', price 7000000, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(140));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(140LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_145_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

// rule BandFlexing: TheRangeFlexesByFiveThreeAndThenTwoPercentEachAfterItsCoolingOff
// Says (rule BandFlexing): For the first two instances of flexing, the price band would be flexed by 5% of yesterday's closing price after the cooling off period.
// Says (rule BandFlexing): This cooling off period would be 15 minutes if conditions for flexing are satisfied before last half an hour of trading
// Says (rule BandFlexing): For subsequent two instances of flexing, price band would be flexed by 3% of yesterday's closing price after the cooling off period of 30 minutes.
// Says (rule BandFlexing): For subsequent instances of flexing, price band would be flexed by 2% of yesterday's closing price after the cooling off period of 60 minutes.
// Written for Instrument/Symbol BANKNIFTY26DEC, as the venue declares it.
// Written for Instrument/Reference 6350880, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyBandFlexingTheRangeFlexesByFiveThreeAndThenTwoPercentEachAfterItsCoolingOff) {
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
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 1, token 78753, side 'S', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 10000000000, order_id 2, token 78753, side 'B', price 6477840, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(10000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6477840));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 3, token 78753, side 'S', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 40000000000, order_id 4, token 78753, side 'B', price 6607340, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(40000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6607340));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 5, token 78753, side 'S', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 70000000000, order_id 6, token 78753, side 'B', price 6739440, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(70000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6739440));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 7, token 78753, side 'S', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(7));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 100000000000, order_id 8, token 78753, side 'B', price 6874180, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(100000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(8));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6874180));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 9, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(9));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 10, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(10));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 11, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(11));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 12, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(12));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 13, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(13));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 14, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(14));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 15, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(15));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 16, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(16));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 17, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(17));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 18, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(18));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 19, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(19));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 20, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(20));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 21, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(21));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 22, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(22));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 23, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(23));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 24, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(24));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 25, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(25));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 26, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(26));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 27, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(27));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 28, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(28));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 29, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(29));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 30, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(30));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 31, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(31));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 32, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(32));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 33, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(33));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 34, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(34));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 35, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(35));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 36, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(36));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 37, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(37));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 38, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(38));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 39, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(39));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 40, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(40));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 41, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(41));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 42, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(42));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 43, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(43));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 44, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(44));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 45, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(45));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 46, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(46));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 47, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(47));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 48, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(48));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 49, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(49));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 50, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(50));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 51, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(51));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 52, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(52));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 53, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(53));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 54, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(54));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 55, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(55));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 56, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(56));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 57, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(57));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 58, token 78753, side 'S', price 6985960, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(58));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 59, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(59));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 60, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(60));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 61, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(61));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 62, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(62));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 63, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(63));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 64, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(64));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 65, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(65));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 66, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(66));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 67, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(67));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 130000000000, order_id 68, token 78753, side 'B', price 6985960, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(130000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(68));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 730000000000, order_id 69, token 78753, side 'S', price 6985960, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(730000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(69));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 730000000000, order_id 70, token 78753, side 'B', price 6985960, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(730000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(70));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985960));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1025000000000, order_id 71, token 78753, side 'B', price 6985980, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1025000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(71));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985980));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1031000000000, order_id 72, token 78753, side 'B', price 6985980, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(72));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(6985980));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1032000000000, order_id 73, token 78753, side 'B', price 7303520, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1032000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(73));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303520));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1061000000000, order_id 74, token 78753, side 'S', price 7125620, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1061000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(74));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7125620));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1061000000000, order_id 75, token 78753, side 'B', price 7125620, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1061000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(75));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7125620));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1091000000000, order_id 76, token 78753, side 'S', price 7268080, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1091000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(76));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7268080));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1091000000000, order_id 77, token 78753, side 'B', price 7268080, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1091000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(77));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7268080));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 78, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(78));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 79, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(79));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 80, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(80));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 81, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(81));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 82, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(82));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 83, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(83));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 84, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(84));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 85, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(85));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 86, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(86));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 87, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(87));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 88, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(88));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 89, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(89));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 90, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(90));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 91, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(91));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 92, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(92));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 93, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(93));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 94, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(94));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 95, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(95));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 96, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(96));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 97, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(97));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 98, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(98));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 99, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(99));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 100, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(100));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 101, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(101));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 102, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(102));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 103, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(103));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 104, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(104));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 105, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(105));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 106, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(106));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 107, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(107));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 108, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(108));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 109, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(109));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 110, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(110));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 111, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(111));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 112, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(112));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 113, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(113));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 114, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(114));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 115, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(115));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 116, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(116));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 117, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(117));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 118, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(118));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 119, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(119));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 120, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(120));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 121, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(121));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 122, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(122));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 123, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(123));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 124, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(124));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 125, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(125));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 126, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(126));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 127, token 78753, side 'S', price 7303500, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(127));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 128, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(128));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 129, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(129));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 130, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(130));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 131, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(131));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 132, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(132));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 133, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(133));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 134, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(134));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 135, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(135));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 136, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(136));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1121000000000, order_id 137, token 78753, side 'B', price 7303500, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1121000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(137));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1721000000000, order_id 138, token 78753, side 'S', price 7303500, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1721000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(138));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 1721000000000, order_id 139, token 78753, side 'B', price 7303500, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(1721000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(139));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2016000000000, order_id 140, token 78753, side 'B', price 7303520, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2016000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(140));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303520));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2022000000000, order_id 141, token 78753, side 'B', price 7303520, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2022000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(141));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7303520));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2023000000000, order_id 142, token 78753, side 'B', price 7621060, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2023000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(142));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621060));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2051000000000, order_id 143, token 78753, side 'S', price 7449520, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2051000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(143));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7449520));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2051000000000, order_id 144, token 78753, side 'B', price 7449520, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2051000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(144));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7449520));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2081000000000, order_id 145, token 78753, side 'S', price 7598460, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2081000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(145));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7598460));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2081000000000, order_id 146, token 78753, side 'B', price 7598460, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2081000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(146));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7598460));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 147, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(147));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 148, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(148));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 149, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(149));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 150, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(150));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 151, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(151));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 152, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(152));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 153, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(153));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 154, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(154));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 155, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(155));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 156, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(156));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 157, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(157));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 158, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(158));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 159, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(159));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 160, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(160));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 161, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(161));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 162, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(162));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 163, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(163));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 164, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(164));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 165, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(165));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 166, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(166));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 167, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(167));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 168, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(168));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 169, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(169));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 170, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(170));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 171, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(171));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 172, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(172));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 173, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(173));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 174, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(174));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 175, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(175));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 176, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(176));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 177, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(177));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 178, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(178));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 179, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(179));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 180, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(180));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 181, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(181));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 182, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(182));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 183, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(183));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 184, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(184));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 185, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(185));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 186, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(186));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 187, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(187));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 188, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(188));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 189, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(189));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 190, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(190));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 191, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(191));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 192, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(192));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 193, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(193));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 194, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(194));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 195, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(195));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 196, token 78753, side 'S', price 7621040, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(196));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 197, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(197));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 198, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(198));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 199, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(199));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 200, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(200));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 201, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(201));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 202, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(202));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 203, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(203));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 204, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(204));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 205, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(205));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2111000000000, order_id 206, token 78753, side 'B', price 7621040, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2111000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(206));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2711000000000, order_id 207, token 78753, side 'S', price 7621040, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2711000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(207));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 2711000000000, order_id 208, token 78753, side 'B', price 7621040, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(2711000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(208));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3311000000000, order_id 209, token 78753, side 'S', price 7621040, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3311000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(209));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3311000000000, order_id 210, token 78753, side 'B', price 7621040, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3311000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(210));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621040));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3906000000000, order_id 211, token 78753, side 'B', price 7621060, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3906000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(211));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621060));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3912000000000, order_id 212, token 78753, side 'B', price 7621060, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3912000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(212));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7621060));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3913000000000, order_id 213, token 78753, side 'B', price 7811600, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3913000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(213));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811600));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3941000000000, order_id 214, token 78753, side 'S', price 7773420, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3941000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(214));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7773420));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3941000000000, order_id 215, token 78753, side 'B', price 7773420, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3941000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(215));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7773420));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 216, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(216));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 217, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(217));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 218, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(218));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 219, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(219));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 220, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(220));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 221, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(221));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 222, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(222));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 223, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(223));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 224, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(224));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 225, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(225));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 226, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(226));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 227, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(227));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 228, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(228));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 229, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(229));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 230, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(230));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 231, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(231));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 232, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(232));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 233, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(233));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 234, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(234));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 235, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(235));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 236, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(236));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 237, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(237));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 238, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(238));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 239, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(239));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 240, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(240));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 241, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(241));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 242, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(242));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 243, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(243));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 244, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(244));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 245, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(245));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 246, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(246));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 247, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(247));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 248, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(248));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 249, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(249));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 250, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(250));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 251, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(251));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 252, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(252));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 253, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(253));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 254, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(254));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 255, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(255));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 256, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(256));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 257, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(257));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 258, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(258));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 259, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(259));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 260, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(260));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 261, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(261));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 262, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(262));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 263, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(263));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 264, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(264));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 265, token 78753, side 'S', price 7811580, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(265));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 266, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(266));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 267, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(267));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 268, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(268));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 269, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(269));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 270, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(270));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 271, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(271));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 272, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(272));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 273, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(273));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 274, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(274));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 3971000000000, order_id 275, token 78753, side 'B', price 7811580, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(3971000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(275));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 4571000000000, order_id 276, token 78753, side 'S', price 7811580, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(4571000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(276));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 4571000000000, order_id 277, token 78753, side 'B', price 7811580, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(4571000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(277));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5171000000000, order_id 278, token 78753, side 'S', price 7811580, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5171000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(278));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5171000000000, order_id 279, token 78753, side 'B', price 7811580, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5171000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(279));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811580));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5766000000000, order_id 280, token 78753, side 'B', price 7811600, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5766000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(280));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811600));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5772000000000, order_id 281, token 78753, side 'B', price 7811600, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5772000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(281));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7811600));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5773000000000, order_id 282, token 78753, side 'B', price 8002120, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5773000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(282));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002120));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5801000000000, order_id 283, token 78753, side 'S', price 7967760, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5801000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(283));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7967760));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5801000000000, order_id 284, token 78753, side 'B', price 7967760, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5801000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(284));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(7967760));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 285, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(285));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 286, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(286));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 287, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(287));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 288, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(288));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 289, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(289));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 290, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(290));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 291, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(291));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 292, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(292));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 293, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(293));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 294, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(294));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 295, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(295));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 296, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(296));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 297, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(297));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 298, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(298));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 299, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(299));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 300, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(300));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 301, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(301));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 302, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(302));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 303, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(303));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 304, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(304));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 305, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER01', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(305));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 306, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER02', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(306));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 307, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER03', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(307));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 308, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER04', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(308));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 309, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER05', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(309));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 310, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER06', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(310));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 311, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER07', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(311));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 312, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER08', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(312));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 313, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER09', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(313));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 314, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER10', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(314));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 315, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(315));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 316, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(316));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 317, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(317));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 318, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(318));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 319, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(319));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 320, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(320));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 321, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(321));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 322, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(322));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 323, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(323));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 324, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(324));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 325, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER01', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(325));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER01"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 326, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER02', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(326));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER02"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 327, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER03', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(327));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER03"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 328, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER04', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(328));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER04"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 329, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER05', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(329));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER05"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 330, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER06', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(330));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER06"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 331, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER07', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(331));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER07"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 332, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER08', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(332));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER08"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 333, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER09', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(333));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER09"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 334, token 78753, side 'S', price 8002100, quantity 30, client 'MAKER10', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(334));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.client.set(std::string_view{"MAKER10"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 335, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER01', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(335));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER01"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 336, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER02', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(336));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER02"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 337, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER03', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(337));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER03"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 338, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER04', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(338));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER04"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 339, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER05', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(339));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER05"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 340, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER06', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(340));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER06"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 341, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER07', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(341));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER07"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 342, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER08', member 'MBR02'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(342));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER08"});
            m.member.set(std::string_view{"MBR02"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 343, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER09', member 'MBR03'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(343));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER09"});
            m.member.set(std::string_view{"MBR03"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 5831000000000, order_id 344, token 78753, side 'B', price 8002100, quantity 150, client 'TAKER10', member 'MBR01'
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(5831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(344));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
            m.client.set(std::string_view{"TAKER10"});
            m.member.set(std::string_view{"MBR01"});
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 6431000000000, order_id 345, token 78753, side 'S', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(6431000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(345));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 6431000000000, order_id 346, token 78753, side 'B', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(6431000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(346));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 7031000000000, order_id 347, token 78753, side 'S', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(7031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(347));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 7031000000000, order_id 348, token 78753, side 'B', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(7031000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(348));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 7631000000000, order_id 349, token 78753, side 'S', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(7631000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(349));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 7631000000000, order_id 350, token 78753, side 'B', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(7631000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(350));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 8231000000000, order_id 351, token 78753, side 'S', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(8231000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(351));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 8231000000000, order_id 352, token 78753, side 'B', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(8231000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(352));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 8831000000000, order_id 353, token 78753, side 'S', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(8831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(353));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 8831000000000, order_id 354, token 78753, side 'B', price 8002100, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(8831000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(354));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 9426000000000, order_id 355, token 78753, side 'B', price 8002120, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(9426000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(355));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002120));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: timestamp 9432000000000, order_id 356, token 78753, side 'B', price 8002120, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(9432000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(356));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8002120));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_371_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: timestamp 9433000000000, order_id 357, token 78753, side 'B', price 8129140, quantity 30
        {
            sim::ipc_ns::new_order_message m{};
            m.timestamp.set(static_cast<std::remove_cvref_t<decltype(m.timestamp.get().value())>>(9433000000000));
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(357));
            m.token.set(static_cast<std::remove_cvref_t<decltype(m.token.get().value())>>(78753));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(8129140));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(30));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 10u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(71LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(73LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(140LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(142LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(211LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(213LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[6].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(280LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[7].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(282LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[8].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(355LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[9].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(357LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'L');
        }
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_371_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

