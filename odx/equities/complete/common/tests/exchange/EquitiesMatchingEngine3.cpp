// The exchange tests of ouch_rejected_minimum, ouch_canceled, ouch_order_replaced, as Odx.OdxEquities.Equities.MatchingEngine.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform ouch_rejected_minimum: DayOrderNamingAMinimumIsRejectedInvalidMinimumQuantity
// Says (transform ouch_rejected_minimum): "Non zero values are only supported for immediate orders" (6.1)
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedMinimumDayOrderNamingAMinimumIsRejectedInvalidMinimumQuantity) {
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
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000, minimum_quantity 100
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.minimum_quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.minimum_quantity.get().value())>>(100));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'N');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_canceled: PostOnlyReplacementThatWouldTradeCancelsTheOrder
// Says (transform ouch_canceled): The order a post-only replace is for, which the replacement would have traded as it arrived, is canceled D, "Invalid display type"
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledPostOnlyReplacementThatWouldTradeCancelsTheOrder) {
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
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 9990
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(9990));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_6_taker1 = taker1_sent.size();
        // Send Replace Order Message as TAKER1 on Ouch: existing_order_token 1, replacement_order_token 2, quantity 100, price 10000, time_in_force 99999, display 'P'
        {
            entry::replace_order_message m{};
            m.fields.existing_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.existing_order_token.get().value())>>(1));
            m.fields.replacement_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.replacement_order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('P'));
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_canceled_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(taker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(taker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'D');
        }
        // No Order Executed Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_6_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); }).size(), 0u);
        // No Order Replaced Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_6_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); }).size(), 0u);
    });
}

// transform ouch_canceled: CancelGivesUpWhatIsLeftOfTheOrder
// Says (transform ouch_canceled): "U, User requested the order to be canceled. Sent in response to a Cancel Order Message"
// Says (transform ouch_canceled): Its Decrement Quantity is the "Number of shares decremented from the order"
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledCancelGivesUpWhatIsLeftOfTheOrder) {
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
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 300, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(300));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(200LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'U');
        }
    });
}

// transform ouch_canceled: SecondCancelIsSilentlyIgnored
// Says (transform ouch_canceled): superfluous Cancel Order Messages are silently ignored
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledSecondCancelIsSilentlyIgnored) {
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
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform ouch_canceled: CancelIsTakenInAHaltAndAfterTheClose
// Judgement (transform ouch_canceled): A cancel is taken in every phase of the day, outside market hours and while the orderbook is suspended among them: the order leaves the book
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledCancelIsTakenInAHaltAndAfterTheClose) {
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
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10010
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10010));
            m.fields.order_token.set(2);   // the client's own reference, its second order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'R'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 2, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_order_canceled_message.size(), 2u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'U');
        }
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'U');
        }
    });
}

// transform ouch_order_replaced: ReplaceQuantityCountsTheWholeOrderChain
// Says (transform ouch_order_replaced): Its Quantity is the "Total number of shares outstanding", what the replace leaves open.
// Says (transform ouch_replace_order): Its Quantity is the "Total number of shares for the entire order chain", so what it leaves open is that less what the chain has executed.
BOOST_AUTO_TEST_CASE(VerifyOuchOrderReplacedReplaceQuantityCountsTheWholeOrderChain) {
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
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 400, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(400));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Replace Order Message as MAKER1 on Ouch: existing_order_token 1, replacement_order_token 2, quantity 400, price 10010, time_in_force 99999
        {
            entry::replace_order_message m{};
            m.fields.existing_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.existing_order_token.get().value())>>(1));
            m.fields.replacement_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.replacement_order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(400));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10010));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Replaced Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_replaced_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); });
        BOOST_REQUIRE_EQUAL(maker1_order_replaced_message.size(), 1u);
        {
            const auto* m = entry::order_replaced_message::parse(reinterpret_cast<std::byte*>(maker1_order_replaced_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.replacement_order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(300LL));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10010LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_order_token.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

