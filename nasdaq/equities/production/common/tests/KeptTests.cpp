#define BOOST_TEST_MODULE kept_tests
#include <boost/test/included/unit_test.hpp>

#include <csignal>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <sys/wait.h>
#include <unistd.h>

#include "sequencer/Sequencer.hpp"
#include "outbound/Outbound.hpp"
#include "restart/Restart.hpp"

// What a component of Nasdaq Stock Market Production that decides an order says, its journal holds already: each is run in a process of
// its own, killed as it says its first message, its second and so on, and started again over the journal it left.
namespace {

namespace ipc_ns = sim::ipc_ns;

// What a run said, each message framed as its Ipc frames it.
using Said = std::vector<std::string>;

// A link with messages waiting on it.
struct Held {
    std::deque<std::string> messages;

    template <typename Reader>
    bool read(Reader&& reader) {
        if (messages.empty()) return false;
        const std::string message = std::move(messages.front());
        messages.pop_front();
        reader(std::string_view(message));
        return true;
    }
};

// A message of the Ipc, every field zero but its last byte, which tells it from another.
template <typename Struct>
std::string framed(char type, char mark) {
    std::string frame(3 + sizeof(Struct), '\0');
    const std::uint16_t length = static_cast<std::uint16_t>(1 + sizeof(Struct));
    std::memcpy(frame.data() + 0, &length, sizeof length);
    frame[2] = type;
    frame.back() = mark;
    return frame;
}

// The file a test's component keeps, none there yet.
std::string journal(const char* test) {
    const std::string path = (std::filesystem::temp_directory_path() / (std::string(test) + "." + std::to_string(::getpid()))).string();
    std::filesystem::remove(path);
    return path;
}

// What a component said before it was killed as it said its message of that count: run(say) runs it in a process of its
// own, which say() ends. A run that said fewer ends by itself, and `killed` is false.
using Say = std::function<void(const char*, std::size_t)>;

Said killed_at(std::size_t count, const std::function<void(const Say&)>& run, bool& killed) {
    int ends[2];
    BOOST_REQUIRE_EQUAL(::pipe(ends), 0);
    std::fflush(nullptr);
    const pid_t child = ::fork();
    BOOST_REQUIRE(child >= 0);
    if (child == 0) {
        ::close(ends[0]);
        std::size_t said = 0;
        run([&](const char* bytes, std::size_t length) {
            if (::write(ends[1], bytes, length) != static_cast<ssize_t>(length)) ::_exit(3);
            if (++said == count) ::kill(::getpid(), SIGKILL);
        });
        ::_exit(0);
    }
    ::close(ends[1]);
    std::string bytes;
    char part[4096];
    for (ssize_t got; (got = ::read(ends[0], part, sizeof part)) > 0;) bytes.append(part, static_cast<std::size_t>(got));
    ::close(ends[0]);
    int status = 0;
    BOOST_REQUIRE_EQUAL(::waitpid(child, &status, 0), child);
    killed = WIFSIGNALED(status) && WTERMSIG(status) == SIGKILL;
    BOOST_REQUIRE(killed || (WIFEXITED(status) && WEXITSTATUS(status) == 0));

    Said said;
    for (std::size_t at = 0; at + 3 <= bytes.size();) {
        std::uint16_t length = 0;
        std::memcpy(&length, bytes.data() + at + 0, sizeof length);
        said.emplace_back(bytes, at, 2 + std::size_t{length});
        at += 2 + std::size_t{length};
    }
    return said;
}

// A sequencer over the journal at `path`, what it reads waiting on its links - two orders from each of three producers,
// told from another run's by `mark` - run until it has nothing more to do.
template <typename Emit>
void sequence(const std::string& path, char mark, Emit emit) {
    sim::components::Sequencer<Emit> sequencer(emit);
    sequencer.keep(path);
    Held listed;
    std::string instrument = framed<ipc_ns::instrument_message>(sim::IpcType::Instrument, mark);
    ipc_ns::instrument_message::parse(reinterpret_cast<std::byte*>(instrument.data()) + 3)->listed.set(1);
    listed.messages.push_back(instrument);
    Held exchange_state;
    auto carried = [&](const char* bytes, std::size_t length) { exchange_state.messages.emplace_back(bytes, length); };
    sim::exchange_state::emit_start(carried, 0, std::string_view{});
    sim::exchange_state::emit_end(carried, 0, std::string_view{}, 0, sim::exchange_state::basis);
    Held first, second, third;
    for (Held* producer : { &first, &second, &third }) {
        for (int order = 0; order < 2; ++order) producer->messages.push_back(framed<ipc_ns::new_order_message>(sim::IpcType::NewOrder, mark));
    }
    while (sequencer.step(listed, exchange_state, first, second, third)) {}
}

// A file holding exactly `bytes`.
void written(const std::string& path, const std::string& bytes) {
    std::FILE* out = std::fopen(path.c_str(), "wb");
    BOOST_REQUIRE(out != nullptr);
    BOOST_REQUIRE_EQUAL(std::fwrite(bytes.data(), 1, bytes.size(), out), bytes.size());
    std::fclose(out);
}

}  // namespace

BOOST_AUTO_TEST_CASE(VerifyANewJournalStatesTheProtocolItHolds) {
    const std::string path = journal("journal_states");
    { sim::restart::Journal kept(path); }
    std::FILE* in = std::fopen(path.c_str(), "rb");
    BOOST_REQUIRE(in != nullptr);
    std::string first(sim::restart::statement(sim::restart::journal_statement).size(), '\0');
    const std::size_t got = std::fread(first.data(), 1, first.size(), in);
    std::fclose(in);
    BOOST_CHECK_EQUAL(got, first.size());
    BOOST_CHECK_EQUAL(first, sim::restart::statement(sim::restart::journal_statement));
    std::filesystem::remove(path);
}

BOOST_AUTO_TEST_CASE(VerifyAJournalOfAnotherProtocolIsRefused) {
    const std::string path = journal("journal_another");
    written(path, std::string(sim::restart::journal_statement.opening) + "Another.Venue.Ipc.v1" + std::string(sim::restart::journal_statement.ending));
    BOOST_CHECK_THROW(sim::restart::Journal kept(path), std::runtime_error);
    std::filesystem::remove(path);
}

BOOST_AUTO_TEST_CASE(VerifyAJournalStatingNoProtocolIsRefused) {
    const std::string path = journal("journal_none");
    written(path, framed<ipc_ns::new_order_message>(sim::IpcType::NewOrder, 'a'));
    BOOST_CHECK_THROW(sim::restart::Journal kept(path), std::runtime_error);
    std::filesystem::remove(path);
}

BOOST_AUTO_TEST_CASE(VerifyAJournalCutShortInItsStatementStartsAgain) {
    const std::string path = journal("journal_cut");
    const std::string said = sim::restart::statement(sim::restart::journal_statement);
    written(path, said.substr(0, said.size() / 2));
    {
        sim::restart::Journal kept(path);
        BOOST_CHECK_EQUAL(kept.held(), 0u);
    }
    BOOST_CHECK_EQUAL(std::filesystem::file_size(path), said.size());
    std::filesystem::remove(path);
}

BOOST_AUTO_TEST_CASE(VerifySequencerKilledAndStartedAgainGivesNoPlaceTwice) {
    const std::string path = journal("sequencer_kept");
    std::size_t kills = 0;
    for (std::size_t count = 1;; ++count) {
        std::filesystem::remove(path);
        bool killed = false;
        const Said said = killed_at(count, [&](const Say& say) { sequence(path, 'a', [&](const char* bytes, std::size_t length) { say(bytes, length); }); }, killed);
        if (!killed) break;
        ++kills;
        BOOST_REQUIRE_EQUAL(said.size(), count);

        Said kept;
        sim::restart::read_journal(path, [&](std::string_view message) { kept.emplace_back(message); });
        BOOST_CHECK_MESSAGE(kept.size() >= said.size(), "killed at message " << count << ", its engine was handed " << said.size() << " and its journal holds " << kept.size());

        std::map<std::uint64_t, std::string> placed;   // each place given, and what it was given
        for (const auto& message : said) placed.emplace(sim::sequence_of(message), message);
        sequence(path, 'b', [&](const char* bytes, std::size_t length) {
            const std::string message(bytes, length);
            const auto place = sim::sequence_of(message);
            if (place == 0) return;
            const auto [at, given] = placed.emplace(place, message);
            BOOST_CHECK_MESSAGE(given || at->second == message, "killed at message " << count << ", place " << place << " was given to two different messages");
        });
    }
    BOOST_CHECK_GE(kills, 6u);   // every order of the run, at least
    std::filesystem::remove(path);
}

namespace {

// A message of no kind the outbound sequencer acts on, so it goes on as it is, told from another by its one byte.
std::string plain(char mark) {
    std::string frame(3 + 1, '\0');
    const std::uint16_t length = 1 + 1;
    std::memcpy(frame.data() + 0, &length, sizeof length);
    frame[2] = 1;
    frame.back() = mark;
    return frame;
}

}  // namespace

BOOST_AUTO_TEST_CASE(VerifyOutboundKilledAndStartedAgainTellsTheDayInTheOrderItToldIt) {
    const std::string path = journal("outbound_kept");
    auto broke = [](std::size_t, const char*, std::size_t) {};
    std::size_t kills = 0;
    for (std::size_t count = 1;; ++count) {
        std::filesystem::remove(path);
        bool killed = false;
        const Said said = killed_at(count, [&](const Say& say) {
            auto tell = [&](const char* bytes, std::size_t length) { say(bytes, length); };
            sim::components::Outbound<decltype(tell), decltype(broke)> outbound(tell, broke);
            outbound.keep(path);
            // Its loop's passes: the second engine's event is there first, then two of the first's.
            outbound.heard(2, 0, plain('x'));
            outbound.heard(1, 0, plain('y'));
            outbound.release();
            outbound.heard(1, 0, plain('z'));
            outbound.release();
        }, killed);
        if (!killed) break;
        ++kills;

        // Started again, the first engine's events, made again, reach it first.
        Said again;
        auto tell = [&](const char* bytes, std::size_t length) { again.emplace_back(bytes, length); };
        sim::components::Outbound<decltype(tell), decltype(broke)> outbound(tell, broke);
        outbound.keep(path);
        for (const char mark : { 'y', 'z' }) outbound.heard(1, 0, plain(mark));
        outbound.heard(2, 0, plain('x'));
        outbound.release();
        BOOST_REQUIRE_EQUAL(again.size(), 3u);
        for (std::size_t at = 0; at < said.size(); ++at) {
            BOOST_CHECK_MESSAGE(again[at] == said[at], "killed at message " << count << ", message " << at + 1 << " told was '" << said[at].back() << "' and, told again, '" << again[at].back() << "'");
        }
    }
    BOOST_CHECK_EQUAL(kills, 3u);
    std::filesystem::remove(path);
}