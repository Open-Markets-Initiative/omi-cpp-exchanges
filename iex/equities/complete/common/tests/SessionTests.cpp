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
#include <vector>
#include "protocols/orderentry/Gateway.hpp"
#include "store/Store.hpp"

// The session tests of Iex.IexEquities.Equities.Complete.Fix.Gateway, as Iex.IexEquities.Equities.Complete.Fix.Gateway.Session.Verification publishes them: each a test of a rule
// Iex.IexEquities.Fix states, run against the venue's Fix gateway with the test as its client.
// Compiled against Iex.IexEquities.OrderEntry.Fix.v3.12 (sha256:dc02189e), Iex.IexEquities.Fix (sha256:f21aa889).
namespace fix_session {

namespace protocol = ::iexequities::order_entry;

// The tags and the message types the tests name, as Iex.IexEquities.OrderEntry.Fix.v3.12 numbers them.
struct Tag {
    static constexpr std::uint32_t BeginSeqNo = 7;
    static constexpr std::uint32_t EndSeqNo = 16;
    static constexpr std::uint32_t GapFillFlag = 123;
    static constexpr std::uint32_t HeartBtInt = 108;
    static constexpr std::uint32_t MsgSeqNum = 34;
    static constexpr std::uint32_t MsgType = 35;
    static constexpr std::uint32_t NewSeqNo = 36;
    static constexpr std::uint32_t PossDupFlag = 43;
    static constexpr std::uint32_t RefSeqNum = 45;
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

// What the gateway writes to the engine: nothing a session test reads.
struct Engine {
    void operator()(const char*, std::size_t) const {}
};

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
    sim::orderentry::Gateway<Engine, TestClock> gateway{ Engine{}, 1, 1, TestClock{ &now } };

    Venue() {
        gateway.allow("MAKER1", "maker10000");
        gateway.allow("TAKER1", "taker10000");
        gateway.allow("ARCLIM", "arclim0000");
        gateway.allow("ARCNET", "arcnet0000");
        gateway.allow("AIQMA1", "aiqma10000");
        gateway.allow("AIQMA2", "aiqma20000");
        gateway.allow("AIQOR1", "aiqor10000");
        gateway.allow("AIQOR2", "aiqor20000");
        gateway.allow("AIQMP1", "aiqmp10000");
        gateway.allow("AIQMP2", "aiqmp20000");
        for (const auto& each : sim::components::listed("../../instruments/Iex.IexEquities.ini", { "ZEXIT ZIEXT ZXIET", "ZJZZT" })) gateway.on_event(each.message);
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
        std::string_view target = "IEXG";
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

// Logon.First.MessageBeforeLogonIsClosedUnanswered, a test of Logon.First.
// Says: "Must always be initiated by Member to IEX."
// Judgement: "the connection is closed without an answer."
BOOST_AUTO_TEST_CASE(Logon_First_MessageBeforeLogonIsClosedUnanswered) {
    Venue venue;
    venue.send(1, Type::Heartbeat, { { Tag::SenderCompID, "MAKER1" } });
    const auto never_1 = venue.sent(1);
    BOOST_CHECK(venue.closed(1));
    BOOST_CHECK(venue.heard(1, Type::Logout, never_1).empty());
}

// Logon.Refused.LogonNamingAnotherTargetIsRefused, a test of Logon.Refused.
// Says: "Members will target "IEXG""
// Judgement: "a Logout, as FIX answers one."
BOOST_AUTO_TEST_CASE(Logon_Refused_LogonNamingAnotherTargetIsRefused) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::TargetCompID, "OTHER" }, { Tag::HeartBtInt, "30" } });
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Logout[0], Tag::Text), std::string_view{"it names another target"});
}

// Logon.Refused.LogonFromUnknownSenderIsRefused, a test of Logon.Refused.
// Says: "IEX-assigned value used to identify firm sending message."
// Judgement: "a Logout, as FIX answers one."
BOOST_AUTO_TEST_CASE(Logon_Refused_LogonFromUnknownSenderIsRefused) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "NOSUCH" }, { Tag::HeartBtInt, "30" } });
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
}

// Logon.HeartBtInt.IntervalIsAnsweredAsAskedAndKept, a test of Logon.HeartBtInt.
// Does: "The accepting Logon carries the interval asked for, and the session keeps that interval."
// Judgement: "The specification recommends low values and gives no range, so none is enforced."
BOOST_AUTO_TEST_CASE(Logon_HeartBtInt_IntervalIsAnsweredAsAskedAndKept) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "5" } });
    venue.elapse(5000);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Logon[0], Tag::HeartBtInt), std::string_view{"5"});
    const auto heard_1_Heartbeat = venue.heard(1, Type::Heartbeat);
    BOOST_REQUIRE_EQUAL(heard_1_Heartbeat.size(), 1u);
}

// Logon.Numbering.LogonAfterLogoutNumbersOn, a test of Logon.Numbering.
// Judgement: "the session lasts the trading day"
// Does: "a Logon numbers on from where its connections left both directions"
BOOST_AUTO_TEST_CASE(Logon_Numbering_LogonAfterLogoutNumbersOn) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Logout, {  });
    BOOST_CHECK(venue.closed(1));
    venue.connect();
    venue.send(2, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Logon[0], Tag::MsgSeqNum), std::string_view{"1"});
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
    const auto heard_2_Logon = venue.heard(2, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_2_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_2_Logon[0], Tag::MsgSeqNum), std::string_view{"3"});
}

// Logon.Numbering.LogonBelowTheNumberExpectedIsRefused, a test of Logon.Numbering.
// Judgement: "The specification says nothing of a Logon's MsgSeqNum"
// Does: "A MsgSeqNum below the one expected is refused with a Logout saying so"
BOOST_AUTO_TEST_CASE(Logon_Numbering_LogonBelowTheNumberExpectedIsRefused) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Logout, {  });
    BOOST_CHECK(venue.closed(1));
    venue.connect();
    venue.send(2, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::MsgSeqNum, "1" }, { Tag::HeartBtInt, "30" } });
    BOOST_CHECK(venue.closed(2));
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
    const auto heard_2_Logout = venue.heard(2, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_2_Logout.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_2_Logout[0], Tag::Text), std::string_view{"MsgSeqNum lower than expected"});
}

// Logon.Numbering.LogonPastTheNumberExpectedAsksForTheGap, a test of Logon.Numbering.
// Judgement: "The specification says nothing of a Logon's MsgSeqNum"
// Does: "one past it is accepted and the client is asked to send again from the one expected"
BOOST_AUTO_TEST_CASE(Logon_Numbering_LogonPastTheNumberExpectedAsksForTheGap) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::MsgSeqNum, "5" }, { Tag::HeartBtInt, "30" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_ResendRequest = venue.heard(1, Type::ResendRequest);
    BOOST_REQUIRE_EQUAL(heard_1_ResendRequest.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_ResendRequest[0], Tag::BeginSeqNo), std::string_view{"1"});
    BOOST_CHECK_EQUAL(protocol::field(heard_1_ResendRequest[0], Tag::EndSeqNo), std::string_view{"0"});
}

// Heartbeat.QuietIntervalSendsAHeartbeat, a test of Heartbeat.
// Says: "The Heartbeat monitors the status of the communication link"
// Does: "an interval with nothing sent sends a Heartbeat"
BOOST_AUTO_TEST_CASE(Heartbeat_QuietIntervalSendsAHeartbeat) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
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

// Heartbeat.IntervalHeardNothingInSendsATestRequest, a test of Heartbeat.
// Does: "an interval with nothing heard sends a Test Request"
// Judgement: "the venue waits the interval exactly, with no transmission time added."
BOOST_AUTO_TEST_CASE(Heartbeat_IntervalHeardNothingInSendsATestRequest) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.elapse(30000);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_TestRequest = venue.heard(1, Type::TestRequest);
    BOOST_REQUIRE_EQUAL(heard_1_TestRequest.size(), 1u);
}

// Heartbeat.UnansweredTestRequestEndsTheSession, a test of Heartbeat.
// Says: "The Heartbeat monitors the status of the communication link"
// Does: "another interval with nothing heard sends a Logout and closes the connection."
BOOST_AUTO_TEST_CASE(Heartbeat_UnansweredTestRequestEndsTheSession) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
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

// TestRequest.TestRequestIsAnsweredWithItsId, a test of TestRequest.
// Says: "The test request message forces a heartbeat from the opposing application."
// Does: "A Test Request is answered with a Heartbeat carrying its TestReqID (112)."
BOOST_AUTO_TEST_CASE(TestRequest_TestRequestIsAnsweredWithItsId) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::TestRequest, { { Tag::TestReqID, "ABC" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Heartbeat = venue.heard(1, Type::Heartbeat);
    BOOST_REQUIRE_EQUAL(heard_1_Heartbeat.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Heartbeat[0], Tag::TestReqID), std::string_view{"ABC"});
}

// Logout.ClientsLogoutIsAnsweredAndClosed, a test of Logout.
// Says: "The logout message initiates or confirms the termination of a FIX session."
// Does: "A client's Logout is answered with a Logout, and the connection is closed."
BOOST_AUTO_TEST_CASE(Logout_ClientsLogoutIsAnsweredAndClosed) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Logout, {  });
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
}

// Logout.DroppedConnectionKeepsTheSession, a test of Logout.
// Judgement: "a connection lost without a Logout does to the session"
// Does: "A connection lost without a Logout keeps the session for the same SenderCompID to take up again."
BOOST_AUTO_TEST_CASE(Logout_DroppedConnectionKeepsTheSession) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.close(1);
    venue.connect();
    venue.send(2, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    const auto never_1 = venue.sent(2);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_Logon[0], Tag::MsgSeqNum), std::string_view{"1"});
    const auto heard_2_Logon = venue.heard(2, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_2_Logon.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_2_Logon[0], Tag::MsgSeqNum), std::string_view{"2"});
    BOOST_CHECK(venue.heard(2, Type::ResendRequest, never_1).empty());
}

// Resend.SessionMessageIsFilledByASequenceReset, a test of Resend.
// Says: "The resend request is sent by the receiving application to initiate the retransmission of messages."
// Does: "a Sequence Reset over each run of numbers that kept nothing - the session's own messages among them."
BOOST_AUTO_TEST_CASE(Resend_SessionMessageIsFilledByASequenceReset) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::ResendRequest, { { Tag::BeginSeqNo, "1" }, { Tag::EndSeqNo, "0" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_SequenceReset = venue.heard(1, Type::SequenceReset);
    BOOST_REQUIRE_EQUAL(heard_1_SequenceReset.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_SequenceReset[0], Tag::GapFillFlag), std::string_view{"Y"});
    BOOST_CHECK_EQUAL(protocol::field(heard_1_SequenceReset[0], Tag::NewSeqNo), std::string_view{"2"});
}

// Resend.MessagePastTheNumberExpectedIsAskedFor, a test of Resend.
// Says: "The resend request is sent by the receiving application to initiate the retransmission of messages."
// Does: "A message numbered past the one expected is not read: the client is asked to send again from the one expected."
BOOST_AUTO_TEST_CASE(Resend_MessagePastTheNumberExpectedIsAskedFor) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Heartbeat, { { Tag::MsgSeqNum, "5" } });
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_ResendRequest = venue.heard(1, Type::ResendRequest);
    BOOST_REQUIRE_EQUAL(heard_1_ResendRequest.size(), 1u);
    BOOST_CHECK_EQUAL(protocol::field(heard_1_ResendRequest[0], Tag::BeginSeqNo), std::string_view{"2"});
    BOOST_CHECK_EQUAL(protocol::field(heard_1_ResendRequest[0], Tag::EndSeqNo), std::string_view{"0"});
}

// Resend.MessageBelowTheNumberExpectedMarkedPossDupIsDropped, a test of Resend.
// Says: "43 PossDupFlag Indicates possible retransmission of message with this sequence number"
// Does: "One numbered below it is dropped where it is marked PossDupFlag"
BOOST_AUTO_TEST_CASE(Resend_MessageBelowTheNumberExpectedMarkedPossDupIsDropped) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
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

// Resend.MessageBelowTheNumberExpectedUnmarkedEndsTheSession, a test of Resend.
// Says: "43 PossDupFlag Indicates possible retransmission of message with this sequence number"
// Does: "and otherwise ends the session with a Logout."
BOOST_AUTO_TEST_CASE(Resend_MessageBelowTheNumberExpectedUnmarkedEndsTheSession) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Heartbeat, {  });
    venue.send(1, Type::Heartbeat, { { Tag::MsgSeqNum, "2" } });
    BOOST_CHECK(venue.closed(1));
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    const auto heard_1_Logout = venue.heard(1, Type::Logout);
    BOOST_REQUIRE_EQUAL(heard_1_Logout.size(), 1u);
}

// SequenceReset.ResetModeResetMovesTheNumberExpected, a test of SequenceReset.
// Says: "reset the incoming sequence number on the opposing side."
// Does: "A Sequence Reset in reset mode moves the number expected to its NewSeqNo (36), whatever its own MsgSeqNum"
BOOST_AUTO_TEST_CASE(SequenceReset_ResetModeResetMovesTheNumberExpected) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::SequenceReset, { { Tag::GapFillFlag, "N" }, { Tag::NewSeqNo, "10" } });
    venue.send(1, Type::Heartbeat, { { Tag::MsgSeqNum, "10" } });
    const auto never_1 = venue.sent(1);
    const auto heard_1_Logon = venue.heard(1, Type::Logon);
    BOOST_REQUIRE_EQUAL(heard_1_Logon.size(), 1u);
    BOOST_CHECK(venue.heard(1, Type::ResendRequest, never_1).empty());
}

// Reject.SecondLogon.SecondLogonIsRejected, a test of Reject.SecondLogon.
// Does: "A Logon on a session already logged on is answered with a Reject (3) naming its MsgSeqNum; the session stays logged on."
// Judgement: "The specification does not name a second Logon; it is taken as a session-level rule violation, which it answers with a Reject."
BOOST_AUTO_TEST_CASE(Reject_SecondLogon_SecondLogonIsRejected) {
    Venue venue;
    venue.send(1, Type::Logon, { { Tag::SenderCompID, "MAKER1" }, { Tag::HeartBtInt, "30" } });
    venue.send(1, Type::Logon, { { Tag::HeartBtInt, "30" } });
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

