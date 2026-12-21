#pragma once

// Generated Nasdaq Stock Market Production reference replay: the day a run's journals hold, made again offline.
//
// Usage: nasdaq_reference <run directory> [--config simulator.ini]
//
// The run directory holds what the run's components kept, under the names the settings give them: each engine's
// sequencer's journal, the outbound sequencer's journal and the stream it told. Each engine is run over its
// sequencer's journal, one after another, as the run's engine and its hot standby each ran over the stream; their
// outputs pass through the outbound sequencer in the order the run's journal kept, and what it tells is written to
// reference.told there. The run is its journals' when the two told streams are the same, byte for byte. Nothing the
// run kept is written to: each file is copied beside it, as reference.<name>, and the copy read.

#include "engine/Engine.hpp"
#include "outbound/Outbound.hpp"
#include "restart/Restart.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>

#include "Settings.hpp"

namespace program {

// One journaled frame handed to an engine, as its link hands one.
struct Handed {
    std::string_view frame;
    bool given = false;

    template <typename Reader>
    bool read(Reader&& reader) {
        if (given) return false;
        given = true;
        reader(frame);
        return true;
    }
};

// A file the run kept, copied beside it to be read: the reference never writes to what the run kept.
inline std::string copied(const std::string& run, const std::string& kept) {
    const auto name = std::filesystem::path(kept).filename().string();
    const auto from = std::filesystem::path(run) / name;
    const auto to = std::filesystem::path(run) / ("reference." + name);
    if (!std::filesystem::exists(from)) throw std::runtime_error("the run kept no " + from.string());
    std::filesystem::copy_file(from, to, std::filesystem::copy_options::overwrite_existing);
    return to.string();
}

// An engine run over its sequencer's journal: 1 where the journal is whole, the places its sequencer gave running 1,
// 2, 3 ... with none missing and none twice; a frame no sequencer numbered is counted and handed on as it is.
template <typename Engine>
int replayed(Engine& engine, const std::string& path, const char* sequencer) {
    sim::restart::Journal journal(path);
    const std::size_t held = journal.held();
    std::uint64_t next = 1, broken = 0, unsequenced = 0;
    journal.hand([&](const char* frame, std::size_t length) {
        const std::string_view bytes(frame, length);
        if (const std::uint64_t at = sim::sequence_of(bytes); at == 0) {
            ++unsequenced;
        } else if (at != next++) {
            ++broken;
            next = at + 1;
        }
        Handed handed{ bytes };
        engine.step(handed);
    });
    if (held == 0 || broken != 0) {
        std::printf("REFERENCE JOURNAL BROKEN: %s's journal holds %zu messages, %llu of them out of place\n", sequencer, held, static_cast<unsigned long long>(broken));
        return 0;
    }
    std::printf("REFERENCE JOURNAL WHOLE: %s's journal holds %zu messages, places 1 to %llu (%llu unsequenced)\n", sequencer, held,
                static_cast<unsigned long long>(next - 1), static_cast<unsigned long long>(unsequenced));
    return 1;
}

// The replay, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const std::string& run = options.run;
        const sim::RuntimeConfig& cfg = options.config;
        int whole = 0;   // the journals found whole

        // What the outbound sequencer tells, written as the run's outbound sequencer writes its own.
        const std::string written = (std::filesystem::path(run) / "reference.told").string();
        std::FILE* told = std::fopen(written.c_str(), "wb");
        if (told == nullptr) throw std::runtime_error("cannot write " + written);
        std::uint64_t tells = 0;
        auto tell = [&](const char* bytes, std::size_t length) {
            if (std::fwrite(bytes, 1, length, told) != length) throw std::runtime_error("cannot write " + written);
            ++tells;
        };
        auto broke = [](std::size_t, const char*, std::size_t) {};   // a break the run asked of an engine is in its journal already
        sim::components::Outbound<decltype(tell), decltype(broke)> outbound(tell, broke);
        outbound.keep(copied(run, cfg.restart_outbound));   // the order the run passed on in

        {
            std::atomic<std::uint64_t> trades{0};
            auto emit = [&](const char* bytes, std::size_t length) { outbound.heard(1, 0, std::string_view(bytes, length)); outbound.release(); };
            matching::engine_place = 1;   // its place among the venue's engines, in each id it makes
            sim::components::Engine<decltype(emit), sim::boarda_instruments> engine(emit, trades);
            engine.rule(cfg);   // its trading rules, as the venue's settings give them
            whole += replayed(engine, copied(run, cfg.restart_journal + ".sequencera"), "sequencera");
        }
        {
            std::atomic<std::uint64_t> trades{0};
            auto emit = [&](const char* bytes, std::size_t length) { outbound.heard(2, 0, std::string_view(bytes, length)); outbound.release(); };
            matching::engine_place = 2;   // its place among the venue's engines, in each id it makes
            sim::components::Engine<decltype(emit), sim::boardb_instruments> engine(emit, trades);
            engine.rule(cfg);   // its trading rules, as the venue's settings give them
            whole += replayed(engine, copied(run, cfg.restart_journal + ".sequencerb"), "sequencerb");
        }
        outbound.report();
        std::fclose(told);
        std::printf("REFERENCE told %llu messages, %d of %d journals whole, to %s\n", static_cast<unsigned long long>(tells), whole, 2, written.c_str());
        return whole == 2 ? 0 : 1;
    }
};

}  // namespace program