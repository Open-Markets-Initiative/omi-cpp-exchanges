#define BOOST_TEST_MODULE session_tests
#include <boost/test/included/unit_test.hpp>

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <initializer_list>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
#include "protocols/replay/glimpse/ReplayServer.hpp"
#include "external/totalview-glimpse/v5.0.2026/messages/session/LoginAcceptedPacket.hpp"
#include "external/totalview-glimpse/v5.0.2026/messages/session/LoginRejectedPacket.hpp"
#include "external/totalview-glimpse/v5.0.2026/messages/session/LoginRequestPacket.hpp"
#include "protocols/replay/totalviewtcp/ReplayServer.hpp"
#include "external/totalview-itch/v5.0.2026/messages/session/LoginAcceptedPacket.hpp"
#include "external/totalview-itch/v5.0.2026/messages/session/LoginRejectedPacket.hpp"
#include "external/totalview-itch/v5.0.2026/messages/session/LoginRequestPacket.hpp"
#include "protocols/orderentry/fix/Gateway.hpp"

// The session tests of Nasdaq.NsmEquities.Equities.Complete.Glimpse.Recovery, as Nasdaq.NsmEquities.Equities.Complete.Glimpse.Recovery.Session.Verification publishes them: each a test of a rule
// Nasdaq.SoupBinTcp states, run against the venue's Glimpse with the test as its client.
// Compiled against Nasdaq.NsmEquities.TotalView.Glimpse.v5.0.2026 (sha256:defeceaf), Nasdaq.SoupBinTcp (sha256:c1ade7ed).
namespace glimpse_session {

namespace protocol = ::nasdaq::nsmequities::totalview::glimpse::v5_0_2026;

// What a connection heard: a packet the service sent it, whole, and how many the test had sent on it by then.
struct Heard {
    std::string packet;
    std::size_t after;
};

// One client of the service: its session's number, what it was sent short of a whole packet, and what it heard.
struct Connection {
    std::size_t client = 0;
    std::string incoming;
    std::vector<Heard> heard;
    std::size_t sent = 0;
    bool closed = false;    // the service ended its session, and the loop closed it
    bool dropped = false;   // the test closed it
};

// The time the service is at, in nanoseconds: the test's, which only an Elapse moves on.
struct TestClock {
    const std::int64_t* now;
    std::int64_t operator()() const { return *now; }
};

using Writer       = std::function<void(const char*, std::size_t)>;
using ClientHeader = protocol::client_packet_header;
using ServerHeader = protocol::server_packet_header;
using ClientCode   = std::remove_cvref_t<decltype(ClientHeader::client_packet_type)>;
using ServerCode   = std::remove_cvref_t<decltype(ServerHeader::server_packet_type)>;

// One test's service: its Glimpse as generated, serving no captured day and admitting the venue's accounts,
// driven in process as the venue's loop drives it - each client's bytes handed in, what it writes to each heard, each
// session it ends closed - at the test's time; and the test's connections to it, numbered from 1 as they are opened,
// the first opened with the service.
struct Venue {
    std::int64_t now = 0;
    std::vector<std::unique_ptr<Connection>> connections;
    sim::replay::glimpse::Server<Writer, TestClock> server{ "NSMGL00001", TestClock{ &now } };

    Venue() {
        server.allow("MAKER1", "maker10000");
        server.allow("TAKER1", "taker10000");
        server.allow("REPLAY", "replay0000");
        server.allow("ASKER1", "asker10000");
        server.allow("TESTER", "tester0000");
        server.allow("MAKER2", "maker20000");
        server.allow("TAKER2", "taker20000");
        server.allow("FIXMKR", "fixmkr0000");
        server.allow("FIXTKR", "fixtkr0000");
        server.allow("DEFLT1", "deflt10000");
        server.allow("DEFLT2", "deflt20000");
        server.allow("RISKST", "riskst0000");
        server.allow("RSTRCT", "rstrct0000");
        server.allow("RATEDP", "ratedp0000");
        server.allow("KILLSW", "killsw0000");
        server.allow("GROSSX", "grossx0000");
        server.allow("FATFNG", "fatfng0000");
        server.allow("LOCREQ", "locreq0000");
        server.allow("OUCETC", "oucetc0000");
        server.allow("HALTCX", "haltcx0000");
        server.allow("MELOBY", "meloby0000");
        server.allow("MELOSL", "melosl0000");
        server.allow("MELOPG", "melopg0000");
        server.allow("FIXETC", "fixetc0000");
        server.allow("FIXOPT", "fixopt0000");
        server.allow("FIXRSK", "fixrsk0000");
        connect();
    }

    Venue(const Venue&)            = delete;
    Venue& operator=(const Venue&) = delete;

    // A new connection to the service, the next number.
    void connect() {
        auto connection = std::make_unique<Connection>();
        Connection* to = connection.get();
        connection->client = server.connect([to](const char* data, std::size_t length) { hear(*to, data, length); });
        connections.push_back(std::move(connection));
        settle();
    }

    // One packet to the service on a connection: the client's header, its code and length, then what it carries.
    void send(std::size_t number, ClientCode::enum_type code, const void* carried, std::size_t length) {
        Connection& connection = *connections.at(number - 1);
        BOOST_REQUIRE(!connection.closed && !connection.dropped);
        ClientHeader header{};
        header.packet_length.set(static_cast<std::uint16_t>(sizeof header + length - 2));   // what follows the length
        header.client_packet_type.set(code);
        std::string packet(reinterpret_cast<const char*>(&header), sizeof header);
        if (length > 0) packet.append(static_cast<const char*>(carried), length);
        ++connection.sent;   // before the service hears it, so what it answers at once is heard after this send
        server.on_bytes(connection.client, packet.data(), packet.size());
        settle();
    }

    // The service's time moved on, and whatever falls due by then done.
    void elapse(std::int64_t milliseconds) {
        now += milliseconds * 1'000'000;
        settle();
    }

    // The test closes a connection: the service is told its client has gone.
    void close(std::size_t number) {
        Connection& connection = *connections.at(number - 1);
        BOOST_REQUIRE(!connection.closed && !connection.dropped);
        server.disconnect(connection.client);
        connection.dropped = true;
        settle();
    }

    // Has the service ended a connection's session by now, so the loop closed it?
    bool closed(std::size_t number) const { return connections.at(number - 1)->closed; }

    // The packets of a code a connection heard, in the order heard: all of them, or those after the test had sent the
    // number of packets given on it.
    std::vector<std::string_view> heard(std::size_t number, ServerCode::enum_type code, std::size_t from = 0) const {
        std::vector<std::string_view> found;
        for (const auto& each : connections.at(number - 1)->heard) {
            if (each.after >= from && ServerHeader::parse(reinterpret_cast<const std::byte*>(each.packet.data()))->server_packet_type.get().value() == code) found.push_back(each.packet);
        }
        return found;
    }

    // How many packets the test has sent on a connection.
    std::size_t sent(std::size_t number) const { return connections.at(number - 1)->sent; }

private:
    // The service turned at the test's time - what is due fired, what each client is owed served - and each session it
    // has ended closed, as the venue's loop closes it, until a run of turns moves nothing.
    void settle() {
        int quiet = 0;
        for (int turn = 0; quiet < 8 && turn < 100000; ++turn) {
            server.tick();
            bool moved = server.pump();
            for (auto& connection : connections) {
                if (connection->closed || connection->dropped || !server.ended(connection->client)) continue;
                server.disconnect(connection->client);
                connection->closed = true;
                moved = true;
            }
            quiet = moved ? 0 : quiet + 1;
        }
        BOOST_REQUIRE(quiet == 8);
    }

    // What the service wrote to a connection, cut into whole packets by the server's header.
    static void hear(Connection& connection, const char* data, std::size_t length) {
        connection.incoming.append(data, length);
        while (connection.incoming.size() >= sizeof(ServerHeader)) {
            const auto* header = ServerHeader::parse(reinterpret_cast<const std::byte*>(connection.incoming.data()));
            const std::size_t whole = header->packet_length.get().value() + 2;   // the length, and what follows it
            if (connection.incoming.size() < whole) break;
            connection.heard.push_back({ connection.incoming.substr(0, whole), connection.sent });
            connection.incoming.erase(0, whole);
        }
    }
};

// Login.Accepted.LoginFromOneIsAnsweredFirstWithLoginAccepted, a test of Login.Accepted.
// Says: "This packet will always be the first non-debug packet sent by the server after a successful login request."
BOOST_AUTO_TEST_CASE(Login_Accepted_LoginFromOneIsAnsweredFirstWithLoginAccepted) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
    {
        BOOST_REQUIRE_GE(heard_1_Login_Accepted_Packet[0].size(), sizeof(protocol::login_accepted_packet));
        const auto* message = protocol::login_accepted_packet::parse(reinterpret_cast<const std::byte*>(heard_1_Login_Accepted_Packet[0].data()));
        BOOST_CHECK_EQUAL(message->fields.accepted_sequence_number.get_trimmed().value(), std::string_view{"1"});
    }
}

// Login.Rejected.WrongPasswordIsRefusedNotAuthorized, a test of Login.Rejected.
// Says: "The SoupBinTCP server sends this packet in response to an invalid Login Request Packet from the client. The server closes the socket connection after sending the Login Reject Packet."
// Says: "Not Authorized. There was an invalid username and password combination in the Login Request Message."
BOOST_AUTO_TEST_CASE(glimpse_session_Login_Rejected_WrongPasswordIsRefusedNotAuthorized) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"WRONG"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Rejected_Packet = venue.heard(1, ServerCode::from_string("Login Rejected Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Rejected_Packet.size(), 1u);
    {
        BOOST_REQUIRE_GE(heard_1_Login_Rejected_Packet[0].size(), sizeof(protocol::login_rejected_packet));
        const auto* message = protocol::login_rejected_packet::parse(reinterpret_cast<const std::byte*>(heard_1_Login_Rejected_Packet[0].data()));
        BOOST_CHECK(message->fields.reject_reason_code.get().value() == std::remove_cvref_t<decltype(message->fields.reject_reason_code)>::from_string("Not Authorized").value());
    }
}

// Login.Rejected.UnknownUserIsRefusedNotAuthorized, a test of Login.Rejected.
// Says: "Not Authorized. There was an invalid username and password combination in the Login Request Message."
BOOST_AUTO_TEST_CASE(glimpse_session_Login_Rejected_UnknownUserIsRefusedNotAuthorized) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"NOSUCH"});
        fields.password.set(std::string_view{"NOSUCHPASS"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Rejected_Packet = venue.heard(1, ServerCode::from_string("Login Rejected Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Rejected_Packet.size(), 1u);
    {
        BOOST_REQUIRE_GE(heard_1_Login_Rejected_Packet[0].size(), sizeof(protocol::login_rejected_packet));
        const auto* message = protocol::login_rejected_packet::parse(reinterpret_cast<const std::byte*>(heard_1_Login_Rejected_Packet[0].data()));
        BOOST_CHECK(message->fields.reject_reason_code.get().value() == std::remove_cvref_t<decltype(message->fields.reject_reason_code)>::from_string("Not Authorized").value());
    }
}

// Login.Timeout.ConnectionWithNoLoginIsClosed, a test of Login.Timeout.
// Says: "The server can terminate an incoming TCP/IP socket if it does not receive a Login Request Packet within a reasonable period of time (typically 30 seconds)."
BOOST_AUTO_TEST_CASE(glimpse_session_Login_Timeout_ConnectionWithNoLoginIsClosed) {
    Venue venue;
    venue.elapse(29000);
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.close(1);
    venue.connect();
    venue.elapse(30000);
    BOOST_CHECK(venue.closed(2));
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
}

// Debug.DebugBeforeALoginIsUnanswered, a test of Debug.
// Says: "Debug Packets should be ignored by both client and server application software."
BOOST_AUTO_TEST_CASE(glimpse_session_Debug_DebugBeforeALoginIsUnanswered) {
    Venue venue;
    const auto never_1 = venue.sent(1);
    venue.send(1, ClientCode::from_string("Debug Packet").value(), nullptr, 0);
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
    BOOST_CHECK(venue.heard(1, ServerCode::from_string("Login Rejected Packet").value(), never_1).empty());
}

}

// The session tests of Nasdaq.NsmEquities.Equities.Complete.TotalViewTcp.Recovery, as Nasdaq.NsmEquities.Equities.Complete.TotalViewTcp.Recovery.Session.Verification publishes them: each a test of a rule
// Nasdaq.SoupBinTcp states, run against the venue's TotalViewTcp with the test as its client.
// Compiled against Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026 (sha256:e00af4a6), Nasdaq.SoupBinTcp (sha256:c1ade7ed).
namespace totalviewtcp_session {

namespace protocol = ::nasdaq::nsmequities::totalview::itch::v5_0_2026;

// What a connection heard: a packet the service sent it, whole, and how many the test had sent on it by then.
struct Heard {
    std::string packet;
    std::size_t after;
};

// One client of the service: its session's number, what it was sent short of a whole packet, and what it heard.
struct Connection {
    std::size_t client = 0;
    std::string incoming;
    std::vector<Heard> heard;
    std::size_t sent = 0;
    bool closed = false;    // the service ended its session, and the loop closed it
    bool dropped = false;   // the test closed it
};

// The time the service is at, in nanoseconds: the test's, which only an Elapse moves on.
struct TestClock {
    const std::int64_t* now;
    std::int64_t operator()() const { return *now; }
};

using Writer       = std::function<void(const char*, std::size_t)>;
using ClientHeader = protocol::client_packet_header;
using ServerHeader = protocol::server_packet_header;
using ClientCode   = std::remove_cvref_t<decltype(ClientHeader::client_packet_type)>;
using ServerCode   = std::remove_cvref_t<decltype(ServerHeader::server_packet_type)>;

// One test's service: its TotalViewTcp as generated, serving no captured day and admitting the venue's accounts,
// driven in process as the venue's loop drives it - each client's bytes handed in, what it writes to each heard, each
// session it ends closed - at the test's time; and the test's connections to it, numbered from 1 as they are opened,
// the first opened with the service.
struct Venue {
    std::int64_t now = 0;
    std::vector<std::unique_ptr<Connection>> connections;
    sim::replay::totalviewtcp::Server<Writer, TestClock> server{ "NSMTV00001", TestClock{ &now } };

    Venue() {
        server.allow("MAKER1", "maker10000");
        server.allow("TAKER1", "taker10000");
        server.allow("REPLAY", "replay0000");
        server.allow("ASKER1", "asker10000");
        server.allow("TESTER", "tester0000");
        server.allow("MAKER2", "maker20000");
        server.allow("TAKER2", "taker20000");
        server.allow("FIXMKR", "fixmkr0000");
        server.allow("FIXTKR", "fixtkr0000");
        server.allow("DEFLT1", "deflt10000");
        server.allow("DEFLT2", "deflt20000");
        server.allow("RISKST", "riskst0000");
        server.allow("RSTRCT", "rstrct0000");
        server.allow("RATEDP", "ratedp0000");
        server.allow("KILLSW", "killsw0000");
        server.allow("GROSSX", "grossx0000");
        server.allow("FATFNG", "fatfng0000");
        server.allow("LOCREQ", "locreq0000");
        server.allow("OUCETC", "oucetc0000");
        server.allow("HALTCX", "haltcx0000");
        server.allow("MELOBY", "meloby0000");
        server.allow("MELOSL", "melosl0000");
        server.allow("MELOPG", "melopg0000");
        server.allow("FIXETC", "fixetc0000");
        server.allow("FIXOPT", "fixopt0000");
        server.allow("FIXRSK", "fixrsk0000");
        connect();
    }

    Venue(const Venue&)            = delete;
    Venue& operator=(const Venue&) = delete;

    // A new connection to the service, the next number.
    void connect() {
        auto connection = std::make_unique<Connection>();
        Connection* to = connection.get();
        connection->client = server.connect([to](const char* data, std::size_t length) { hear(*to, data, length); });
        connections.push_back(std::move(connection));
        settle();
    }

    // One packet to the service on a connection: the client's header, its code and length, then what it carries.
    void send(std::size_t number, ClientCode::enum_type code, const void* carried, std::size_t length) {
        Connection& connection = *connections.at(number - 1);
        BOOST_REQUIRE(!connection.closed && !connection.dropped);
        ClientHeader header{};
        header.packet_length.set(static_cast<std::uint16_t>(sizeof header + length - 2));   // what follows the length
        header.client_packet_type.set(code);
        std::string packet(reinterpret_cast<const char*>(&header), sizeof header);
        if (length > 0) packet.append(static_cast<const char*>(carried), length);
        ++connection.sent;   // before the service hears it, so what it answers at once is heard after this send
        server.on_bytes(connection.client, packet.data(), packet.size());
        settle();
    }

    // The service's time moved on, and whatever falls due by then done.
    void elapse(std::int64_t milliseconds) {
        now += milliseconds * 1'000'000;
        settle();
    }

    // The test closes a connection: the service is told its client has gone.
    void close(std::size_t number) {
        Connection& connection = *connections.at(number - 1);
        BOOST_REQUIRE(!connection.closed && !connection.dropped);
        server.disconnect(connection.client);
        connection.dropped = true;
        settle();
    }

    // Has the service ended a connection's session by now, so the loop closed it?
    bool closed(std::size_t number) const { return connections.at(number - 1)->closed; }

    // The packets of a code a connection heard, in the order heard: all of them, or those after the test had sent the
    // number of packets given on it.
    std::vector<std::string_view> heard(std::size_t number, ServerCode::enum_type code, std::size_t from = 0) const {
        std::vector<std::string_view> found;
        for (const auto& each : connections.at(number - 1)->heard) {
            if (each.after >= from && ServerHeader::parse(reinterpret_cast<const std::byte*>(each.packet.data()))->server_packet_type.get().value() == code) found.push_back(each.packet);
        }
        return found;
    }

    // How many packets the test has sent on a connection.
    std::size_t sent(std::size_t number) const { return connections.at(number - 1)->sent; }

private:
    // The service turned at the test's time - what is due fired, what each client is owed served - and each session it
    // has ended closed, as the venue's loop closes it, until a run of turns moves nothing.
    void settle() {
        int quiet = 0;
        for (int turn = 0; quiet < 8 && turn < 100000; ++turn) {
            server.tick();
            bool moved = server.pump();
            for (auto& connection : connections) {
                if (connection->closed || connection->dropped || !server.ended(connection->client)) continue;
                server.disconnect(connection->client);
                connection->closed = true;
                moved = true;
            }
            quiet = moved ? 0 : quiet + 1;
        }
        BOOST_REQUIRE(quiet == 8);
    }

    // What the service wrote to a connection, cut into whole packets by the server's header.
    static void hear(Connection& connection, const char* data, std::size_t length) {
        connection.incoming.append(data, length);
        while (connection.incoming.size() >= sizeof(ServerHeader)) {
            const auto* header = ServerHeader::parse(reinterpret_cast<const std::byte*>(connection.incoming.data()));
            const std::size_t whole = header->packet_length.get().value() + 2;   // the length, and what follows it
            if (connection.incoming.size() < whole) break;
            connection.heard.push_back({ connection.incoming.substr(0, whole), connection.sent });
            connection.incoming.erase(0, whole);
        }
    }
};

// Login.Accepted.LoginIsAnsweredFirstWithLoginAccepted, a test of Login.Accepted.
// Says: "This packet will always be the first non-debug packet sent by the server after a successful login request."
// Says: "the initial sequence number of the first Sequenced Data Packet for a given TCP/IP connection is specified in the Login Accepted Packet"
BOOST_AUTO_TEST_CASE(Login_Accepted_LoginIsAnsweredFirstWithLoginAccepted) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
    {
        BOOST_REQUIRE_GE(heard_1_Login_Accepted_Packet[0].size(), sizeof(protocol::login_accepted_packet));
        const auto* message = protocol::login_accepted_packet::parse(reinterpret_cast<const std::byte*>(heard_1_Login_Accepted_Packet[0].data()));
        BOOST_CHECK_EQUAL(message->fields.accepted_sequence_number.get_trimmed().value(), std::string_view{"1"});
    }
}

// Login.Rejected.LoginPastWhatTheServiceHoldsIsRefusedSessionNotAvailable, a test of Login.Rejected.
// Says: "The SoupBinTCP server sends this packet in response to an invalid Login Request Packet from the client. The server closes the socket connection after sending the Login Reject Packet."
// Says: "Session not available. The Requested Session in the Login"
// Does: "a stream replay service to one asking from a number past the last it holds."
// Judgement: "that is refused as a session not available here."
BOOST_AUTO_TEST_CASE(Login_Rejected_LoginPastWhatTheServiceHoldsIsRefusedSessionNotAvailable) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"2"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Rejected_Packet = venue.heard(1, ServerCode::from_string("Login Rejected Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Rejected_Packet.size(), 1u);
    {
        BOOST_REQUIRE_GE(heard_1_Login_Rejected_Packet[0].size(), sizeof(protocol::login_rejected_packet));
        const auto* message = protocol::login_rejected_packet::parse(reinterpret_cast<const std::byte*>(heard_1_Login_Rejected_Packet[0].data()));
        BOOST_CHECK(message->fields.reject_reason_code.get().value() == std::remove_cvref_t<decltype(message->fields.reject_reason_code)>::from_string("Session Not Available").value());
    }
}

// Login.Rejected.WrongPasswordIsRefusedNotAuthorized, a test of Login.Rejected.
// Says: "The SoupBinTCP server sends this packet in response to an invalid Login Request Packet from the client. The server closes the socket connection after sending the Login Reject Packet."
// Says: "Not Authorized. There was an invalid username and password combination in the Login Request Message."
BOOST_AUTO_TEST_CASE(totalviewtcp_session_Login_Rejected_WrongPasswordIsRefusedNotAuthorized) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"WRONG"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Rejected_Packet = venue.heard(1, ServerCode::from_string("Login Rejected Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Rejected_Packet.size(), 1u);
    {
        BOOST_REQUIRE_GE(heard_1_Login_Rejected_Packet[0].size(), sizeof(protocol::login_rejected_packet));
        const auto* message = protocol::login_rejected_packet::parse(reinterpret_cast<const std::byte*>(heard_1_Login_Rejected_Packet[0].data()));
        BOOST_CHECK(message->fields.reject_reason_code.get().value() == std::remove_cvref_t<decltype(message->fields.reject_reason_code)>::from_string("Not Authorized").value());
    }
}

// Login.Rejected.UnknownUserIsRefusedNotAuthorized, a test of Login.Rejected.
// Says: "Not Authorized. There was an invalid username and password combination in the Login Request Message."
BOOST_AUTO_TEST_CASE(totalviewtcp_session_Login_Rejected_UnknownUserIsRefusedNotAuthorized) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"NOSUCH"});
        fields.password.set(std::string_view{"NOSUCHPASS"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Rejected_Packet = venue.heard(1, ServerCode::from_string("Login Rejected Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Rejected_Packet.size(), 1u);
    {
        BOOST_REQUIRE_GE(heard_1_Login_Rejected_Packet[0].size(), sizeof(protocol::login_rejected_packet));
        const auto* message = protocol::login_rejected_packet::parse(reinterpret_cast<const std::byte*>(heard_1_Login_Rejected_Packet[0].data()));
        BOOST_CHECK(message->fields.reject_reason_code.get().value() == std::remove_cvref_t<decltype(message->fields.reject_reason_code)>::from_string("Not Authorized").value());
    }
}

// Login.Timeout.ConnectionWithNoLoginIsClosed, a test of Login.Timeout.
// Says: "The server can terminate an incoming TCP/IP socket if it does not receive a Login Request Packet within a reasonable period of time (typically 30 seconds)."
BOOST_AUTO_TEST_CASE(totalviewtcp_session_Login_Timeout_ConnectionWithNoLoginIsClosed) {
    Venue venue;
    venue.elapse(29000);
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.close(1);
    venue.connect();
    venue.elapse(30000);
    BOOST_CHECK(venue.closed(2));
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
}

// Heartbeat.Server.QuietSecondSendsAServerHeartbeat, a test of Heartbeat.Server.
// Says: "The server must send a Server Heartbeat packet anytime more than 1 second has past since the server last sent any data."
BOOST_AUTO_TEST_CASE(Heartbeat_Server_QuietSecondSendsAServerHeartbeat) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.elapse(1000);
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
    const auto heard_1_Server_Heartbeat_Packet = venue.heard(1, ServerCode::from_string("Server Heartbeat Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Server_Heartbeat_Packet.size(), 1u);
}

// Heartbeat.Silence.ClientHeardNothingFromIsClosed, a test of Heartbeat.Silence.
// Says: "If the server doesn't receive anything from the client for an extended period of time (typically 15 seconds), it can close the existing socket"
BOOST_AUTO_TEST_CASE(Heartbeat_Silence_ClientHeardNothingFromIsClosed) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.elapse(15000);
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
}

// Heartbeat.Silence.ClientHeartbeatIsHeard, a test of Heartbeat.Silence.
// Says: "If the server doesn't receive anything from the client for an extended period of time (typically 15 seconds), it can close the existing socket"
BOOST_AUTO_TEST_CASE(Heartbeat_Silence_ClientHeartbeatIsHeard) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.elapse(10000);
    venue.send(1, ClientCode::from_string("Client Heartbeat Packet").value(), nullptr, 0);
    venue.elapse(14000);
    venue.send(1, ClientCode::from_string("Client Heartbeat Packet").value(), nullptr, 0);
    venue.elapse(15000);
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
}

// Heartbeat.Silence.SecondLoginIsNotHeard, a test of Heartbeat.Silence.
// Says: "If the server doesn't receive anything from the client for an extended period of time (typically 15 seconds), it can close the existing socket"
// Does: "a second login is not"
BOOST_AUTO_TEST_CASE(Heartbeat_Silence_SecondLoginIsNotHeard) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.elapse(10000);
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.elapse(5000);
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
}

// Logout.LogoutClosesTheConnection, a test of Logout.
// Says: "Upon receiving a Logout Request Packet, the server will immediately terminate the connection and close the associated TCP/IP socket."
BOOST_AUTO_TEST_CASE(Logout_LogoutClosesTheConnection) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.send(1, ClientCode::from_string("Logout Request Packet").value(), nullptr, 0);
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
}

// Debug.DebugBeforeALoginIsUnanswered, a test of Debug.
// Says: "Debug Packets should be ignored by both client and server application software."
BOOST_AUTO_TEST_CASE(totalviewtcp_session_Debug_DebugBeforeALoginIsUnanswered) {
    Venue venue;
    const auto never_1 = venue.sent(1);
    venue.send(1, ClientCode::from_string("Debug Packet").value(), nullptr, 0);
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
    BOOST_CHECK(venue.heard(1, ServerCode::from_string("Login Rejected Packet").value(), never_1).empty());
}

// Debug.DebugPacketIsHeard, a test of Debug.
// Says: "Debug Packets should be ignored by both client and server application software."
BOOST_AUTO_TEST_CASE(Debug_DebugPacketIsHeard) {
    Venue venue;
    {
        protocol::login_request_packet::fields_type fields{};
        fields.username.set(std::string_view{"TAKER1"});
        fields.password.set(std::string_view{"taker10000"});
        fields.requested_sequence_number.set(std::string_view{"1"});
        venue.send(1, ClientCode::from_string("Login Request Packet").value(), &fields, sizeof fields);
    }
    venue.elapse(10000);
    venue.send(1, ClientCode::from_string("Debug Packet").value(), nullptr, 0);
    venue.elapse(14000);
    venue.send(1, ClientCode::from_string("Debug Packet").value(), nullptr, 0);
    venue.elapse(15000);
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Login_Accepted_Packet = venue.heard(1, ServerCode::from_string("Login Accepted Packet").value());
    BOOST_REQUIRE_EQUAL(heard_1_Login_Accepted_Packet.size(), 1u);
}

}

// The session tests of Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway, as Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway.Session.Verification publishes them: each a test of a rule
// Nasdaq.NsmEquities.Fix states, run against the venue's Fix gateway with the test as its client.
// Compiled against Nasdaq.NsmEquities.OrderEntry.Fix.v4.2 (sha256:a1b76ee9), Nasdaq.NsmEquities.Fix (sha256:7ac606b9).
namespace fix_session {

namespace protocol = ::nsmequities::order_entry;

// The tags and the message types the tests name, as Nasdaq.NsmEquities.OrderEntry.Fix.v4.2 numbers them.
struct Tag {
    static constexpr std::uint32_t BeginSeqNo = 7;
    static constexpr std::uint32_t EncryptMethod = 98;
    static constexpr std::uint32_t EndSeqNo = 16;
    static constexpr std::uint32_t GapFillFlag = 123;
    static constexpr std::uint32_t HeartBtInt = 108;
    static constexpr std::uint32_t MsgSeqNum = 34;
    static constexpr std::uint32_t MsgType = 35;
    static constexpr std::uint32_t NewSeqNo = 36;
    static constexpr std::uint32_t PossDupFlag = 43;
    static constexpr std::uint32_t RefSeqNum = 45;
    static constexpr std::uint32_t ResetSeqNumFlag = 141;
    static constexpr std::uint32_t SenderCompID = 49;
    static constexpr std::uint32_t SendingTime = 52;
    static constexpr std::uint32_t TargetCompID = 56;
    static constexpr std::uint32_t TestReqID = 112;
    static constexpr std::uint32_t Text = 58;
};

struct Type {
    static constexpr std::string_view Heartbeat = "0";
    static constexpr std::string_view Logon = "A";
    static constexpr std::string_view Logout = "5";
    static constexpr std::string_view Reject = "3";
    static constexpr std::string_view ResendRequest = "2";
    static constexpr std::string_view SequenceReset = "4";
    static constexpr std::string_view TestRequest = "1";
};

// What a connection heard: a message the gateway wrote it, whole, and how many the test had sent on it by then.
struct Heard {
    std::string text;
    std::size_t after;
};

// One client of the gateway: its connection's number, the account it speaks as, and what it heard.
struct Connection {
    std::size_t id = 0;
    std::string account;
    std::vector<Heard> heard;
    std::size_t sent = 0;
    bool closed = false;    // the gateway ended its session, and the loop closed it
    bool dropped = false;   // the test closed it
};

// The time the gateway is at, in nanoseconds: the test's, which only an Elapse moves on.
struct TestClock {
    const std::int64_t* now;
    std::int64_t operator()() const { return *now; }
};

// The gateway the router enters its orders at: one that takes every connection and answers nothing, as no session
// test reads what becomes of an order.
std::function<void(const char*, std::size_t)> dialled(std::size_t) { return [](const char*, std::size_t) {}; }
void hung_up(std::size_t) {}

// A field a test sends: its tag, and its value as FIX text carries it.
struct Given {
    std::uint32_t tag;
    std::string_view value;
};

// One test's gateway: its Fix order entry as generated, admitting the venue's accounts, driven in
// process as the venue's loop drives it - each client's bytes handed in, what it writes to each heard, each session it
// ends closed - at the test's time, with an engine that hears nothing and says on only the venue's instruments, where the
// gateway learns them; and the test's connections to it, numbered from 1 as they are opened, the first opened with the gateway.
struct Venue {
    std::int64_t now = 0;
    std::vector<std::unique_ptr<Connection>> connections;
    std::map<std::string, std::int64_t, std::less<>> numbers;   // each account's next MsgSeqNum, across its connections
    sim::orderentry::fix::Gateway<TestClock> gateway{ dialled, hung_up, 1, 1, TestClock{ &now } };

    Venue() {
        gateway.allow("MAKER1", "maker10000");
        gateway.allow("TAKER1", "taker10000");
        gateway.allow("REPLAY", "replay0000");
        gateway.allow("ASKER1", "asker10000");
        gateway.allow("TESTER", "tester0000");
        gateway.allow("MAKER2", "maker20000");
        gateway.allow("TAKER2", "taker20000");
        gateway.allow("FIXMKR", "fixmkr0000");
        gateway.allow("FIXTKR", "fixtkr0000");
        gateway.allow("DEFLT1", "deflt10000");
        gateway.allow("DEFLT2", "deflt20000");
        gateway.allow("RISKST", "riskst0000");
        gateway.allow("RSTRCT", "rstrct0000");
        gateway.allow("RATEDP", "ratedp0000");
        gateway.allow("KILLSW", "killsw0000");
        gateway.allow("GROSSX", "grossx0000");
        gateway.allow("FATFNG", "fatfng0000");
        gateway.allow("LOCREQ", "locreq0000");
        gateway.allow("OUCETC", "oucetc0000");
        gateway.allow("HALTCX", "haltcx0000");
        gateway.allow("MELOBY", "meloby0000");
        gateway.allow("MELOSL", "melosl0000");
        gateway.allow("MELOPG", "melopg0000");
        gateway.allow("FIXETC", "fixetc0000");
        gateway.allow("FIXOPT", "fixopt0000");
        gateway.allow("FIXRSK", "fixrsk0000");
        connect();
    }

    Venue(const Venue&)            = delete;
    Venue& operator=(const Venue&) = delete;

    // A new connection to the gateway, the next number.
    void connect() {
        auto connection = std::make_unique<Connection>();
        Connection* to = connection.get();
        connection->id = gateway.connect([to](const char* data, std::size_t length) { to->heard.push_back({ std::string(data, length), to->sent }); });
        connections.push_back(std::move(connection));
        settle();
    }

    // One message to the gateway on a connection, framed as a client frames it: from the account it speaks as, to the
    // venue, that account's next number, sent now; then what the test gives. A header field the test gives is the
    // test's, an account given is the one the connection speaks as from then on, and a number given is the one its
    // account numbers on from.
    void send(std::size_t number, std::string_view type, std::initializer_list<Given> fields) {
        Connection& connection = *connections.at(number - 1);
        BOOST_REQUIRE(!connection.closed && !connection.dropped);
        std::string_view target = "INET";
        std::int64_t sequence = 0;
        for (const Given& given : fields) {
            if (given.tag == Tag::SenderCompID) connection.account = given.value;
            if (given.tag == Tag::TargetCompID) target = given.value;
            if (given.tag == Tag::MsgSeqNum) sequence = std::stoll(std::string(given.value));
        }
        BOOST_REQUIRE(!connection.account.empty());
        auto& next = numbers.try_emplace(connection.account, 1).first->second;
        if (sequence == 0) sequence = next;
        next = sequence + 1;

        std::array<char, 2048> body{};
        protocol::Writer out{ body.data(), body.data() + body.size() };
        out.put(Tag::MsgType, type);
        out.put(Tag::SenderCompID, std::string_view{ connection.account });
        out.put(Tag::TargetCompID, target);
        out.put(Tag::MsgSeqNum, sequence);
        out.put_time(Tag::SendingTime, now);
        for (const Given& given : fields) {
            if (given.tag != Tag::SenderCompID && given.tag != Tag::TargetCompID && given.tag != Tag::MsgSeqNum) out.put(given.tag, given.value);
        }
        BOOST_REQUIRE(!out.overflowed);
        std::array<char, 2048 + 64> frame{};
        const auto framed = protocol::detail::frame("FIX.4.2", body.data(), out.used(body.data()), frame.data());
        ++connection.sent;   // before the gateway hears it, so what it answers at once is heard after this send
        gateway.on_bytes(connection.id, frame.data(), framed);
        settle();
    }

    // The gateway's time moved on, and whatever falls due by then done.
    void elapse(std::int64_t milliseconds) {
        now += milliseconds * 1'000'000;
        settle();
    }

    // The test closes a connection: the gateway is told it has gone.
    void close(std::size_t number) {
        Connection& connection = *connections.at(number - 1);
        BOOST_REQUIRE(!connection.closed && !connection.dropped);
        gateway.disconnect(connection.id);
        connection.dropped = true;
        settle();
    }

    // Has the gateway ended a connection's session by now, so the loop closed it?
    bool closed(std::size_t number) const { return connections.at(number - 1)->closed; }

    // The messages of a type a connection heard, in the order heard: all of them, or those from the test's send of the
    // number given on it onwards.
    std::vector<std::string_view> heard(std::size_t number, std::string_view type, std::size_t from = 0) const {
        std::vector<std::string_view> found;
        for (const auto& each : connections.at(number - 1)->heard) {
            if (each.after >= from && protocol::field(each.text, Tag::MsgType) == type) found.push_back(each.text);
        }
        return found;
    }

    // How many messages the test has sent on a connection.
    std::size_t sent(std::size_t number) const { return connections.at(number - 1)->sent; }

private:
    // The gateway turned at the test's time - what is due fired - and each session it has ended closed, as the venue's
    // loop closes it, until a turn closes nothing.
    void settle() {
        for (bool moved = true; moved;) {
            gateway.tick();
            moved = false;
            for (auto& connection : connections) {
                if (connection->closed || connection->dropped || !gateway.ended(connection->id)) continue;
                gateway.disconnect(connection->id);
                connection->closed = true;
                moved = true;
            }
        }
    }
};

// Logon.First.AMessageBeforeALogonIsClosedUnanswered, a test of Logon.First.
// Says: "The first message should be a logon message."
// Judgement: "the connection is closed without an answer."
BOOST_AUTO_TEST_CASE(Logon_First_AMessageBeforeALogonIsClosedUnanswered) {
    Venue venue;
    venue.send(1, Type::Heartbeat, { { Tag::SenderCompID, "FIXTKR" } });
    const auto never_1 = venue.sent(1);
    BOOST_CHECK(venue.closed(1));
    BOOST_CHECK(venue.heard(1, Type::Logout, never_1).empty());
}

// Logon.Refused.ALogonNamingAnotherTargetIsRefused, a test of Logon.Refused.
// Says: "Your TargetCompID should always be INET."
// Judgement: "a Logout, as FIX answers one."
BOOST_AUTO_TEST_CASE(Logon_Refused_ALogonNamingAnotherTargetIsRefused) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::TargetCompID, "OTHER" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Logout[0], Tag::Text), std::string_view{"it names another target"});
}

// Logon.Refused.ALogonFromAnUnknownSenderIsRefused, a test of Logon.Refused.
// Says: "The SenderCompID as assigned by NASDAQ."
// Judgement: "a Logout, as FIX answers one."
BOOST_AUTO_TEST_CASE(Logon_Refused_ALogonFromAnUnknownSenderIsRefused) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "NOSUCH" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
}

// Logon.HeartBtInt.AnIntervalIsAnsweredAsAskedAndKept, a test of Logon.HeartBtInt.
// Does: "The accepting Logon carries the interval asked for, and the session keeps that interval."
// Judgement: "The specification requires HeartBtInt and gives it no range, so none is enforced."
BOOST_AUTO_TEST_CASE(Logon_HeartBtInt_AnIntervalIsAnsweredAsAskedAndKept) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "5" } });
    venue.elapse(5000);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Logon[0], Tag::HeartBtInt), std::string_view{"5"});
    const auto heard_1_Heartbeat = venue.heard(1, Type::Heartbeat);
    BOOST_REQUIRE_EQUAL(heard_1_Heartbeat.size(), 1u);
}

// Logon.Numbering.AResetFlagIsIgnored, a test of Logon.Numbering.
// Says: "141 ResetSeqNumFlag N Ignored."
// Does: "A Logon's ResetSeqNumFlag (141) is not read"
BOOST_AUTO_TEST_CASE(Logon_Numbering_AResetFlagIsIgnored) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Logout, {  });
    BOOST_CHECK(venue.closed(1));
    venue.connect();
    venue.send(2, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::ResetSeqNumFlag, "Y" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Logon[0], Tag::MsgSeqNum), std::string_view{"1"});
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
    const auto heard_2_Logon = venue.heard(2, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_2_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_2_Logon[0], Tag::MsgSeqNum), std::string_view{"3"});
}

// Logon.Numbering.ALogonBelowTheNumberExpectedIsRefused, a test of Logon.Numbering.
// Judgement: "The specification says nothing of a Logon's MsgSeqNum"
// Does: "A MsgSeqNum below the one expected is refused with a Logout saying so"
BOOST_AUTO_TEST_CASE(Logon_Numbering_ALogonBelowTheNumberExpectedIsRefused) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Logout, {  });
    BOOST_CHECK(venue.closed(1));
    venue.connect();
    venue.send(2, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::MsgSeqNum, "1" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    BOOST_CHECK(venue.closed(2));
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
    const auto heard_2_Logout = venue.heard(2, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_2_Logout.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_2_Logout[0], Tag::Text), std::string_view{"MsgSeqNum lower than expected"});
}

// Logon.Numbering.ALogonPastTheNumberExpectedAsksForTheGap, a test of Logon.Numbering.
// Judgement: "The specification says nothing of a Logon's MsgSeqNum"
// Does: "one past it is accepted and the client is asked to send again from the one expected"
BOOST_AUTO_TEST_CASE(Logon_Numbering_ALogonPastTheNumberExpectedAsksForTheGap) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::MsgSeqNum, "5" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_ResendRequest = venue.heard(1, Type::ResendRequest);
    BOOST_REQUIRE_EQUAL(heard_1_ResendRequest.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_ResendRequest[0], Tag::BeginSeqNo), std::string_view{"1"});
    BOOST_CHECK_EQUAL(protocol::field(heard_1_ResendRequest[0], Tag::EndSeqNo), std::string_view{"0"});
}

// Heartbeat.AQuietIntervalSendsAHeartbeat, a test of Heartbeat.
// Says: "Standard FIX administrative messages are supported."
// Does: "an interval with nothing sent sends a Heartbeat"
BOOST_AUTO_TEST_CASE(Heartbeat_AQuietIntervalSendsAHeartbeat) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.elapse(20000);
    venue.send(1, Type::Heartbeat, {  });
    venue.elapse(10000);
    const auto never_1 = venue.sent(1);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Heartbeat = venue.heard(1, Type::Heartbeat);
    BOOST_REQUIRE_EQUAL(heard_1_Heartbeat.size(), 1u);
    BOOST_CHECK(venue.heard(1, Type::TestRequest, never_1).empty());
}

// Heartbeat.AnIntervalHeardNothingInSendsATestRequest, a test of Heartbeat.
// Does: "an interval with nothing heard sends a Test Request"
// Judgement: "the venue waits the interval exactly, with no transmission time added."
BOOST_AUTO_TEST_CASE(Heartbeat_AnIntervalHeardNothingInSendsATestRequest) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.elapse(30000);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_TestRequest = venue.heard(1, Type::TestRequest);
    BOOST_REQUIRE_EQUAL(heard_1_TestRequest.size(), 1u);
}

// Heartbeat.AnUnansweredTestRequestEndsTheSession, a test of Heartbeat.
// Says: "Standard FIX administrative messages are supported."
// Does: "another interval with nothing heard sends a Logout and closes the connection."
BOOST_AUTO_TEST_CASE(Heartbeat_AnUnansweredTestRequestEndsTheSession) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.elapse(30000);
    venue.elapse(30000);
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_TestRequest = venue.heard(1, Type::TestRequest);
    BOOST_REQUIRE_EQUAL(heard_1_TestRequest.size(), 1u);
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
}

// TestRequest.ATestRequestIsAnsweredWithItsId, a test of TestRequest.
// Says: "Standard FIX administrative messages are supported."
// Does: "A Test Request is answered with a Heartbeat carrying its TestReqID (112)."
BOOST_AUTO_TEST_CASE(TestRequest_ATestRequestIsAnsweredWithItsId) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::TestRequest, { { Tag::TestReqID, "ABC" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Heartbeat = venue.heard(1, Type::Heartbeat);
    BOOST_REQUIRE_EQUAL(heard_1_Heartbeat.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Heartbeat[0], Tag::TestReqID), std::string_view{"ABC"});
}

// Logout.AClientsLogoutIsAnsweredAndClosed, a test of Logout.
// Says: "Standard FIX administrative messages are supported."
// Does: "A client's Logout is answered with a Logout, and the connection is closed."
BOOST_AUTO_TEST_CASE(Logout_AClientsLogoutIsAnsweredAndClosed) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Logout, {  });
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
}

// Logout.ADroppedConnectionKeepsTheSession, a test of Logout.
// Says: "Standard FIX administrative messages are supported."
// Does: "A connection lost without a Logout keeps the session for the same SenderCompID to take up again."
BOOST_AUTO_TEST_CASE(Logout_ADroppedConnectionKeepsTheSession) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.close(1);
    venue.connect();
    venue.send(2, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    const auto never_1 = venue.sent(2);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Logon[0], Tag::MsgSeqNum), std::string_view{"1"});
    const auto heard_2_Logon = venue.heard(2, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_2_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_2_Logon[0], Tag::MsgSeqNum), std::string_view{"2"});
    BOOST_CHECK(venue.heard(2, Type::ResendRequest, never_1).empty());
}

// Resend.ASessionMessageIsFilledByASequenceReset, a test of Resend.
// Says: "Standard FIX administrative messages are supported."
// Does: "a Sequence Reset over each run of numbers that kept nothing - the session's own messages among them."
BOOST_AUTO_TEST_CASE(Resend_ASessionMessageIsFilledByASequenceReset) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::ResendRequest, { { Tag::BeginSeqNo, "1" }, { Tag::EndSeqNo, "0" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_SequenceReset = venue.heard(1, Type::SequenceReset);
    BOOST_REQUIRE_EQUAL(heard_1_SequenceReset.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_SequenceReset[0], Tag::GapFillFlag), std::string_view{"Y"});
    BOOST_CHECK_EQUAL(protocol::field(heard_1_SequenceReset[0], Tag::NewSeqNo), std::string_view{"2"});
}

// Resend.AMessagePastTheNumberExpectedIsAskedFor, a test of Resend.
// Says: "Standard FIX administrative messages are supported."
// Does: "A message numbered past the one expected is not read: the client is asked to send again from the one expected."
BOOST_AUTO_TEST_CASE(Resend_AMessagePastTheNumberExpectedIsAskedFor) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Heartbeat, { { Tag::MsgSeqNum, "5" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_ResendRequest = venue.heard(1, Type::ResendRequest);
    BOOST_REQUIRE_EQUAL(heard_1_ResendRequest.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_ResendRequest[0], Tag::BeginSeqNo), std::string_view{"2"});
    BOOST_CHECK_EQUAL(protocol::field(heard_1_ResendRequest[0], Tag::EndSeqNo), std::string_view{"0"});
}

// Resend.AMessageBelowTheNumberExpectedMarkedPossDupIsDropped, a test of Resend.
// Says: "Always required for retransmitted messages, whether prompted by the sending system or as the result of a resend request."
// Does: "One numbered below it is dropped where it is marked PossDupFlag"
BOOST_AUTO_TEST_CASE(Resend_AMessageBelowTheNumberExpectedMarkedPossDupIsDropped) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Heartbeat, {  });
    venue.send(1, Type::Heartbeat, { { Tag::MsgSeqNum, "2" }, { Tag::PossDupFlag, "Y" } });
    venue.send(1, Type::TestRequest, { { Tag::MsgSeqNum, "3" }, { Tag::TestReqID, "STILL" } });
    const auto never_1 = venue.sent(1);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Heartbeat = venue.heard(1, Type::Heartbeat);
    BOOST_REQUIRE_EQUAL(heard_1_Heartbeat.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Heartbeat[0], Tag::TestReqID), std::string_view{"STILL"});
    BOOST_CHECK(venue.heard(1, Type::Logout, never_1).empty());
}

// Resend.AMessageBelowTheNumberExpectedUnmarkedEndsTheSession, a test of Resend.
// Says: "Always required for retransmitted messages, whether prompted by the sending system or as the result of a resend request."
// Does: "and otherwise ends the session with a Logout."
BOOST_AUTO_TEST_CASE(Resend_AMessageBelowTheNumberExpectedUnmarkedEndsTheSession) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Heartbeat, {  });
    venue.send(1, Type::Heartbeat, { { Tag::MsgSeqNum, "2" } });
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
}

// SequenceReset.AResetModeResetMovesTheNumberExpected, a test of SequenceReset.
// Says: "Standard FIX administrative messages are supported."
// Does: "A Sequence Reset in reset mode moves the number expected to its NewSeqNo (36), whatever its own MsgSeqNum"
BOOST_AUTO_TEST_CASE(SequenceReset_AResetModeResetMovesTheNumberExpected) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::SequenceReset, { { Tag::GapFillFlag, "N" }, { Tag::NewSeqNo, "10" } });
    venue.send(1, Type::Heartbeat, { { Tag::MsgSeqNum, "10" } });
    const auto never_1 = venue.sent(1);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    BOOST_CHECK(venue.heard(1, Type::ResendRequest, never_1).empty());
}

// Reject.SecondLogon.ASecondLogonIsRejected, a test of Reject.SecondLogon.
// Does: "A Logon on a session already logged on is answered with a Reject (3) naming its MsgSeqNum; the session stays logged on."
// Judgement: "The specification does not name a second Logon; it is taken as a session-level rule violation, which FIX answers with a Reject."
BOOST_AUTO_TEST_CASE(Reject_SecondLogon_ASecondLogonIsRejected) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "FIXTKR" }, { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Logon, { { Tag::EncryptMethod, "0" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::TestRequest, { { Tag::TestReqID, "STILL" } });
    const auto never_1 = venue.sent(1);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Reject = venue.heard(1, Type::Reject);
    BOOST_REQUIRE_EQUAL(heard_1_Reject.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Reject[0], Tag::RefSeqNum), std::string_view{"2"});
    const auto heard_1_Heartbeat = venue.heard(1, Type::Heartbeat);
    BOOST_REQUIRE_EQUAL(heard_1_Heartbeat.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Heartbeat[0], Tag::TestReqID), std::string_view{"STILL"});
    BOOST_CHECK(venue.heard(1, Type::Logout, never_1).empty());
}

}

