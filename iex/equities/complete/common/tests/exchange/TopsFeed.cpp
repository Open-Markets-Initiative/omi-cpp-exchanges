// The exchange tests of Iex.IexEquities.Equities.Complete.Tops.Feed.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform tops_quote_canceled: OrderCanceledWhileHaltedIsQuotedNotAvailable
// Says (transform tops_quote_canceled): Symbol is halted, paused, or otherwise not available for trading on IEX
BOOST_AUTO_TEST_CASE(VerifyTopsQuoteCanceledOrderCanceledWhileHaltedIsQuotedNotAvailable) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& gatewaymakerbasic, [[maybe_unused]] auto& gatewaytakerbasic) {
        // Send Instrument Message on Ipc: symbol 'ZIEXT', reference 10000, flags 128, round_lot 100, luld_tier 2, short_sale_test 0, halted 'T', operational_halt 'N', retail_liquidity ' ', number_prefix 671, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZIEXT"});
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.flags.set(static_cast<std::remove_cvref_t<decltype(m.flags.get().value())>>(128));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(2));
            m.short_sale_test.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_test.get().value())>>(0));
            m.halted.set(static_cast<std::remove_cvref_t<decltype(m.halted.get().value())>>('T'));
            m.operational_halt.set(static_cast<std::remove_cvref_t<decltype(m.operational_halt.get().value())>>('N'));
            m.retail_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>>(' '));
            m.number_prefix.set(static_cast<std::remove_cvref_t<decltype(m.number_prefix.get().value())>>(671));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'K'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('K'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZIEXT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('2'));   // unstated: an order asking for nothing more
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('i'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg_fixing.set(static_cast<std::remove_cvref_t<decltype(m.peg_fixing.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.minimum_method.set(static_cast<std::remove_cvref_t<decltype(m.minimum_method.get().value())>>('C'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: board 'L', phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>('L'));
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Cancel Order Message on Ipc: order_id 1, symbol 'ZIEXT'
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZIEXT"});
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Quote Update Message Tops published, in the order said.
        auto tops_quote_update_message = said(heard.tops, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(tops_ns::message_type::enum_type::quote_update_message); });
        BOOST_REQUIRE_EQUAL(tops_quote_update_message.size(), 5u);
        {
            const auto* m = tops_ns::quote_update_message::parse(reinterpret_cast<std::byte*>(tops_quote_update_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.symbol.get_trimmed().value(), std::string_view("ZEXIT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.ask_size.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_symbol_availability()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_market_session()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = tops_ns::quote_update_message::parse(reinterpret_cast<std::byte*>(tops_quote_update_message[1].data()));
            BOOST_CHECK_EQUAL(m->fields.symbol.get_trimmed().value(), std::string_view("ZIEXT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.ask_size.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_symbol_availability()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_market_session()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = tops_ns::quote_update_message::parse(reinterpret_cast<std::byte*>(tops_quote_update_message[2].data()));
            BOOST_CHECK_EQUAL(m->fields.symbol.get_trimmed().value(), std::string_view("ZXIET"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.ask_size.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_symbol_availability()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_market_session()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = tops_ns::quote_update_message::parse(reinterpret_cast<std::byte*>(tops_quote_update_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.ask_size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_symbol_availability()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_market_session()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = tops_ns::quote_update_message::parse(reinterpret_cast<std::byte*>(tops_quote_update_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.ask_size.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_symbol_availability()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quote_update_flags.has_market_session()), static_cast<std::int64_t>(0LL));
        }
    });
}

