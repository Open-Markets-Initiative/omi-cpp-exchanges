// The exchange tests of ouch_rejected_quantity, ouch_rejected_price, ouch_rejected_time_in_force, ouch_rejected_side, ouch_rejected_symbol, as Nasdaq.NsmEquities.Equities.Basic.Ouch.Gateway.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform ouch_rejected_quantity: QuantityAboveItsRangeIsRejected
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedQuantityQuantityAboveItsRangeIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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

        const std::size_t before_1_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 1000000, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(1000000));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Rejected Order Message MAKER1 was told on Ouch, in the order said.
        auto maker1_rejected_order_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_rejected_order_message.size(), 1u);
        {
            const auto* m = entry::rejected_order_message::parse(reinterpret_cast<std::byte*>(maker1_rejected_order_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.rejected_order_reason.get().value()), static_cast<std::int64_t>(19LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_1_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected_quantity: QuantityBelowItsRangeIsRejected
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedQuantityQuantityBelowItsRangeIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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

        const std::size_t before_1_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 0, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Rejected Order Message MAKER1 was told on Ouch, in the order said.
        auto maker1_rejected_order_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_rejected_order_message.size(), 1u);
        {
            const auto* m = entry::rejected_order_message::parse(reinterpret_cast<std::byte*>(maker1_rejected_order_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.rejected_order_reason.get().value()), static_cast<std::int64_t>(19LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_1_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected_price: PriceAboveItsRangeIsRejected
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedPricePriceAboveItsRangeIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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

        const std::size_t before_1_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 1999999901, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(1999999901));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Rejected Order Message MAKER1 was told on Ouch, in the order said.
        auto maker1_rejected_order_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_rejected_order_message.size(), 1u);
        {
            const auto* m = entry::rejected_order_message::parse(reinterpret_cast<std::byte*>(maker1_rejected_order_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.rejected_order_reason.get().value()), static_cast<std::int64_t>(29LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_1_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected_time_in_force: TimeInForceNoneOfItsValuesIsRejected
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedTimeInForceTimeInForceNoneOfItsValuesIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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

        const std::size_t before_1_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force 'A'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('A'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Rejected Order Message MAKER1 was told on Ouch, in the order said.
        auto maker1_rejected_order_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_rejected_order_message.size(), 1u);
        {
            const auto* m = entry::rejected_order_message::parse(reinterpret_cast<std::byte*>(maker1_rejected_order_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.rejected_order_reason.get().value()), static_cast<std::int64_t>(15LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_1_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected_side: SideNoneOfItsValuesIsRejected
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedSideSideNoneOfItsValuesIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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

        const std::size_t before_1_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: side 'A', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('A'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Rejected Order Message MAKER1 was told on Ouch, in the order said.
        auto maker1_rejected_order_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_rejected_order_message.size(), 1u);
        {
            const auto* m = entry::rejected_order_message::parse(reinterpret_cast<std::byte*>(maker1_rejected_order_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.rejected_order_reason.get().value()), static_cast<std::int64_t>(9LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_1_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected_symbol: SymbolNotListedIsRejected
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedSymbolSymbolNotListedIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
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

        const std::size_t before_1_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZZZZZZZZ', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZZZZZZZZ"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Rejected Order Message MAKER1 was told on Ouch, in the order said.
        auto maker1_rejected_order_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_rejected_order_message.size(), 1u);
        {
            const auto* m = entry::rejected_order_message::parse(reinterpret_cast<std::byte*>(maker1_rejected_order_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.rejected_order_reason.get().value()), static_cast<std::int64_t>(23LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_1_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

