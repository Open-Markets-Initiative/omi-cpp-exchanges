// The exchange tests of itch_trading_state, itch_price_tick_size, itch_orderbook_directory, itch_order_added, itch_order_deleted, itch_order_executed_with_price, as Odx.OdxSecurityToken.SecurityToken.Open.Itch.Feed.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform itch_trading_state: DayStartsWithStartOfMessagesThenTheTradingStateSpin
// Says (transform itch_system_event): an orderbook's trading state is its Trading State, under the orderbook's group
BOOST_AUTO_TEST_CASE(VerifyItchTradingStateDayStartsWithStartOfMessagesThenTheTradingStateSpin) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every System Event Message Itch published, in the order said.
        auto itch_system_event_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::system_event_message); });
        BOOST_REQUIRE_EQUAL(itch_system_event_message.size(), 1u);
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'O');
        }
        // Every Trading State Message Itch published, in the order said.
        auto itch_trading_state_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::trading_state_message); });
        BOOST_REQUIRE_EQUAL(itch_trading_state_message.size(), 1u);
        {
            const auto* m = itch_ns::trading_state_message::parse(reinterpret_cast<std::byte*>(itch_trading_state_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_state.get().value()), 'T');
        }
    });
}

// transform itch_price_tick_size: TickSizesArePublishedRowByRow
// Says (transform itch_price_tick_size): the Price Tick Size Message, "used to communicate tick size information for a given price range", once per row of each table
BOOST_AUTO_TEST_CASE(VerifyItchPriceTickSizeTickSizesArePublishedRowByRow) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Price Tick Size Message Itch published, in the order said.
        auto itch_price_tick_size_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::price_tick_size_message); });
        BOOST_REQUIRE_EQUAL(itch_price_tick_size_message.size(), 5u);
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(500LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(3000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(1000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(5000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(5000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(30000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(50000000LL));
        }
    });
}

// transform itch_orderbook_directory: OrderbookDirectoryListsTheOrderbook
// Says (transform itch_price_tick_size): the Orderbook Directory Message, "used to disseminate orderbook information for all active orderbooks"
// Judgement (transform itch_price_tick_size): The Exchange Symbol is the orderbook's own
BOOST_AUTO_TEST_CASE(VerifyItchOrderbookDirectoryOrderbookDirectoryListsTheOrderbook) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Orderbook Directory Message Itch published, in the order said.
        auto itch_orderbook_directory_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::orderbook_directory_message); });
        BOOST_REQUIRE_EQUAL(itch_orderbook_directory_message.size(), 1u);
        {
            const auto* m = itch_ns::orderbook_directory_message::parse(reinterpret_cast<std::byte*>(itch_orderbook_directory_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.orderbook_code.get_trimmed().value(), std::string_view("JP3999900016"));
            BOOST_CHECK_EQUAL(m->fields.exchange_symbol.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.round_lot_size.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_decimals.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.upper_price_limit.get().value()), static_cast<std::int64_t>(250000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.lower_price_limit.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.restriction_of_market_order.get().value()), 'N');
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.attention_flag.get().value()), 'N');
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.termination_flag.get().value()), 'N');
        }
    });
}

// transform itch_order_added: RestingOrderIsAnOrderAdded
// Says (transform itch_order_added): A resting order is an Order Added: "a new order has been accepted by the ODX PTS execution system and was added to the book".
BOOST_AUTO_TEST_CASE(VerifyItchOrderAddedRestingOrderIsAnOrderAdded) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 1u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_REQUIRE(m->fields.price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
        }
    });
}

// transform itch_order_deleted: CanceledOrderIsAnOrderDeleted
// Says (transform itch_order_deleted): A canceled resting order leaves the book: "sent whenever an order in the book has been cancelled".
BOOST_AUTO_TEST_CASE(VerifyItchOrderDeletedCanceledOrderIsAnOrderDeleted) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 100000, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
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

        // Every Order Deleted Message Itch published, in the order said.
        auto itch_order_deleted_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::order_deleted_message); });
        BOOST_REQUIRE_EQUAL(itch_order_deleted_message.size(), 1u);
        {
            const auto* m = itch_ns::order_deleted_message::parse(reinterpret_cast<std::byte*>(itch_order_deleted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform itch_order_executed_with_price: ContinuousFillExecutesTheRestingOrderAtItsPrice
// Judgement (transform itch_order_executed_with_price): a fill executes the resting order it matched against, the aggressor never having rested: published at the fill's price
BOOST_AUTO_TEST_CASE(VerifyItchOrderExecutedWithPriceContinuousFillExecutesTheRestingOrderAtItsPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 100000, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'B', price 100100, quantity 4
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(4));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 1u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed With Price Message Itch published, in the order said.
        auto itch_order_executed_with_price_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::order_executed_with_price_message); });
        BOOST_REQUIRE_EQUAL(itch_order_executed_with_price_message.size(), 1u);
        {
            const auto* m = itch_ns::order_executed_with_price_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_with_price_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK(m->fields.match_number.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_price.get().value()), static_cast<std::int64_t>(100000LL));
        }
    });
}

