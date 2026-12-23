// The exchange tests of Lseg.Lse.Equities.MatchingEngine.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform gtp_add_market_order: MarketOrderWaitingInACallIsAnAddOrderOfItsType
// Says (transform gtp_add_market_order): its Order Type 1, Market Order
BOOST_AUTO_TEST_CASE(VerifyGtpAddMarketOrderMarketOrderWaitingInACallIsAnAddOrderOfItsType) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 4, side 'B', order_type 'M', quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('M'));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Add Order Incremental Message Gtp published, in the order said.
        auto gtp_add_order_incremental_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::add_order_incremental_message); });
        BOOST_REQUIRE_EQUAL(gtp_add_order_incremental_message.size(), 2u);
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_type.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[1].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
    });
}

// transform gtp_market_order_amended_kept: MarketOrderAmendedInACallIsAMarketOrderStill
// Says (transform gtp_market_order_amended_kept): A Market Order amended while it waits in an auction call is said alike
BOOST_AUTO_TEST_CASE(VerifyGtpMarketOrderAmendedKeptMarketOrderAmendedInACallIsAMarketOrderStill) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 4, order_type 1, tif 0, side 1, order_qty 200, display_qty 200
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(1));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(200));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(200));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as TAKER1 on Ntgi: client_order_id 'B2', original_client_order_id 'B1', instrument_id 4, order_qty 100, display_qty 100
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"B2"});
            m.fields.original_client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Order Cancel Replace Request Message as TAKER1 on Ntgi: client_order_id 'B3', original_client_order_id 'B2', instrument_id 4, order_qty 300, display_qty 300
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"B3"});
            m.fields.original_client_order_id.set(std::string_view{"B2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(300));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(300));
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 4, order_type 2, tif 0, side 2, order_qty 300, display_qty 300, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(300));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(300));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Order Modify Message Gtp published, in the order said.
        auto gtp_order_modify_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_modify_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_modify_message.size(), 2u);
        {
            const auto* m = gtp_ns::order_modify_message::parse(reinterpret_cast<std::byte*>(gtp_order_modify_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_price.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(20000000000LL));
        }
        {
            const auto* m = gtp_ns::order_modify_message::parse(reinterpret_cast<std::byte*>(gtp_order_modify_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_quantity.get().value()), static_cast<std::int64_t>(30000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_price.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(300LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
    });
}

// transform native_expired: MarketOrderIsTakenAndItsRestReportedExpired
// Says (transform native_expired): "Any remainder will be expired"
BOOST_AUTO_TEST_CASE(VerifyNativeExpiredMarketOrderIsTakenAndItsRestReportedExpired) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 4, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 4, order_type 1, tif 0, side 1, order_qty 150, display_qty 150
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(1));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(150));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(150));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 3u);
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(50LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform native_expired: OrderEnteredInTheCrossingIsReportedExpired
// Says (transform native_expired): Expired (end of day)
BOOST_AUTO_TEST_CASE(VerifyNativeExpiredOrderEnteredInTheCrossingIsReportedExpired) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S2', instrument_id 1, order_type 2, tif 0, side 2, order_qty 40, display_qty 40, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'B'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('B'));
            send(sim::IpcType::PhaseRequest, m);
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.waiver_flags_post_trade_flags.has_clse()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1550LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform native_expired: DayOrderLeftIsReportedExpiredAndDeleted
// Says (transform native_expired): Expired at the end of the day on which it was entered
// Says (transform native_expired): Expired (end of day)
BOOST_AUTO_TEST_CASE(VerifyNativeExpiredDayOrderLeftIsReportedExpiredAndDeleted) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'B'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('B'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'X'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
            send(sim::IpcType::PhaseRequest, m);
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
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1550LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        // Every Order Delete Message Gtp published, in the order said.
        auto gtp_order_delete_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_delete_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_delete_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_delete_message::parse(reinterpret_cast<std::byte*>(gtp_order_delete_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
    });
}

// rule ClosingPriceOrdersExpire: OrderEnteredInTheCrossingExpiresAsItEnds
// Says (rule ClosingPriceOrdersExpire): "Any orders entered during CPX session will be expired at the transition to the post close session in line with the Time in Force used."
BOOST_AUTO_TEST_CASE(VerifyClosingPriceOrdersExpireOrderEnteredInTheCrossingExpiresAsItEnds) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 1, side 'S', price 99880000000, quantity 50
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99880000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 1, side 'S', price 99800000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, instrument_id 1, side 'S', price 99800000000, quantity 70
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(70));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 5, replacement_id 5, instrument_id 1, side 'S', price 99800000000, quantity 90
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(90));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'B'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('B'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Cancel Order Message on Ipc: order_id 3, instrument_id 1
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(40LL));
        }
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(90LL));
        }
        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
        }
    });
}

// rule ClosingPriceOrdersExpire: OrderAmendedInTheCrossingStandsWhereItWasEnteredBefore
// Says (rule ClosingPriceOrdersExpire): "Any orders entered during CPX session will be expired at the transition to the post close session in line with the Time in Force used."
BOOST_AUTO_TEST_CASE(VerifyClosingPriceOrdersExpireOrderAmendedInTheCrossingStandsWhereItWasEnteredBefore) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, instrument_id 1, side 'S', price 99880000000, quantity 50
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99880000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Replace Order Message on Ipc: order_id 3, replacement_id 3, instrument_id 1, side 'S', price 99800000000, quantity 50
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        const std::size_t before_9_ipc = heard.ipc.size();
        // Send Phase Request Message on Ipc: phase_change 'B'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('B'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Cancel Order Message on Ipc: order_id 3, instrument_id 1
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
        }
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_9_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

// transform gtp_auction_trade: AuctionIsOneTradeOfAllItExecuted
// Says (transform gtp_auction_trade): 1 Auction Trade – Bulk
// Says (transform gtp_auction_trade): only relevant when Trade Type is 1
BOOST_AUTO_TEST_CASE(VerifyGtpAuctionTradeAuctionIsOneTradeOfAllItExecuted) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 60, display_qty 60, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(60));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(60));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B2', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message Gtp published, in the order said.
        auto gtp_trade_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); });
        BOOST_REQUIRE_EQUAL(gtp_trade_message.size(), 1u);
        {
            const auto* m = gtp_ns::trade_message::parse(reinterpret_cast<std::byte*>(gtp_trade_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_type.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.auction_type.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.auction_type.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.hidden_execution_indicator.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform gtp_auction_trade: AuctionThatExecutesNothingMakesNoTrade
// Says (transform gtp_auction_trade): 1 Auction Trade – Bulk
BOOST_AUTO_TEST_CASE(VerifyGtpAuctionTradeAuctionThatExecutesNothingMakesNoTrade) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 99840000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99840000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 60, display_qty 60, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(60));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(60));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_4_gtp = heard.gtp.size();
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // No Trade Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_4_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); }).size(), 0u);
    });
}

// transform gtp_auction_trade: UncrossingTakesBothOrdersFromTheBook
// Says (transform gtp_auction_trade): 1 Auction Trade – Bulk
BOOST_AUTO_TEST_CASE(VerifyGtpAuctionTradeUncrossingTakesBothOrdersFromTheBook) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 60, display_qty 60, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(60));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(60));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Order Modify Message Gtp published, in the order said.
        auto gtp_order_modify_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_modify_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_modify_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_modify_message::parse(reinterpret_cast<std::byte*>(gtp_order_modify_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_quantity.get().value()), static_cast<std::int64_t>(4000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
        // Every Order Delete Message Gtp published, in the order said.
        auto gtp_order_delete_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_delete_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_delete_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_delete_message::parse(reinterpret_cast<std::byte*>(gtp_order_delete_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(6000000000LL));
        }
        // Every Trade Message Gtp published, in the order said.
        auto gtp_trade_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); });
        BOOST_REQUIRE_EQUAL(gtp_trade_message.size(), 1u);
        {
            const auto* m = gtp_ns::trade_message::parse(reinterpret_cast<std::byte*>(gtp_trade_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_size.get().value()), static_cast<std::int64_t>(6000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_type.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.auction_type.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.auction_type.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.hidden_execution_indicator.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform gtp_closing_price_trade: TradeAtTheClosingPriceIsQualifiedAsOne
// Says (transform gtp_closing_price_trade): Closing Price Cross (CPX)
BOOST_AUTO_TEST_CASE(VerifyGtpClosingPriceTradeTradeAtTheClosingPriceIsQualifiedAsOne) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S2', instrument_id 1, order_type 2, tif 0, side 2, order_qty 40, display_qty 40, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B2', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Trade Message Gtp published, in the order said.
        auto gtp_trade_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); });
        BOOST_REQUIRE_EQUAL(gtp_trade_message.size(), 2u);
        {
            const auto* m = gtp_ns::trade_message::parse(reinterpret_cast<std::byte*>(gtp_trade_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_type.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trade_qualifier.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_qualifier.get().value()), ' ');
        }
        {
            const auto* m = gtp_ns::trade_message::parse(reinterpret_cast<std::byte*>(gtp_trade_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_size.get().value()), static_cast<std::int64_t>(4000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(99800000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_type.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_REQUIRE(m->fields.trade_qualifier.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_qualifier.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.hidden_execution_indicator.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform native_trade_resting: ExecutionAtTheClosingPriceIsFlagged
// Says (transform native_trade_resting): Trade Executed During CPX session at closing price
BOOST_AUTO_TEST_CASE(VerifyNativeTradeRestingExecutionAtTheClosingPriceIsFlagged) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S2', instrument_id 1, order_type 2, tif 0, side 2, order_qty 40, display_qty 40, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B2', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.waiver_flags_post_trade_flags.has_clse()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'A');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.waiver_flags_post_trade_flags.has_clse()), static_cast<std::int64_t>(1LL));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.waiver_flags_post_trade_flags.has_clse()), static_cast<std::int64_t>(0LL));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'R');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.waiver_flags_post_trade_flags.has_clse()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform native_trade_resting: AuctionFillIsReportedToBothSidesAsAnAuctionOne
// Says (transform native_trade_resting): Indicates that an order has been partially or fully filled. The execution details (e.g., price and quantity) are specified
BOOST_AUTO_TEST_CASE(VerifyNativeTradeRestingAuctionFillIsReportedToBothSidesAsAnAuctionOne) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 60, display_qty 60, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(60));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(60));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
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
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.type_of_trade.get().value()), static_cast<std::int64_t>(2LL));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.type_of_trade.get().value()), static_cast<std::int64_t>(2LL));
        }
    });
}

// rule DayOrders: DayOrderExpiresAtTheEndOfTheDay
// Says (rule DayOrders): "Expired at the end of the day on which it was entered"
BOOST_AUTO_TEST_CASE(VerifyDayOrdersDayOrderExpiresAtTheEndOfTheDay) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'S', price 99800000000, quantity 40
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(40));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'B'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('B'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'X'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(40LL));
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(60LL));
        }
    });
}

// rule DayOrders: DayOrderStandsThroughPostClose
// Says (rule DayOrders): "Expired at the end of the day on which it was entered"
BOOST_AUTO_TEST_CASE(VerifyDayOrdersDayOrderStandsThroughPostClose) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // Send Phase Request Message on Ipc: phase_change 'A'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('A'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'T'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('T'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'D'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('D'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'U'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('U'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_6_ipc = heard.ipc.size();
        // Send Phase Request Message on Ipc: phase_change 'B'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('B'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

