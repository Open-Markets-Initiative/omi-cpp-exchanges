// The exchange tests of Lseg.Lse.Equities.Basic.v20260727.MatchingEngine.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform native_rejected: TimeInForceNotRunIsRefusedByTheEngine
// Says (transform native_rejected): FOK orders disabled for instrument
// Says (transform native_rejected): Invalid TIF (not allowed for the session)
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedTimeInForceNotRunIsRefusedByTheEngine) {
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'F1', instrument_id 1, order_type 2, tif 4, side 1, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"F1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(4));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'F2', instrument_id 1, order_type 2, tif 52, side 1, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"F2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(52));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("F1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1518LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.app_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sequence_no.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("F2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1515LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.app_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sequence_no.get().value()), static_cast<std::int64_t>(2LL));
        }
    });
}

// transform native_rejected: MarketOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Market orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedMarketOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 1, tif 0, side 1, order_qty 100, display_qty 100
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(1));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1403LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: StopOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Stop orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedStopOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 3, tif 0, side 1, order_qty 100, display_qty 100, stop_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(3));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.stop_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.stop_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1404LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: StopLimitOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Stop limit orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedStopLimitOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 4, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000, stop_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(4));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            m.fields.stop_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.stop_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(111421LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: PeggedOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Pegged Orders are not allowed
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedPeggedOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000, new_order_order_sub_type 5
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
            m.fields.new_order_order_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.new_order_order_sub_type.get().value())>>(5));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(140252LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: RandomPeakOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Iceberg orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedRandomPeakOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 20, limit_price 1000000000, new_order_order_sub_type 51
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(20));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            m.fields.new_order_order_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.new_order_order_sub_type.get().value())>>(51));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1105LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: OffsetOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Offset orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedOffsetOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 0, new_order_order_sub_type 55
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
            m.fields.new_order_order_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.new_order_order_sub_type.get().value())>>(55));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(111529LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: IcebergOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Iceberg orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedIcebergOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 20, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(20));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1105LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: HiddenOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Fully hidden orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedHiddenOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 0, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(0));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1106LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: NamedOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Named orders disabled for instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedNamedOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000, anonymity 1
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
            m.fields.anonymity.set(static_cast<std::remove_cvref_t<decltype(m.fields.anonymity.get().value())>>(1));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1907LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_rejected: PassiveOnlyOrderIsRefusedAndTakesNothing
// Says (transform native_rejected): Passive Only Orders Disabled for Instrument
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedPassiveOnlyOrderIsRefusedAndTakesNothing) {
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
        const std::size_t before_3_gtp = heard.gtp.size();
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000, passive_only_order 100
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
            m.fields.passive_only_order.set(static_cast<std::remove_cvref_t<decltype(m.fields.passive_only_order.get().value())>>(100));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(8LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(111906LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform native_cancel_unknown: CancelOfAnotherUsersOrderIsRejected
// Says (transform native_cancel_unknown): If an Order Cancel Request is submitted by another user, the cancel request will be rejected
BOOST_AUTO_TEST_CASE(VerifyNativeCancelUnknownCancelOfAnotherUsersOrderIsRejected) {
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

        // Send Order Cancel Request Message as TAKER1 on Ntgi: client_order_id 'X1', original_client_order_id 'S1', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"X1"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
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
        // Every Order Cancel Reject Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_order_cancel_reject_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('9'); });
        BOOST_REQUIRE_EQUAL(taker1_order_cancel_reject_message.size(), 1u);
        {
            const auto* m = entry::order_cancel_reject_message::parse(reinterpret_cast<std::byte*>(taker1_order_cancel_reject_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("X1"));
            BOOST_REQUIRE(m->fields.order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.order_id.get_trimmed().value(), std::string_view("NONE"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cancel_reject_reason.get().value()), static_cast<std::int64_t>(2000LL));
        }
    });
}

// transform native_cancel_unknown: FormerReferenceOfACancelledOrderIsUnknown
// Says (transform native_cancel_unknown): which requires a chaining through cancel/replace requests and cancel requests
BOOST_AUTO_TEST_CASE(VerifyNativeCancelUnknownFormerReferenceOfACancelledOrderIsUnknown) {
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
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 60, display_qty 60, limit_price 1000000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(60));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(60));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Request Message as MAKER1 on Ntgi: client_order_id 'C1', original_client_order_id 'S2', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"C1"});
            m.fields.original_client_order_id.set(std::string_view{"S2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Request Message as MAKER1 on Ntgi: client_order_id 'C2', original_client_order_id 'S1', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"C2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(60LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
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
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("C2"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cancel_reject_reason.get().value()), static_cast<std::int64_t>(2000LL));
            BOOST_REQUIRE(m->fields.order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.order_id.get_trimmed().value(), std::string_view("NONE"));
        }
    });
}

// transform native_reject_order_type: UndefinedOrderTypeIsRejectedByTheGateway
// Says (transform native_reject_order_type): If the value is out of range from the defined set of values, reject the message
BOOST_AUTO_TEST_CASE(VerifyNativeRejectOrderTypeUndefinedOrderTypeIsRejectedByTheGateway) {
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
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 9, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(9));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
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
            BOOST_CHECK_EQUAL(m->fields.reject_reason.get_trimmed().value(), std::string_view("Order Type"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.rejected_message_type.get().value()), 'D');
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
        }
        // No Execution Report Message TAKER1 was told on Ntgi from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_1_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); }).size(), 0u);
    });
}

// transform native_reject_order_sub_type: UndefinedOrderSubTypeIsRejectedByTheGateway
// Says (transform native_reject_order_sub_type): If the value is out of range from the defined set of values, reject the message
BOOST_AUTO_TEST_CASE(VerifyNativeRejectOrderSubTypeUndefinedOrderSubTypeIsRejectedByTheGateway) {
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
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000, new_order_order_sub_type 9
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
            m.fields.new_order_order_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.new_order_order_sub_type.get().value())>>(9));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Reject Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_reject_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('3'); });
        BOOST_REQUIRE_EQUAL(taker1_reject_message.size(), 1u);
        {
            const auto* m = entry::reject_message::parse(reinterpret_cast<std::byte*>(taker1_reject_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.reject_code.get().value()), static_cast<std::int64_t>(9901LL));
            BOOST_REQUIRE(m->fields.reject_reason.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.reject_reason.get_trimmed().value(), std::string_view("Order Sub Type"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.rejected_message_type.get().value()), 'D');
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
        }
        // No Execution Report Message TAKER1 was told on Ntgi from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_1_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); }).size(), 0u);
    });
}

