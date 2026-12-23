// The exchange tests of Lseg.Lse.Equities.Basic.v20260727.MatchingEngine.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform native_reject_anonymity: UndefinedAnonymityIsRejectedByTheGateway
// Says (transform native_reject_anonymity): If the value is out of range from the defined set of values, reject the message
BOOST_AUTO_TEST_CASE(VerifyNativeRejectAnonymityUndefinedAnonymityIsRejectedByTheGateway) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        const std::size_t before_1_taker1 = taker1_sent.size();
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000, anonymity 9
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            m.fields.anonymity.set(static_cast<std::remove_cvref_t<decltype(m.fields.anonymity.get().value())>>(9));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Reject Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_reject_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('3'); });
        BOOST_REQUIRE_EQUAL(taker1_reject_message.size(), 1u);
        {
            const auto* m = entry::reject_message::parse(reinterpret_cast<std::byte*>(taker1_reject_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.reject_code.get().value()), static_cast<std::int64_t>(9901LL));
            BOOST_REQUIRE(m->fields.reject_reason.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.reject_reason.get_trimmed().value(), std::string_view("Anonymity"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.rejected_message_type.get().value()), 'D');
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
        }
        // No Execution Report Message TAKER1 was told on Ntgi from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_1_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); }).size(), 0u);
    });
}

// transform native_reject_order_qty: OrderForNothingIsRejectedByTheGateway
// Says (transform native_reject_order_qty): The value has to be greater than zero (>0). Otherwise reject the message
BOOST_AUTO_TEST_CASE(VerifyNativeRejectOrderQtyOrderForNothingIsRejectedByTheGateway) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        const std::size_t before_1_taker1 = taker1_sent.size();
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 0, display_qty 0, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(0));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(0));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Reject Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_reject_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('3'); });
        BOOST_REQUIRE_EQUAL(taker1_reject_message.size(), 1u);
        {
            const auto* m = entry::reject_message::parse(reinterpret_cast<std::byte*>(taker1_reject_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.reject_code.get().value()), static_cast<std::int64_t>(9901LL));
            BOOST_REQUIRE(m->fields.reject_reason.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.reject_reason.get_trimmed().value(), std::string_view("Order Qty"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.rejected_message_type.get().value()), 'D');
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
        }
        // No Execution Report Message TAKER1 was told on Ntgi from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_1_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); }).size(), 0u);
    });
}

// transform native_reject_limit_price: LimitOrderAtNoPriceIsRejectedByTheGateway
// Says (transform native_reject_limit_price): The value has to be greater than zero (>0) if Order Type is Limit or Stop Limit. Otherwise reject the message
BOOST_AUTO_TEST_CASE(VerifyNativeRejectLimitPriceLimitOrderAtNoPriceIsRejectedByTheGateway) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        const std::size_t before_1_taker1 = taker1_sent.size();
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 0
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(0));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Reject Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_reject_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('3'); });
        BOOST_REQUIRE_EQUAL(taker1_reject_message.size(), 1u);
        {
            const auto* m = entry::reject_message::parse(reinterpret_cast<std::byte*>(taker1_reject_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.reject_code.get().value()), static_cast<std::int64_t>(9901LL));
            BOOST_REQUIRE(m->fields.reject_reason.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.reject_reason.get_trimmed().value(), std::string_view("Limit Price"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.rejected_message_type.get().value()), 'D');
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
        }
        // No Execution Report Message TAKER1 was told on Ntgi from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_1_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); }).size(), 0u);
    });
}

// transform native_reject_stop_limit_price: StopLimitOrderAtNoPriceIsRejectedByTheGateway
// Says (transform native_reject_stop_limit_price): The value has to be greater than zero (>0) if Order Type is Limit or Stop Limit. Otherwise reject the message
BOOST_AUTO_TEST_CASE(VerifyNativeRejectStopLimitPriceStopLimitOrderAtNoPriceIsRejectedByTheGateway) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        const std::size_t before_1_taker1 = taker1_sent.size();
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 4, tif 0, side 1, order_qty 100, display_qty 100, limit_price 0, stop_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(4));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(0));
            m.fields.stop_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.stop_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Reject Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_reject_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('3'); });
        BOOST_REQUIRE_EQUAL(taker1_reject_message.size(), 1u);
        {
            const auto* m = entry::reject_message::parse(reinterpret_cast<std::byte*>(taker1_reject_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.reject_code.get().value()), static_cast<std::int64_t>(9901LL));
            BOOST_REQUIRE(m->fields.reject_reason.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.reject_reason.get_trimmed().value(), std::string_view("Limit Price"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.rejected_message_type.get().value()), 'D');
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
        }
        // No Execution Report Message TAKER1 was told on Ntgi from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_1_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); }).size(), 0u);
    });
}

// transform native_reject_replace_order_qty: AmendmentToNothingIsRejectedByTheGateway
// Says (transform native_reject_replace_order_qty): The value has to be greater than zero (>0). Otherwise reject the message
BOOST_AUTO_TEST_CASE(VerifyNativeRejectReplaceOrderQtyAmendmentToNothingIsRejectedByTheGateway) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 0, display_qty 0, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(0));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(0));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Request Message as MAKER1 on Ntgi: client_order_id 'C1', original_client_order_id 'S1', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"C1"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("C1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '4');
        }
        // Every Reject Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_reject_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('3'); });
        BOOST_REQUIRE_EQUAL(maker1_reject_message.size(), 1u);
        {
            const auto* m = entry::reject_message::parse(reinterpret_cast<std::byte*>(maker1_reject_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.reject_code.get().value()), static_cast<std::int64_t>(1000LL));
            BOOST_REQUIRE(m->fields.reject_reason.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.reject_reason.get_trimmed().value(), std::string_view("Order Quantity"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.rejected_message_type.get().value()), 'G');
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
        }
    });
}

// transform native_replace_rejected: AmendmentAtNoPriceIsRefusedAndItsOrderStands
// Says (transform native_replace_rejected): Invalid limit price (< minimum price)
BOOST_AUTO_TEST_CASE(VerifyNativeReplaceRejectedAmendmentAtNoPriceIsRefusedAndItsOrderStands) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 900000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(900000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 100, display_qty 100, limit_price 0
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(0));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_7_gtp = heard.gtp.size();
        // Send Order Cancel Request Message as MAKER1 on Ntgi: client_order_id 'C1', original_client_order_id 'S1', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"C1"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("C1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '4');
        }
        // Every Order Cancel Reject Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_order_cancel_reject_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('9'); });
        BOOST_REQUIRE_EQUAL(maker1_order_cancel_reject_message.size(), 1u);
        {
            const auto* m = entry::order_cancel_reject_message::parse(reinterpret_cast<std::byte*>(maker1_order_cancel_reject_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cancel_reject_reason.get().value()), static_cast<std::int64_t>(1204LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_7_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_replace_rejected: AmendmentHidingAPartOfItsOrderIsRefused
// Says (transform native_replace_rejected): Iceberg orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeReplaceRejectedAmendmentHidingAPartOfItsOrderIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 100, display_qty 20, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(20));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Request Message as MAKER1 on Ntgi: client_order_id 'C1', original_client_order_id 'S1', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"C1"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("C1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '4');
        }
        // Every Order Cancel Reject Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_order_cancel_reject_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('9'); });
        BOOST_REQUIRE_EQUAL(maker1_order_cancel_reject_message.size(), 1u);
        {
            const auto* m = entry::order_cancel_reject_message::parse(reinterpret_cast<std::byte*>(maker1_order_cancel_reject_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cancel_reject_reason.get().value()), static_cast<std::int64_t>(1105LL));
        }
    });
}

// transform native_replace_rejected: AmendmentBelowTheFilledQuantityIsRefusedAndItsOrderStands
// Says (transform native_replace_rejected): Invalid order quantity (less than filled quantity)
BOOST_AUTO_TEST_CASE(VerifyNativeReplaceRejectedAmendmentBelowTheFilledQuantityIsRefusedAndItsOrderStands) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 30, display_qty 30, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(30));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(30));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B2', instrument_id 1, order_type 2, tif 0, side 1, order_qty 60, display_qty 60, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(60));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(60));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 3u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(60LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 4u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Order Cancel Reject Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_order_cancel_reject_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('9'); });
        BOOST_REQUIRE_EQUAL(maker1_order_cancel_reject_message.size(), 1u);
        {
            const auto* m = entry::order_cancel_reject_message::parse(reinterpret_cast<std::byte*>(maker1_order_cancel_reject_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cancel_reject_reason.get().value()), static_cast<std::int64_t>(3000LL));
        }
    });
}

// transform native_replace_rejected: AmendmentAfterItsOrdersLastFillIsRejected
// Says (transform native_replace_rejected): Order not found (too late to cancel or unknown order)
BOOST_AUTO_TEST_CASE(VerifyNativeReplaceRejectedAmendmentAfterItsOrdersLastFillIsRejected) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 150, display_qty 150, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(150));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(150));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 4u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Order Cancel Reject Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_order_cancel_reject_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('9'); });
        BOOST_REQUIRE_EQUAL(maker1_order_cancel_reject_message.size(), 1u);
        {
            const auto* m = entry::order_cancel_reject_message::parse(reinterpret_cast<std::byte*>(maker1_order_cancel_reject_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cancel_reject_reason.get().value()), static_cast<std::int64_t>(2000LL));
        }
    });
}

// transform native_replace_rejected: RefusedAmendmentIsAnsweredAsItselfWhenACancelFollows
// Says (transform native_replace_rejected): Invalid order quantity (less than filled quantity)
BOOST_AUTO_TEST_CASE(VerifyNativeReplaceRejectedRefusedAmendmentIsAnsweredAsItselfWhenACancelFollows) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 30, display_qty 30, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(30));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(30));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Request Message as MAKER1 on Ntgi: client_order_id 'C1', original_client_order_id 'S1', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"C1"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 5u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(60LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[4].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("C1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '4');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Order Cancel Reject Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_order_cancel_reject_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('9'); });
        BOOST_REQUIRE_EQUAL(maker1_order_cancel_reject_message.size(), 1u);
        {
            const auto* m = entry::order_cancel_reject_message::parse(reinterpret_cast<std::byte*>(maker1_order_cancel_reject_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cancel_reject_reason.get().value()), static_cast<std::int64_t>(3000LL));
        }
    });
}

// transform native_replaced: AmendmentAfterAPartFillLeavesWhatItsOrderHasNotExecuted
// Says (transform native_replaced): Invalid order quantity (less than filled quantity)
BOOST_AUTO_TEST_CASE(VerifyNativeReplacedAmendmentAfterAPartFillLeavesWhatItsOrderHasNotExecuted) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 80, display_qty 80, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(80));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(80));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B2', instrument_id 1, order_type 2, tif 0, side 1, order_qty 60, display_qty 60, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(60));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(60));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 4u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(60LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '5');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.display_qty.get().value()), static_cast<std::int64_t>(40LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 4u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(20LL));
        }
    });
}

// transform native_replaced: LoweredOrderKeepsItsPlace
// Says (transform native_replaced): No impact
BOOST_AUTO_TEST_CASE(VerifyNativeReplacedLoweredOrderKeepsItsPlace) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 50, display_qty 50, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(50));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(50));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S2', instrument_id 1, order_type 2, tif 0, side 2, order_qty 50, display_qty 50, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(50));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(50));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S3', original_client_order_id 'S1', instrument_id 1, order_qty 30, display_qty 30, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S3"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(30));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(30));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 30, display_qty 30, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(30));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(30));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 4u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S3"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '5');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S3"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform native_replaced: RaisedOrderLosesItsPlace
// Says (transform native_replaced): Loses time priority
BOOST_AUTO_TEST_CASE(VerifyNativeReplacedRaisedOrderLosesItsPlace) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 50, display_qty 50, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(50));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(50));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S2', instrument_id 1, order_type 2, tif 0, side 2, order_qty 50, display_qty 50, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(50));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(50));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S3', original_client_order_id 'S1', instrument_id 1, order_qty 70, display_qty 70, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S3"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(70));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(70));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 50, display_qty 50, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(50));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(50));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 4u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S3"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '5');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(70LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform native_replaced: CrossingAmendmentIsReplacedThenTrades
// Says (transform native_replaced): An accepted order price amendment would lead to a persistent order to re-aggress the order book
BOOST_AUTO_TEST_CASE(VerifyNativeReplacedCrossingAmendmentIsReplacedThenTrades) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 990000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(990000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 100, display_qty 100, limit_price 980000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(980000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(990000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 3u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '5');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(990000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform native_replaced: AmendmentCrossingAFillLeavesItsTotalLessWhatWasExecuted
// Says (transform native_replaced): Invalid order quantity (less than filled quantity)
BOOST_AUTO_TEST_CASE(VerifyNativeReplacedAmendmentCrossingAFillLeavesItsTotalLessWhatWasExecuted) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_login{};
        maker1_login.fields.user_name.set("MAKER1");
        maker1_login.fields.password.set("maker001");
        ntgi_pool1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 80, display_qty 80, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(80));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(80));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ntgi_pool1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message taker1_login{};
        taker1_login.fields.user_name.set("TAKER1");
        taker1_login.fields.password.set("taker001");
        ntgi_pool1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(taker1_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(taker1_answer(0))->fields.reject_code.get().value()), 0u);

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B2', instrument_id 1, order_type 2, tif 0, side 1, order_qty 60, display_qty 60, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(60));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(60));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 6u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(60LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[4].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '5');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(40LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[5].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(20LL));
        }
    });
}

