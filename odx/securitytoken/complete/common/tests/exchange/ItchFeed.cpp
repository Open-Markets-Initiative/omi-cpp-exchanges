// The exchange tests of itch_system_event, itch_trading_state, itch_order_book_state, itch_price_tick_size, itch_orderbook_directory, itch_order_added, itch_order_deleted, itch_crossed_sell, itch_equilibrium_price, itch_order_expired, as Odx.OdxSecurityToken.SecurityToken.Complete.Itch.Feed.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform itch_system_event: DayStartsAndEndsWithSystemEvents
// Says (transform itch_system_event): An event of the day is a System Event, whose Group is "Blank = system wide event"
BOOST_AUTO_TEST_CASE(VerifyItchSystemEventDayStartsAndEndsWithSystemEvents) {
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
        // Send Phase Request Message on Ipc: phase_change 'E'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('E'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every System Event Message Itch published, in the order said.
        auto itch_system_event_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::system_event_message); });
        BOOST_REQUIRE_EQUAL(itch_system_event_message.size(), 2u);
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'O');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'C');
        }
    });
}

// transform itch_trading_state: TradingStateSpinAnnouncesTheOrderbookTrading
// Says (transform itch_system_event): an orderbook's trading state is its Trading State, under the orderbook's group
BOOST_AUTO_TEST_CASE(VerifyItchTradingStateTradingStateSpinAnnouncesTheOrderbookTrading) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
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

// transform itch_order_book_state: OrderBookStateNamesEachPeriodOfTheDay
// Says (transform itch_system_event): The period of START's day an orderbook is in is its Order Book State, whose State Name is the period's name in words
BOOST_AUTO_TEST_CASE(VerifyItchOrderBookStateOrderBookStateNamesEachPeriodOfTheDay) {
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

        // Every Order Book State Message Itch published, in the order said.
        auto itch_order_book_state_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::order_book_state_message); });
        BOOST_REQUIRE_EQUAL(itch_order_book_state_message.size(), 8u);
        {
            const auto* m = itch_ns::order_book_state_message::parse(reinterpret_cast<std::byte*>(itch_order_book_state_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.state_name.get_trimmed().value(), std::string_view("PreOpen"));
        }
        {
            const auto* m = itch_ns::order_book_state_message::parse(reinterpret_cast<std::byte*>(itch_order_book_state_message[1].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.state_name.get_trimmed().value(), std::string_view("PreOpenNCP"));
        }
        {
            const auto* m = itch_ns::order_book_state_message::parse(reinterpret_cast<std::byte*>(itch_order_book_state_message[2].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.state_name.get_trimmed().value(), std::string_view("OpeningAuction"));
        }
        {
            const auto* m = itch_ns::order_book_state_message::parse(reinterpret_cast<std::byte*>(itch_order_book_state_message[3].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.state_name.get_trimmed().value(), std::string_view("Break"));
        }
        {
            const auto* m = itch_ns::order_book_state_message::parse(reinterpret_cast<std::byte*>(itch_order_book_state_message[4].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.state_name.get_trimmed().value(), std::string_view("PreClose"));
        }
        {
            const auto* m = itch_ns::order_book_state_message::parse(reinterpret_cast<std::byte*>(itch_order_book_state_message[5].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.state_name.get_trimmed().value(), std::string_view("PreCloseNCP"));
        }
        {
            const auto* m = itch_ns::order_book_state_message::parse(reinterpret_cast<std::byte*>(itch_order_book_state_message[6].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.state_name.get_trimmed().value(), std::string_view("ClosingAuction"));
        }
        {
            const auto* m = itch_ns::order_book_state_message::parse(reinterpret_cast<std::byte*>(itch_order_book_state_message[7].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK_EQUAL(m->fields.state_name.get_trimmed().value(), std::string_view("Closed"));
        }
    });
}

// transform itch_price_tick_size: TickSizesArePublishedRowByRow
// Says (transform itch_price_tick_size): the Price Tick Size Message, "used to communicate tick size information for a given price range", once per row of each table
BOOST_AUTO_TEST_CASE(VerifyItchPriceTickSizeTickSizesArePublishedRowByRow) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic) {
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

// transform itch_orderbook_directory: OrderbookDirectoryPublishesTheDaysPriceLimits
// Says (transform itch_price_tick_size): Its Upper and Lower Price Limit are the day's, as the start-of-day announcement carries them
BOOST_AUTO_TEST_CASE(VerifyItchOrderbookDirectoryOrderbookDirectoryPublishesTheDaysPriceLimits) {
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

        // Every Orderbook Directory Message Itch published, in the order said.
        auto itch_orderbook_directory_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::orderbook_directory_message); });
        BOOST_REQUIRE_EQUAL(itch_orderbook_directory_message.size(), 2u);
        {
            const auto* m = itch_ns::orderbook_directory_message::parse(reinterpret_cast<std::byte*>(itch_orderbook_directory_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.upper_price_limit.get().value()), static_cast<std::int64_t>(250000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.lower_price_limit.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = itch_ns::orderbook_directory_message::parse(reinterpret_cast<std::byte*>(itch_orderbook_directory_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.upper_price_limit.get().value()), static_cast<std::int64_t>(251000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.lower_price_limit.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform itch_order_added: RestingOrderIsAnOrderAdded
// Says (transform itch_order_added): A resting order is an Order Added: "a new order has been accepted by the ODX PTS execution system and was added to the book".
BOOST_AUTO_TEST_CASE(VerifyItchOrderAddedRestingOrderIsAnOrderAdded) {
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

// transform itch_crossed_sell: ItayoseFillExecutesBothOrdersAtTheCross
// Says (transform itch_crossed_sell): one Order Executed with Price for the sell and one for the buy, under one match number, at the price the auction crossed at, each Occurred as Cross Y
BOOST_AUTO_TEST_CASE(VerifyItchCrossedSellItayoseFillExecutesBothOrdersAtTheCross) {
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
        // Send New Order Message on Ipc: order_id 2, orderbook 'ST01', side 'B', price 100100, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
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

        // Every Order Executed With Price Message Itch published, in the order said.
        auto itch_order_executed_with_price_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::order_executed_with_price_message); });
        BOOST_REQUIRE_EQUAL(itch_order_executed_with_price_message.size(), 2u);
        {
            const auto* m = itch_ns::order_executed_with_price_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_with_price_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK(m->fields.match_number.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.occurred_as_cross.get().value()), 'Y');
        }
        {
            const auto* m = itch_ns::order_executed_with_price_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_with_price_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK(m->fields.match_number.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.occurred_as_cross.get().value()), 'Y');
        }
    });
}

// transform itch_equilibrium_price: EquilibriumPriceIsWhatTheItayoseWouldCrossAt
// Says (transform itch_equilibrium_price): Equilibrium Price Update, "sent during Pre-Open, Pre-Open NCP, Pre-Close or Pre-Close NCP periods ... to inform the market the potential crossing price"
// Says (transform itch_equilibrium_crossed): "After the crossing completed, equilibrium price is sent with 7FFFFFFF hex."
BOOST_AUTO_TEST_CASE(VerifyItchEquilibriumPriceEquilibriumPriceIsWhatTheItayoseWouldCrossAt) {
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
        // Send Imbalance Request Message on Ipc:
        {
            sim::ipc_ns::imbalance_request_message m{};
            send(sim::IpcType::ImbalanceRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Equilibrium Price Update Message Itch published, in the order said.
        auto itch_equilibrium_price_update_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::equilibrium_price_update_message); });
        BOOST_REQUIRE_EQUAL(itch_equilibrium_price_update_message.size(), 2u);
        {
            const auto* m = itch_ns::equilibrium_price_update_message::parse(reinterpret_cast<std::byte*>(itch_equilibrium_price_update_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_REQUIRE(m->fields.equilibrium_price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.equilibrium_price.get().value()), static_cast<std::int64_t>(100000LL));
        }
        {
            const auto* m = itch_ns::equilibrium_price_update_message::parse(reinterpret_cast<std::byte*>(itch_equilibrium_price_update_message[1].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("ST01"));
            BOOST_CHECK(!m->fields.equilibrium_price.get().has_value());
        }
    });
}

// transform itch_order_expired: ExpiredOrderIsAnOrderDeleted
// Judgement (transform itch_order_expired): leaves the book as a canceled one does: ITCH 1.2 has no expiry message
BOOST_AUTO_TEST_CASE(VerifyItchOrderExpiredExpiredOrderIsAnOrderDeleted) {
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
        // Send New Order Message on Ipc: order_id 1, orderbook 'ST01', side 'S', price 101000, quantity 10
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"ST01"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(101000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(10));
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

        // Every Order Deleted Message Itch published, in the order said.
        auto itch_order_deleted_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 3 && static_cast<unsigned char>(m[3]) == static_cast<unsigned char>(itch_ns::sequenced_message_type::enum_type::order_deleted_message); });
        BOOST_REQUIRE_EQUAL(itch_order_deleted_message.size(), 1u);
        {
            const auto* m = itch_ns::order_deleted_message::parse(reinterpret_cast<std::byte*>(itch_order_deleted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

