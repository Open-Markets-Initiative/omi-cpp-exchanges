// The exchange tests of ouch_rejected_replace_quantity, ouch_rejected_replace_time_in_force, ouch_replaced, ouch_replace_order, ouch_canceled, ouch_cancel_order, ouch_executed_aggressor, ouch_eliminated, ouch_eliminated_market, ouch_enter_order, as Nasdaq.NsmEquities.Equities.Basic.Ouch.Gateway.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform ouch_rejected_replace_quantity: ReplaceOfAMillionSharesCancelsItsOrder
// Says (transform ouch_rejected_replace_quantity): If the order for the existing Order UserRefNum is live but the details of the replace are invalid
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedReplaceQuantityReplaceOfAMillionSharesCancelsItsOrder) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_3_maker1 = maker1_sent.size();
        // Send Replace Order Message as MAKER1 on Ouch: orig_user_ref_num 1, quantity 1000000, price 100000, time_in_force '0'
        {
            entry::replace_order_message m{};
            m.fields.orig_user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.orig_user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(1000000));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0', user_ref_num 2
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.user_ref_num.get().value())>>(2));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 2u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'U');
        }
        // No Rejected Order Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_3_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); }).size(), 0u);
        // No Replaced Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_3_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); }).size(), 0u);
    });
}

// transform ouch_rejected_replace_quantity: ReplaceOfNoSharesCancelsItsOrder
// Says (transform ouch_rejected_replace_quantity): If the order for the existing Order UserRefNum is live but the details of the replace are invalid
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedReplaceQuantityReplaceOfNoSharesCancelsItsOrder) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_3_maker1 = maker1_sent.size();
        // Send Replace Order Message as MAKER1 on Ouch: orig_user_ref_num 1, quantity 0, price 100000, time_in_force '0'
        {
            entry::replace_order_message m{};
            m.fields.orig_user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.orig_user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0', user_ref_num 2
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.user_ref_num.get().value())>>(2));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 2u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'U');
        }
        // No Rejected Order Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_3_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); }).size(), 0u);
        // No Replaced Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_3_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); }).size(), 0u);
    });
}

// transform ouch_rejected_replace_time_in_force: ReplaceOfATimeInForceNotRunIsRejectedAndItsOrderStands
// Judgement (transform ouch_rejected_time_in_force): a replace stating one leaves its order standing
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedReplaceTimeInForceReplaceOfATimeInForceNotRunIsRejectedAndItsOrderStands) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_3_maker1 = maker1_sent.size();
        // Send Replace Order Message as MAKER1 on Ouch: orig_user_ref_num 1, quantity 200, price 100000, time_in_force '5'
        {
            entry::replace_order_message m{};
            m.fields.orig_user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.orig_user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(200));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('5'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: user_ref_num 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Rejected Order Message MAKER1 was told on Ouch, in the order said.
        auto maker1_rejected_order_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_rejected_order_message.size(), 1u);
        {
            const auto* m = entry::rejected_order_message::parse(reinterpret_cast<std::byte*>(maker1_rejected_order_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.rejected_order_reason.get().value()), static_cast<std::int64_t>(15LL));
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'U');
        }
        // No Replaced Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_3_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); }).size(), 0u);
    });
}

// transform ouch_replaced: ReplaceIsToldWithWhatItsOrderWasEnteredWith
// Says (transform ouch_replaced): The data fields from the Replace Order Message are echoed back in this message
BOOST_AUTO_TEST_CASE(VerifyOuchReplacedReplaceIsToldWithWhatItsOrderWasEnteredWith) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Replace Order Message as MAKER1 on Ouch: orig_user_ref_num 1, quantity 200, price 105000, time_in_force '0'
        {
            entry::replace_order_message m{};
            m.fields.orig_user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.orig_user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(200));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(105000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: user_ref_num 2, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.user_ref_num.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Replaced Message MAKER1 was told on Ouch, in the order said.
        auto maker1_replaced_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); });
        BOOST_REQUIRE_EQUAL(maker1_replaced_message.size(), 1u);
        {
            const auto* m = entry::replaced_message::parse(reinterpret_cast<std::byte*>(maker1_replaced_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.orig_user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(200LL));
            BOOST_REQUIRE(m->fields.symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.symbol.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(105000LL));
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(200LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'U');
        }
    });
}

// transform ouch_replace_order: ReplaceAfterAPartFillLeavesWhatTheChainHasNotExecuted
// Says (transform ouch_replace_order): Total number of shares liable, inclusive of previous executions
BOOST_AUTO_TEST_CASE(VerifyOuchReplaceOrderReplaceAfterAPartFillLeavesWhatTheChainHasNotExecuted) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'S', quantity 40, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(40));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Replace Order Message as MAKER1 on Ouch: orig_user_ref_num 1, quantity 100, price 90000, time_in_force '0'
        {
            entry::replace_order_message m{};
            m.fields.orig_user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.orig_user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(90000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: user_ref_num 2, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.user_ref_num.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), 'A');
        }
        // Every Replaced Message MAKER1 was told on Ouch, in the order said.
        auto maker1_replaced_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); });
        BOOST_REQUIRE_EQUAL(maker1_replaced_message.size(), 1u);
        {
            const auto* m = entry::replaced_message::parse(reinterpret_cast<std::byte*>(maker1_replaced_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.orig_user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'U');
        }
    });
}

// transform ouch_canceled: CancelGivesUpWhatItsOrderHasOpen
// Says (transform ouch_cancel_order): zero cancels the whole order
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledCancelGivesUpWhatItsOrderHasOpen) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'S', quantity 40, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(40));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: user_ref_num 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), 'A');
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'U');
        }
    });
}

// transform ouch_cancel_order: CancelToASmallerSizeIsNotAnswered
// Judgement (transform ouch_cancel_order): asks for a partial cancel, which the basic exchange does not make
BOOST_AUTO_TEST_CASE(VerifyOuchCancelOrderCancelToASmallerSizeIsNotAnswered) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_3_maker1 = maker1_sent.size();
        // Send Cancel Order Message as MAKER1 on Ouch: user_ref_num 1, quantity 50
        {
            entry::cancel_order_message m{};
            m.fields.user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(50));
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), 'A');
        }
        // No Canceled Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_3_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); }).size(), 0u);
    });
}

// transform ouch_executed_aggressor: FillIsToldToBothOrders
// Judgement (transform ouch_executed_resting): the resting one added the liquidity
BOOST_AUTO_TEST_CASE(VerifyOuchExecutedAggressorFillIsToldToBothOrders) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), 'A');
        }
        // Every Order Executed Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_executed_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(taker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), 'R');
        }
    });
}

// transform ouch_eliminated: ImmediateOrCancelIsCanceledOfWhatItDoesNotTrade
// Says (transform ouch_eliminated): Immediate or Cancel
BOOST_AUTO_TEST_CASE(VerifyOuchEliminatedImmediateOrCancelIsCanceledOfWhatItDoesNotTrade) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'S', quantity 40, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(40));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '3'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('3'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_accepted_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(taker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(taker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), 'R');
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'I');
        }
    });
}

// transform ouch_eliminated_market: MarketOrderIsCanceledOfWhatItDoesNotTrade
// Judgement (transform ouch_eliminated_market): the simulator's choice, which Nasdaq's documents here do not state
BOOST_AUTO_TEST_CASE(VerifyOuchEliminatedMarketMarketOrderIsCanceledOfWhatItDoesNotTrade) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'S', quantity 40, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(40));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 2147483647, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(2147483647));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_accepted_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(taker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(taker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), 'R');
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'Z');
        }
    });
}

// transform ouch_enter_order: DeclaredEnterOrderMessageIsTaken
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderDeclaredEnterOrderMessageIsTaken) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform ouch_enter_order: AnUnknownOptionIsIgnored
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderAnUnknownOptionIsIgnored) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.appendage_length.set(3);   // the length it states of its options
            constexpr std::uint8_t options[] = { 0x02, 0x01, 0x41 };
            std::copy(std::begin(options), std::end(options), reinterpret_cast<std::uint8_t*>(m.tail));
            m.header.packet_length.set(static_cast<std::remove_cvref_t<decltype(m.header.packet_length.get().value())>>(m.header.packet_length.get().value() + sizeof options));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform ouch_enter_order: AnOptionOfABadLengthIsIgnored
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderAnOptionOfABadLengthIsIgnored) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.appendage_length.set(7);   // the length it states of its options
            constexpr std::uint8_t options[] = { 0x06, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00 };
            std::copy(std::begin(options), std::end(options), reinterpret_cast<std::uint8_t*>(m.tail));
            m.header.packet_length.set(static_cast<std::remove_cvref_t<decltype(m.header.packet_length.get().value())>>(m.header.packet_length.get().value() + sizeof options));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform ouch_enter_order: OptionsItsLengthLeavesOutIsIgnored
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderOptionsItsLengthLeavesOutIsIgnored) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.appendage_length.set(0);   // the length it states of its options
            constexpr std::uint8_t options[] = { 0x02, 0x01, 0x41 };
            std::copy(std::begin(options), std::end(options), reinterpret_cast<std::uint8_t*>(m.tail));
            m.header.packet_length.set(static_cast<std::remove_cvref_t<decltype(m.header.packet_length.get().value())>>(m.header.packet_length.get().value() + sizeof options));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform ouch_enter_order: ALengthPastItsEndIsIgnored
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderALengthPastItsEndIsIgnored) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '0'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.appendage_length.set(200);   // the length it states of its options
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

