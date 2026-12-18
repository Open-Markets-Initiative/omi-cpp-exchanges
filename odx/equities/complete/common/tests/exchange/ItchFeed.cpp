// The exchange tests of itch_system_event, itch_trading_state, itch_price_tick_size, itch_orderbook_directory, itch_reference_price, itch_order_added, itch_order_executed, itch_order_deleted, itch_order_replaced, as Odx.OdxEquities.Equities.Complete.Itch.Feed.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform itch_system_event: EventsOfTheDayAreSystemEvents
// Says (transform itch_system_event): An event of the day is a System Event, whose Group is "Blank if system wide event"
BOOST_AUTO_TEST_CASE(VerifyItchSystemEventEventsOfTheDayAreSystemEvents) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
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

        // Every System Event Message Itch published, in the order said.
        auto itch_system_event_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::system_event_message); });
        BOOST_REQUIRE_EQUAL(itch_system_event_message.size(), 6u);
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'O');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'S');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'Q');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'M');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'E');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'C');
        }
    });
}

// transform itch_trading_state: SuspensionIsATradingStateOfTheOrderbook
// Says (transform itch_system_event): an orderbook's trading state is its Trading State, under the orderbook's group
BOOST_AUTO_TEST_CASE(VerifyItchTradingStateSuspensionIsATradingStateOfTheOrderbook) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'R'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trading State Message Itch published, in the order said.
        auto itch_trading_state_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::trading_state_message); });
        BOOST_REQUIRE_EQUAL(itch_trading_state_message.size(), 3u);
        {
            const auto* m = itch_ns::trading_state_message::parse(reinterpret_cast<std::byte*>(itch_trading_state_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_state.get().value()), 'T');
        }
        {
            const auto* m = itch_ns::trading_state_message::parse(reinterpret_cast<std::byte*>(itch_trading_state_message[1].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_state.get().value()), 'V');
        }
        {
            const auto* m = itch_ns::trading_state_message::parse(reinterpret_cast<std::byte*>(itch_trading_state_message[2].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_state.get().value()), 'T');
        }
    });
}

// transform itch_price_tick_size: TickSizesArePublishedRowByRow
// Says (transform itch_price_tick_size): the Price Tick Size Message, "used to communicate tick size information for a given price range", once per row of each table
BOOST_AUTO_TEST_CASE(VerifyItchPriceTickSizeTickSizesArePublishedRowByRow) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Price Tick Size Message Itch published, in the order said.
        auto itch_price_tick_size_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::price_tick_size_message); });
        BOOST_REQUIRE_EQUAL(itch_price_tick_size_message.size(), 10u);
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(30000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(50000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(100000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(300000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(500000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(1000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[7].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(500LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(3000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[8].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(1000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(5000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[9].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(1000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(10000000LL));
        }
    });
}

// transform itch_orderbook_directory: OrderbookDirectoryListsTheOrderbook
// Says (transform itch_price_tick_size): the Orderbook Directory Message, "used to disseminate orderbook information for all active orderbooks"
BOOST_AUTO_TEST_CASE(VerifyItchOrderbookDirectoryOrderbookDirectoryListsTheOrderbook) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Orderbook Directory Message Itch published, in the order said.
        auto itch_orderbook_directory_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::orderbook_directory_message); });
        BOOST_REQUIRE_EQUAL(itch_orderbook_directory_message.size(), 1u);
        {
            const auto* m = itch_ns::orderbook_directory_message::parse(reinterpret_cast<std::byte*>(itch_orderbook_directory_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.orderbook_code.get_trimmed().value(), std::string_view("JP3999900008"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.round_lot_size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_decimals.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.upper_price_limit.get().value()), static_cast<std::int64_t>(13000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.lower_price_limit.get().value()), static_cast<std::int64_t>(7000LL));
        }
    });
}

// transform itch_reference_price: ReferencePriceIsAnOrderAddedOfOrderNumberZero
// Says (transform itch_reference_price): Initial reference prices are sent after the Orderbook Directory Messages
BOOST_AUTO_TEST_CASE(VerifyItchReferencePriceReferencePriceIsAnOrderAddedOfOrderNumberZero) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Orderbook Directory Message Itch published, in the order said.
        auto itch_orderbook_directory_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::orderbook_directory_message); });
        BOOST_REQUIRE_EQUAL(itch_orderbook_directory_message.size(), 1u);
        {
            const auto* m = itch_ns::orderbook_directory_message::parse(reinterpret_cast<std::byte*>(itch_orderbook_directory_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
        }
        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 1u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_REQUIRE(m->fields.buy_sell_indicator.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_REQUIRE(m->fields.price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10000LL));
        }
    });
}

// transform itch_order_added: RestingOrderIsAnOrderAdded
// Says (transform itch_order_added): A resting order is an Order Added: "generated each time a new order is accepted by the ODX PTS execution system" and rests on the book.
BOOST_AUTO_TEST_CASE(VerifyItchOrderAddedRestingOrderIsAnOrderAdded) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 2u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.buy_sell_indicator.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_REQUIRE(m->fields.price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10000LL));
        }
    });
}

// transform itch_order_added: ImmediateRemainderIsNeverAdded
// Says (transform itch_order_added): and rests on the book
BOOST_AUTO_TEST_CASE(VerifyItchOrderAddedImmediateRemainderIsNeverAdded) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'B', price 10000, quantity 200, time_in_force 0
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 2u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message Itch published, in the order said.
        auto itch_order_executed_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_executed_message); });
        BOOST_REQUIRE_EQUAL(itch_order_executed_message.size(), 1u);
        {
            const auto* m = itch_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform itch_order_executed: FillIsAnOrderExecutedOfTheRestingOrder
// Says (transform itch_order_executed): A fill executes the resting order it matched against: "sent whenever an order on the book is executed in whole or in part".
BOOST_AUTO_TEST_CASE(VerifyItchOrderExecutedFillIsAnOrderExecutedOfTheRestingOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 2u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(200LL));
        }
        // Every Order Executed Message Itch published, in the order said.
        auto itch_order_executed_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_executed_message); });
        BOOST_REQUIRE_EQUAL(itch_order_executed_message.size(), 1u);
        {
            const auto* m = itch_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK(m->fields.match_number.get().has_value());
        }
    });
}

// transform itch_order_executed: EquallyPricedOrdersAreExecutedInTimeOrder
// Says (transform itch_order_executed): sent whenever an order on the book is executed in whole or in part
// Says (transform ouch_executed_resting): ODX PTS continues to match limit orders based on price priority and time priority
BOOST_AUTO_TEST_CASE(VerifyItchOrderExecutedEquallyPricedOrdersAreExecutedInTimeOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'S', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook '9999', side 'B', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Executed Message Itch published, in the order said.
        auto itch_order_executed_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_executed_message); });
        BOOST_REQUIRE_EQUAL(itch_order_executed_message.size(), 2u);
        {
            const auto* m = itch_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = itch_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform itch_order_deleted: CanceledOrderIsAnOrderDeleted
// Says (transform itch_order_deleted): A canceled resting order leaves the book: "sent whenever an order on the book is cancelled".
BOOST_AUTO_TEST_CASE(VerifyItchOrderDeletedCanceledOrderIsAnOrderDeleted) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Cancel Order Message on Ipc: order_id 1
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Order Deleted Message Itch published, in the order said.
        auto itch_order_deleted_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_deleted_message); });
        BOOST_REQUIRE_EQUAL(itch_order_deleted_message.size(), 1u);
        {
            const auto* m = itch_ns::order_deleted_message::parse(reinterpret_cast<std::byte*>(itch_order_deleted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform itch_order_replaced: ReplacedOrderIsAnOrderReplaced
// Says (transform itch_order_replaced): A replaced order is an Order Replaced: the Order Number it was known by, the one it is known by now, and what of it rests at what price.
BOOST_AUTO_TEST_CASE(VerifyItchOrderReplacedReplacedOrderIsAnOrderReplaced) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 2, orderbook '9999', side 'S', price 10010, quantity 200
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10010));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }

        // Every Order Replaced Message Itch published, in the order said.
        auto itch_order_replaced_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_replaced_message); });
        BOOST_REQUIRE_EQUAL(itch_order_replaced_message.size(), 1u);
        {
            const auto* m = itch_ns::order_replaced_message::parse(reinterpret_cast<std::byte*>(itch_order_replaced_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.original_order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_order_number.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(200LL));
            BOOST_REQUIRE(m->fields.price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10010LL));
        }
    });
}

