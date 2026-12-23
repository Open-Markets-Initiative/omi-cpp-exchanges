// The exchange tests of Lseg.Lse.Equities.MatchingEngine.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// rule SessionStatus: DayAnnouncesEachSessionAsItStarts
// Says (rule SessionStatus): "As an instrument moves from one trading session to another, the Millennium Exchange information system disseminates the new status of that instrument via the instrument status message (GTP)."
BOOST_AUTO_TEST_CASE(VerifySessionStatusDayAnnouncesEachSessionAsItStarts) {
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
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'B', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, instrument_id 5, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(5));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, instrument_id 5, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(5));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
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

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 21u);
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'A');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[4].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[5].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[6].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[7].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[8].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'D');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[9].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'U');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[10].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'U');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[11].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'U');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[12].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[13].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[14].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'B');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[15].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'X');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[16].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[17].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'X');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[18].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'C');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[19].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'X');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[20].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->instrument_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'C');
        }
    });
}

// transform gtp_opening_call: EachSessionIsAnInstrumentStatus
// Says (transform gtp_opening_call): As an instrument moves from one trading session to another, the Millennium Exchange information system disseminates the new status of that instrument via the instrument status message (GTP)
BOOST_AUTO_TEST_CASE(VerifyGtpOpeningCallEachSessionIsAnInstrumentStatus) {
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
        // Send New Order Message on Ipc: order_id 3, instrument_id 4, side 'B', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, instrument_id 4, side 'S', price 1000000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(4));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(1000000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 5, instrument_id 5, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(5));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 6, instrument_id 5, side 'S', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(6));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(5));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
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

        // Every Instrument Status Message Gtp published, in the order said.
        auto gtp_instrument_status_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::instrument_status_message); });
        BOOST_REQUIRE_EQUAL(gtp_instrument_status_message.size(), 18u);
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'a');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'T');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[7].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[8].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'd');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[9].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'u');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[10].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'u');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[11].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'u');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[12].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'b');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[13].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'b');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[14].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'b');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[15].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'x');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[16].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'x');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = gtp_ns::instrument_status_message::parse(reinterpret_cast<std::byte*>(gtp_instrument_status_message[17].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.instrument.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->fields.trading_status.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_status.get().value()), 'x');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.session_change_reason.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform gtp_end_of_day: DayEndsWithASystemEvent
// Says (transform gtp_end_of_day): C End of Day
BOOST_AUTO_TEST_CASE(VerifyGtpEndOfDayDayEndsWithASystemEvent) {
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

        // Every System Event Message Gtp published, in the order said.
        auto gtp_system_event_message = said(heard.gtp, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(gtp_ns::message_type::enum_type::system_event_message); });
        BOOST_REQUIRE_EQUAL(gtp_system_event_message.size(), 1u);
        {
            const auto* m = gtp_ns::system_event_message::parse(reinterpret_cast<std::byte*>(gtp_system_event_message[0].data()));
            BOOST_REQUIRE(m->fields.event_code.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.event_code.get().value()), 'C');
        }
    });
}

// rule OrderEntryHours: OrderBeforeTheOpeningCallIsRefused
// Says (rule OrderEntryHours): "Instrument in Pre-Trading session"
BOOST_AUTO_TEST_CASE(VerifyOrderEntryHoursOrderBeforeTheOpeningCallIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ntgi_pool1, [[maybe_unused]] auto& ntgi_pool2) {
        const std::size_t before_1_ipc = heard.ipc.size();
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

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'U');
        }
        // No Order Rested Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_1_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
    });
}

// rule OrderEntryHours: OrderInPostCloseIsRefusedAndACancelTaken
// Says (rule OrderEntryHours): "Order Deletion 7:50 – 17:15"
// Says (rule OrderEntryHours): "Instrument in Post-Close session"
BOOST_AUTO_TEST_CASE(VerifyOrderEntryHoursOrderInPostCloseIsRefusedAndACancelTaken) {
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
        // Send Phase Request Message on Ipc: phase_change 'B'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('B'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 2, instrument_id 1, side 'B', price 99800000000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 1, instrument_id 1, side 'B', price 99800000000, quantity 50
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(99800000000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(50));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));   // unstated: an order asking for nothing more
            m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }
        // Send Cancel Order Message on Ipc: order_id 1, instrument_id 1
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.instrument_id.get().value())>>(1));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform native_rejected: OrderOutsideTheHoursOfEntryIsRejectedWithItsSessionsCode
// Says (transform native_rejected): Instrument in Pre-Trading session
// Says (transform native_rejected): Instrument in Post-Close session
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedOrderOutsideTheHoursOfEntryIsRejectedWithItsSessionsCode) {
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'P1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"P1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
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
        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'P2', instrument_id 1, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"P2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 2u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("P1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(9014LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[1].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("P2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(9011LL));
        }
    });
}

// transform native_rejected: ImmediateOrderInACallIsRejectedWithItsCode
// Says (transform native_rejected): not permitted during auction calls
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedImmediateOrderInACallIsRejectedWithItsCode) {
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'I1', instrument_id 1, order_type 2, tif 3, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"I1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(3));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("I1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1506LL));
        }
    });
}

// transform native_rejected: FillOrKillInACallIsRejectedWithItsCode
// Says (transform native_rejected): a Fill or Kill order in an auction call 1506
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedFillOrKillInACallIsRejectedWithItsCode) {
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'F1', instrument_id 1, order_type 2, tif 4, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"F1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(4));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("F1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1506LL));
        }
    });
}

// transform native_rejected: AtTheOpeningOrderOutsideTheOpeningCallIsRejectedWithItsCode
// Says (transform native_rejected): an At the Opening order outside the opening auction call 1507
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedAtTheOpeningOrderOutsideTheOpeningCallIsRejectedWithItsCode) {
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'O1', instrument_id 1, order_type 2, tif 5, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"O1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(5));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("O1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1507LL));
        }
    });
}

// transform native_rejected: GoodTillTimeOrderWhoseTimeHasComeIsRejectedWithItsCode
// Says (transform native_rejected): a Good Till Time order whose time has come already 1501
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedGoodTillTimeOrderWhoseTimeHasComeIsRejectedWithItsCode) {
    // The venue's clock held at the times the test states, from 08:00:00.000000000 in Europe/London, the time of its first.
    sim::clock::Stated stated("Europe/London", std::chrono::sys_days{ std::chrono::year{ 2026 } / 10 / 7 });
    stated.at(28800000000000LL);   // 08:00:00.000000000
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'G1', instrument_id 1, order_type 2, tif 8, expire_date_time 1791356399, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"G1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(8));
            m.fields.expire_date_time.set(static_cast<std::remove_cvref_t<decltype(m.fields.expire_date_time.get().value())>>(1791356399));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("G1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1501LL));
        }
    });
}

// transform native_rejected: GoodTillTimeOrderForAnotherDayIsRejectedWithItsCode
// Says (transform native_rejected): one whose time is on another day 1502
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedGoodTillTimeOrderForAnotherDayIsRejectedWithItsCode) {
    // The venue's clock held at the times the test states, from 08:00:00.000000000 in Europe/London, the time of its first.
    sim::clock::Stated stated("Europe/London", std::chrono::sys_days{ std::chrono::year{ 2026 } / 10 / 7 });
    stated.at(28800000000000LL);   // 08:00:00.000000000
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'G2', instrument_id 1, order_type 2, tif 8, expire_date_time 1791442800, side 1, order_qty 100, display_qty 100, limit_price 99800000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"G2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(8));
            m.fields.expire_date_time.set(static_cast<std::remove_cvref_t<decltype(m.fields.expire_date_time.get().value())>>(1791442800));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99800000000));
            ntgi_pool1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message MAKER1 was told on Ntgi, in the order said.
        auto maker1_execution_report_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(maker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(maker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("G2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1502LL));
        }
    });
}

// transform native_rejected: OrderOffItsTickIsRejectedWithItsCode
// Says (transform native_rejected): Invalid limit price (not multiple of tick)
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedOrderOffItsTickIsRejectedWithItsCode) {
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 4, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1000500000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1000500000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1201LL));
        }
    });
}

// transform native_rejected: OrderPastItsCollarIsRejectedWithItsCode
// Says (transform native_rejected): Invalid limit price (price band breached)
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedOrderPastItsCollarIsRejectedWithItsCode) {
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

        // Send New Order Message as MAKER1 on Ntgi: client_order_id 'S1', instrument_id 4, order_type 2, tif 0, side 2, order_qty 100, display_qty 100, limit_price 1550000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"S1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(2));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1550000000));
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 4, order_type 2, tif 0, side 1, order_qty 100, display_qty 100, limit_price 1550000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(4));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(100));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(100));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(1550000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1202LL));
        }
    });
}

// transform native_rejected: OrderWorthMoreThanItsMaximumIsRejectedWithItsCode
// Says (transform native_rejected): Order/Quote exceeds maximum order/quote value
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedOrderWorthMoreThanItsMaximumIsRejectedWithItsCode) {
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

        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B1', instrument_id 1, order_type 2, tif 0, side 1, order_qty 15000001, display_qty 15000001, limit_price 100000000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B1"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(15000001));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(15000001));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(100000000000));
            ntgi_pool1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Execution Report Message TAKER1 was told on Ntgi, in the order said.
        auto taker1_execution_report_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::message_header::parse(reinterpret_cast<const std::byte*>(m.data()))->message_type.get().value()) == static_cast<std::uint64_t>('8'); });
        BOOST_REQUIRE_EQUAL(taker1_execution_report_message.size(), 1u);
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[0].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B1"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(1005LL));
        }
    });
}

// transform native_rejected: OrderAwayFromTheClosingPriceIsRejectedWithItsCode
// Says (transform native_rejected): Invalid limit price (not equal to the closing auction price)
BOOST_AUTO_TEST_CASE(VerifyNativeRejectedOrderAwayFromTheClosingPriceIsRejectedWithItsCode) {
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
        // Send New Order Message as TAKER1 on Ntgi: client_order_id 'B2', instrument_id 1, order_type 2, tif 0, side 1, order_qty 40, display_qty 40, limit_price 99840000000
        {
            entry::new_order_message m{};
            m.fields.client_order_id.set(std::string_view{"B2"});
            m.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(m.fields.instrument_id.get().value())>>(1));
            m.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_type.get().value())>>(2));
            m.fields.tif.set(static_cast<std::remove_cvref_t<decltype(m.fields.tif.get().value())>>(0));
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>(1));
            m.fields.order_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_qty.get().value())>>(40));
            m.fields.display_qty.set(static_cast<std::remove_cvref_t<decltype(m.fields.display_qty.get().value())>>(40));
            m.fields.limit_price.set(static_cast<std::remove_cvref_t<decltype(m.fields.limit_price.get().value())>>(99840000000));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.leaves_qty.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trade_liquidity_indicator.get().value()), 'C');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.waiver_flags_post_trade_flags.has_clse()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = entry::execution_report_message::parse(reinterpret_cast<std::byte*>(taker1_execution_report_message[2].data()));
            BOOST_REQUIRE(m->fields.client_order_id.get().has_value());
            BOOST_CHECK_EQUAL(m->fields.client_order_id.get_trimmed().value(), std::string_view("B2"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.exec_type.get().value()), '8');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reject_code.get().value()), static_cast<std::int64_t>(111201LL));
        }
    });
}

