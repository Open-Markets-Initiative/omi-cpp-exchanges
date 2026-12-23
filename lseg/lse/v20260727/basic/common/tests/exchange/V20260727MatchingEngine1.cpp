// The exchange tests of Lseg.Lse.Equities.Basic.v20260727.MatchingEngine.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform gtp_add_order: RestingOrderIsAnAddOrder
// Says (transform gtp_add_order): The Group Ticker Plant broadcasts an 'add order incremental' message each time a visible order is added to the order book
BOOST_AUTO_TEST_CASE(VerifyGtpAddOrderRestingOrderIsAnAddOrder) {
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

        // Every Add Order Incremental Message Gtp published, in the order said.
        auto gtp_add_order_incremental_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::add_order_incremental_message); });
        BOOST_REQUIRE_EQUAL(gtp_add_order_incremental_message.size(), 1u);
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
    });
}

// transform gtp_order_delete: CancelledOrderIsAnOrderDelete
// Says (transform gtp_order_delete): Should the order be deleted from the matching engine, due to market participant deletion or execution, a 'delete order' message is disseminated
BOOST_AUTO_TEST_CASE(VerifyGtpOrderDeleteCancelledOrderIsAnOrderDelete) {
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
        // Send Order Cancel Request Message as MAKER1 on Ntgi: client_order_id 'C1', original_client_order_id 'S1', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"C1"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Add Order Incremental Message Gtp published, in the order said.
        auto gtp_add_order_incremental_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::add_order_incremental_message); });
        BOOST_REQUIRE_EQUAL(gtp_add_order_incremental_message.size(), 1u);
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
        // Every Order Delete Message Gtp published, in the order said.
        auto gtp_order_delete_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_delete_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_delete_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_delete_message::parse(reinterpret_cast<std::byte*>(gtp_order_delete_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
    });
}

// transform gtp_order_delete: AmendedOrderIsCancelledByItsNewReference
// Says (transform gtp_order_delete): Should the order be deleted from the matching engine, due to market participant deletion or execution, a 'delete order' message is disseminated
BOOST_AUTO_TEST_CASE(VerifyGtpOrderDeleteAmendedOrderIsCancelledByItsNewReference) {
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

        // Every Add Order Incremental Message Gtp published, in the order said.
        auto gtp_add_order_incremental_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::add_order_incremental_message); });
        BOOST_REQUIRE_EQUAL(gtp_add_order_incremental_message.size(), 1u);
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
        // Every Order Modify Message Gtp published, in the order said.
        auto gtp_order_modify_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_modify_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_modify_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_modify_message::parse(reinterpret_cast<std::byte*>(gtp_order_modify_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_quantity.get().value()), static_cast<std::int64_t>(6000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
        // Every Order Delete Message Gtp published, in the order said.
        auto gtp_order_delete_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_delete_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_delete_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_delete_message::parse(reinterpret_cast<std::byte*>(gtp_order_delete_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(6000000000LL));
        }
    });
}

// transform gtp_executed_part: PartFillIsATradeThenAnOrderModify
// Says (transform gtp_executed_part): The Group Ticker Plant disseminates a 'modify order' message should any attributes of the order be changed, as a result of partial execution or market participant instruction
BOOST_AUTO_TEST_CASE(VerifyGtpExecutedPartPartFillIsATradeThenAnOrderModify) {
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

        // Every Add Order Incremental Message Gtp published, in the order said.
        auto gtp_add_order_incremental_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::add_order_incremental_message); });
        BOOST_REQUIRE_EQUAL(gtp_add_order_incremental_message.size(), 1u);
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
        // Every Trade Message Gtp published, in the order said.
        auto gtp_trade_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); });
        BOOST_REQUIRE_EQUAL(gtp_trade_message.size(), 1u);
        {
            const auto* m = gtp_ns::trade_message::parse(reinterpret_cast<std::byte*>(gtp_trade_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_size.get().value()), static_cast<std::int64_t>(4000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
        // Every Order Modify Message Gtp published, in the order said.
        auto gtp_order_modify_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_modify_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_modify_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_modify_message::parse(reinterpret_cast<std::byte*>(gtp_order_modify_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_quantity.get().value()), static_cast<std::int64_t>(6000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
    });
}

// transform gtp_executed_whole: WholeFillIsATradeThenAnOrderDelete
// Says (transform gtp_executed_whole): Should the order be deleted from the matching engine, due to market participant deletion or execution, a 'delete order' message is disseminated
BOOST_AUTO_TEST_CASE(VerifyGtpExecutedWholeWholeFillIsATradeThenAnOrderDelete) {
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000000000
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
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Add Order Incremental Message Gtp published, in the order said.
        auto gtp_add_order_incremental_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::add_order_incremental_message); });
        BOOST_REQUIRE_EQUAL(gtp_add_order_incremental_message.size(), 1u);
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
        // Every Trade Message Gtp published, in the order said.
        auto gtp_trade_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); });
        BOOST_REQUIRE_EQUAL(gtp_trade_message.size(), 1u);
        {
            const auto* m = gtp_ns::trade_message::parse(reinterpret_cast<std::byte*>(gtp_trade_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
        // Every Order Delete Message Gtp published, in the order said.
        auto gtp_order_delete_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_delete_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_delete_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_delete_message::parse(reinterpret_cast<std::byte*>(gtp_order_delete_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
    });
}

// transform gtp_amended_kept: LoweredAmendmentIsAnOrderModifyKeepingItsPlace
// Says (transform gtp_amended_kept): The Group Ticker Plant disseminates a 'modify order' message should any attributes of the order be changed, as a result of partial execution or market participant instruction
BOOST_AUTO_TEST_CASE(VerifyGtpAmendedKeptLoweredAmendmentIsAnOrderModifyKeepingItsPlace) {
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

        // Every Add Order Incremental Message Gtp published, in the order said.
        auto gtp_add_order_incremental_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::add_order_incremental_message); });
        BOOST_REQUIRE_EQUAL(gtp_add_order_incremental_message.size(), 1u);
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
        // Every Order Modify Message Gtp published, in the order said.
        auto gtp_order_modify_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_modify_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_modify_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_modify_message::parse(reinterpret_cast<std::byte*>(gtp_order_modify_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_modify_flags.has_priority_flag()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_quantity.get().value()), static_cast<std::int64_t>(6000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
        // No Order Delete Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_delete_message); }).size(), 0u);
    });
}

// transform gtp_amended_lost: RepricedAmendmentIsAnOrderModifyLosingItsPlace
// Says (transform gtp_amended_lost): Loses time priority
BOOST_AUTO_TEST_CASE(VerifyGtpAmendedLostRepricedAmendmentIsAnOrderModifyLosingItsPlace) {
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
        // Send Order Cancel Replace Request Message as MAKER1 on Ntgi: client_order_id 'S2', original_client_order_id 'S1', instrument_id 1, order_qty 100, display_qty 100, limit_price 1010000000
        {
            entry::order_cancel_replace_request_message m{};
            m.fields.client_order_id.set(std::string_view{"S2"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1010000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Add Order Incremental Message Gtp published, in the order said.
        auto gtp_add_order_incremental_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::add_order_incremental_message); });
        BOOST_REQUIRE_EQUAL(gtp_add_order_incremental_message.size(), 1u);
        {
            const auto* m = gtp_ns::add_order_incremental_message::parse(reinterpret_cast<std::byte*>(gtp_add_order_incremental_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.size.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(1000000000LL));
        }
        // Every Order Modify Message Gtp published, in the order said.
        auto gtp_order_modify_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_modify_message); });
        BOOST_REQUIRE_EQUAL(gtp_order_modify_message.size(), 1u);
        {
            const auto* m = gtp_ns::order_modify_message::parse(reinterpret_cast<std::byte*>(gtp_order_modify_message[0].data()));
            BOOST_REQUIRE(m->fields.side.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_modify_flags.has_priority_flag()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_price.get().value()), static_cast<std::int64_t>(1010000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_quantity.get().value()), static_cast<std::int64_t>(10000000000LL));
        }
        // No Order Delete Message Gtp published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.gtp, before_3_gtp, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::order_delete_message); }).size(), 0u);
    });
}

// transform native_trade_resting: EveryReportIsNumberedByItsPartition
// Says (transform native_trade_resting): The Sequence Number received by a client for a particular App ID, although incremental, will not be sequential, since the sequence numbers are not maintained per client
BOOST_AUTO_TEST_CASE(VerifyNativeTradeRestingEveryReportIsNumberedByItsPartition) {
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

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.app_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sequence_no.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.app_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sequence_no.get().value()), static_cast<std::int64_t>(3LL));
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.app_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sequence_no.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.app_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.sequence_no.get().value()), static_cast<std::int64_t>(4LL));
        }
    });
}

// transform native_trade_resting: FillSaysWhatItLeavesAndWhereItWasMade
// Says (transform native_trade_resting): Quantity available for further execution
BOOST_AUTO_TEST_CASE(VerifyNativeTradeRestingFillSaysWhatItLeavesAndWhereItWasMade) {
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1000000000, capacity 1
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
            m.fields.capacity.set(static_cast<std::remove_cvref_t<decltype(m.fields.capacity.get().value())>>(1));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 1000000000, capacity 2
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
            m.fields.capacity.set(static_cast<std::remove_cvref_t<decltype(m.fields.capacity.get().value())>>(2));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
            BOOST_REQUIRE(m->fields.order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.order_id.get_trimmed().value(), std::string_view("000000000001"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.capacity.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.display_qty.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_REQUIRE(m->fields.order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.order_id.get_trimmed().value(), std::string_view("000000000001"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.display_qty.get().value()), static_cast<std::int64_t>(60LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'A');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.last_market.get().value()), static_cast<std::int64_t>(21LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.type_of_trade.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.capacity.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_match_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
            BOOST_REQUIRE(m->fields.order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.order_id.get_trimmed().value(), std::string_view("000000000002"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.capacity.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_REQUIRE(m->fields.order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.order_id.get_trimmed().value(), std::string_view("000000000002"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(40LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'R');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.last_market.get().value()), static_cast<std::int64_t>(21LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.type_of_trade.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.capacity.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_match_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Trade Message Gtp published, in the order said.
        auto gtp_trade_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::trade_message); });
        BOOST_REQUIRE_EQUAL(gtp_trade_message.size(), 1u);
        {
            const auto* m = gtp_ns::trade_message::parse(reinterpret_cast<std::byte*>(gtp_trade_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_size.get().value()), static_cast<std::int64_t>(4000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.trade_id.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform native_trade_resting: BestPriceTradesFirst
// Says (transform native_trade_resting): Millennium Exchange operates on a price priority basis
BOOST_AUTO_TEST_CASE(VerifyNativeTradeRestingBestPriceTradesFirst) {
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 1, order_type 2, tif 0, side 2, order_qty 50, display_qty 50, limit_price 1010000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(50));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(50));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1010000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 80, display_qty 80, limit_price 1010000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(80));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(80));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1010000000));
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
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1010000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(20LL));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(30LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1010000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(30LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform native_trade_resting: OldestOrderAtAPriceTradesFirst
// Says (transform native_trade_resting): each category is then prioritised by time submitted to the book
BOOST_AUTO_TEST_CASE(VerifyNativeTradeRestingOldestOrderAtAPriceTradesFirst) {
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 60, display_qty 60, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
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
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[3].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(40LL));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(10LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), 'F');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform native_trade_resting: TradeIsAtTheRestingOrdersPrice
// Says (transform native_trade_resting): will execute as far as permissible at the resting order's limit price
BOOST_AUTO_TEST_CASE(VerifyNativeTradeRestingTradeIsAtTheRestingOrdersPrice) {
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1050000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1050000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_report_order_status.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_price.get().value()), static_cast<std::int64_t>(1000000000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(100LL));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_qty.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform native_accepted: OrderIsToldToItsUserAlone
// Says (transform native_accepted): Orders are the legal responsibility of the user specified in the logon message which initiates the session
BOOST_AUTO_TEST_CASE(VerifyNativeAcceptedOrderIsToldToItsUserAlone) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // TAKER1 logs in at the pool's gateway 1.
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

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("S1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '0');
        }
        // No Execution Report Message TAKER1 was told on Ntgi from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_1_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); }).size(), 0u);
    });
}

// transform native_canceled: OrderIsCancelledByItsUserAtAnotherGateway
// Says (transform native_canceled): Customers can connect to any Native Gateway
BOOST_AUTO_TEST_CASE(VerifyNativeCanceledOrderIsCancelledByItsUserAtAnotherGateway) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        // MAKER1 logs in at the pool's gateway 1.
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
        // MAKER1 logs in at the pool's gateway 2.
        std::vector<std::string> maker1_2_sent;
        const auto maker1_2_client = ntgi_pool2.connect([&](const char* b, std::size_t n) { maker1_2_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_2_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_2_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message maker1_2_login{};
        maker1_2_login.fields.user_name.set("MAKER1");
        maker1_2_login.fields.password.set("maker001");
        ntgi_pool2.on_bytes(maker1_2_client, whole(maker1_2_login).data(), whole(maker1_2_login).size());
        BOOST_REQUIRE_EQUAL(maker1_2_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(maker1_2_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(maker1_2_answer(0))->fields.reject_code.get().value()), 0u);

        // Send Order Cancel Request Message as MAKER1 on Ntgi: client_order_id 'C1', original_client_order_id 'S1', instrument_id 1
        {
            entry::order_cancel_request_message m{};
            m.fields.client_order_id.set(std::string_view{"C1"});
            m.fields.original_client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            ntgi_pool2.on_bytes(maker1_2_client, whole(m).data(), whole(m).size());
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
        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_2_execution_report_message = said(maker1_2_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_2_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_2_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("C1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '4');
        }
    });
}

// transform native_reject_side: SideNeitherBuyNorSellIsRejectedByTheGateway
// Says (transform native_reject_side): If the value is out of range from the defined set of values, reject the message
BOOST_AUTO_TEST_CASE(VerifyNativeRejectSideSideNeitherBuyNorSellIsRejectedByTheGateway) {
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
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 0, order_qty 100, display_qty 100, limit_price 1000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(0));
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
            BOOST_CHECK_EQUAL(m->fields.reject_reason.get_trimmed().value(), std::string_view("Side"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.rejected_message_type.get().value()), 'D');
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
        }
        // No Execution Report Message TAKER1 was told on Ntgi from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_1_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); }).size(), 0u);
    });
}

