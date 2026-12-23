#pragma once

// Generated Nasdaq Stock Market Production timing: what the way from sequencera to its engine costs.
//
// Usage: nasdaq_timing <journal> <directory> <gap nanoseconds> <sequencer core> <engine core> [--config simulator.ini]
//
// The journal is the one sequencera kept in a run. Its messages are offered to the sequencer again, one each gap, on as
// many producers' links as the venue's sequencer reads; it puts them in order, keeps them in a journal of its own in the
// directory, and hands them over the ring to the engine, each on its core and neither sleeping. A message is timed from
// when it was due until the engine has it; with a gap of 0, where everything is due at once, the whole run is. The ring
// carries each message as the run's journal holds it, so the engine's events, written to the directory as `events`, are
// the same from every build: compare them before comparing times.

#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "restart/Restart.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SharedRing.hpp"
#include "SimulatorConfiguration.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <pthread.h>
#include <sched.h>
#include <unistd.h>

#include "Settings.hpp"

namespace program {

// The link a message came in by: the instrument store's and the exchange state's the sequencer reads alone, before the rest.
enum class Way { Listed, ExchangeState, Producer };

inline Way way([[maybe_unused]] std::string_view message) {
    if (message[2] == sim::IpcType::Instrument) return Way::Listed;
    if (sim::exchange_state::is_exchange_state(message)) return Way::ExchangeState;
    return Way::Producer;
}

inline std::int64_t now() { return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

inline void pin(int core) {
    cpu_set_t set;
    CPU_ZERO(&set);
    CPU_SET(static_cast<std::size_t>(core), &set);
    if (::pthread_setaffinity_np(::pthread_self(), sizeof set, &set) != 0) throw std::runtime_error("cannot run on core " + std::to_string(core));
}

// The journal's messages, offered one after another, each as it is due.
struct Offers {
    const std::vector<std::string>& messages;
    std::int64_t start = 0;
    std::int64_t gap = 0;
    std::size_t next = 0;

    std::int64_t due(std::size_t at) const { return start + static_cast<std::int64_t>(at) * gap; }
};

// One of the sequencer's links, offering the next message where it is this link's and it is due.
struct Offered {
    Offers& offers;
    Way by;

    template <typename Reader>
    bool read(Reader&& reader) {
        if (offers.next == offers.messages.size() || way(offers.messages[offers.next]) != by) return false;
        if (offers.gap > 0 && now() < offers.due(offers.next)) return false;
        reader(std::string_view(offers.messages[offers.next++]));
        return true;
    }
};

// The engine's end of the ring, noting when the engine has each message.
struct Noted {
    sim::IpcRing& ring;
    std::vector<std::int64_t>& had;

    template <typename Reader>
    bool read(Reader&& reader) {
        return ring.read([&](std::string_view message) {
            had.push_back(now());
            reader(message);
        });
    }
};

// The timing, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        [[maybe_unused]] const sim::RuntimeConfig& cfg = options.config;
        std::vector<std::string> messages;
        sim::restart::read_journal(options.journal, [&](std::string_view message) { messages.emplace_back(message); });
        if (messages.empty()) throw std::runtime_error("no messages in " + options.journal);

        const std::string kept = (std::filesystem::path(options.directory) / "timing.journal").string();
        const std::string written = (std::filesystem::path(options.directory) / "events").string();
        std::filesystem::remove(kept);

        const std::string name = "timing " + std::to_string(::getpid());
        sim::IpcRing::create(name);
        std::vector<std::int64_t> had;       // when the engine had each message
        had.reserve(messages.size());
        std::string events;                  // everything the engine said
        events.reserve(std::size_t{ 256 } << 20);
        std::atomic<bool> ready{ false };
        std::atomic<std::uint64_t> trades{ 0 };

        std::thread engine_thread([&] {
            pin(options.engine);
            sim::IpcRing ring(name, sim::IpcRing::End::Reads);
            Noted noted{ ring, had };
            auto emit = [&](const char* bytes, std::size_t length) { events.append(bytes, length); };
            matching::engine_place = 1;   // its place among the venue's engines, in each id it makes
            sim::components::Engine<decltype(emit), sim::boarda_instruments> engine(emit, trades);
            engine.rule(cfg);   // its trading rules, as the venue's settings give them
            ready.store(true, std::memory_order_release);
            while (had.size() < messages.size()) engine.step(noted);
        });

        pin(options.sequencer);
        sim::IpcRing ring(name, sim::IpcRing::End::Writes);
        std::size_t handed = 0;
        auto emit = [&](const char* bytes, std::size_t length) {
            if (handed == messages.size() || sim::sequence_of(std::string_view(bytes, length)) != sim::sequence_of(messages[handed])) {
                std::fprintf(stderr, "message %zu of the journal was put in order at another place: an operator's change of the schedule is in it, which this cannot time\n", handed + 1);
                sim::IpcRing::discard(name);
                std::_Exit(1);
            }
            sim::routes::carry<sim::routes::complete_inbound_sequencer_matching_engine>(ring, messages[handed].data(), messages[handed].size());
            ++handed;
        };
        sim::components::Sequencer<decltype(emit)> sequencer(emit);
        sequencer.keep(kept);
        while (!ready.load(std::memory_order_acquire)) {}

        Offers offers{ messages, now() + 1'000'000, options.gap };
        Offered listed{ offers, Way::Listed };
        Offered exchange_state{ offers, Way::ExchangeState };
        Offered producer1{ offers, Way::Producer };
        Offered producer2{ offers, Way::Producer };
        Offered producer3{ offers, Way::Producer };
        Offered producer4{ offers, Way::Producer };
        Offered producer5{ offers, Way::Producer };
        Offered producer6{ offers, Way::Producer };
        Offered producer7{ offers, Way::Producer };
        Offered producer8{ offers, Way::Producer };
        Offered producer9{ offers, Way::Producer };
        while (now() < offers.start) {}
        while (handed < messages.size()) sequencer.step(listed, exchange_state, producer1, producer2, producer3, producer4, producer5, producer6, producer7, producer8, producer9);
        engine_thread.join();
        sim::IpcRing::discard(name);

        std::FILE* out = std::fopen(written.c_str(), "wb");
        if (out == nullptr || std::fwrite(events.data(), 1, events.size(), out) != events.size() || std::fclose(out) != 0) throw std::runtime_error("cannot write " + written);

        const double whole = static_cast<double>(had.back() - offers.start);
        std::printf("TIMING %zu messages, gap %lld ns, 9 producers: %.1f ns a message\n", messages.size(), options.gap, whole / static_cast<double>(messages.size()));
        if (options.gap > 0) {
            std::vector<std::int64_t> took(had.size());
            for (std::size_t at = 0; at < had.size(); ++at) took[at] = had[at] - offers.due(at);
            std::sort(took.begin(), took.end());
            const auto part = [&](double share) { return static_cast<long long>(took[std::min(took.size() - 1, static_cast<std::size_t>(share * static_cast<double>(took.size())))]); };
            std::printf("TIMING from due to the engine: median %lld ns, 90%% %lld, 99%% %lld, 99.9%% %lld\n", part(0.5), part(0.9), part(0.99), part(0.999));
        }
        return 0;
    }
};

}  // namespace program