#pragma once

#include "protocols/ipc/IpcBus.hpp"
#include "restart/Restart.hpp"

#include <cstdint>
#include <cstdio>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace sim::components {

// The sequencer of one matching engine: everything bound for the engine - each gateway's orders and
// cancels, the day's requests - put into one order, the order it reads them in, each stamped with its
// place in that order and the time it was put there, and handed to the engine on one link. Whatever
// reached it from many producers at once reaches the engine one after another, in one order the
// engine and everything after it agree on.
template <typename Emit>
class Sequencer {
public:
    explicit Sequencer(Emit emit) : emit_(std::move(emit)) {}

    Sequencer(const Sequencer&)            = delete;
    Sequencer& operator=(const Sequencer&) = delete;

    // A served venue's sequencer: keeps everything it hands its engine in the journal at `path`, and
    // carries on the day one already there holds - handed to the engine on its first pass, before
    // it takes anything new.
    void keep(const std::string& path) { journal_.emplace(path); }

    // One pass: at most one message off each link it reads, in the order they are given, so no
    // producer waits behind another - each numbered and handed on. False when none had one, which
    // is what tells a component thread to back off.
    template <typename... Inbound>
    bool step(Inbound&... inbound) {
        if (journal_ && !carried_) return carry_on();
        bool worked = false;
        ((worked = take(inbound) || worked), ...);
        say();
        return worked;
    }

    // The last place it gave: how many messages it has put in its engine's order.
    std::uint64_t sequenced() const { return sequence_; }

private:
    // The day the journal holds, handed to the engine as it was put in order, each message with the
    // place and time it was given then: once, on the first pass. Each change of phase in it is one the
    // day asked for before the venue stopped, which the day, started again, asks for again.
    bool carry_on() {
        carried_ = true;
        const std::size_t held = journal_->held();
        journal_->hand([this](const char* frame, std::size_t length) {
            if (frame[2] == IpcType::PhaseRequest) ++asked_again_;
            if (const std::uint64_t place = sim::sequence_of(std::string_view(frame, length)); place != 0) sequence_ = place;
            emit_(frame, length);
        });
        if (held > 0)
            std::printf("SEQUENCER carried the day in %s on: %zu messages, to place %llu, %zu of them changes of phase\n", journal_->path().c_str(), held, (unsigned long long)sequence_, asked_again_);
        return true;
    }

    // What it put in order, for its engine: kept first where it keeps a journal, and held until the pass's is with the
    // system (say); handed on at once where it keeps none.
    void hand() {
        if (!journal_) {
            emit_(frame_.data(), frame_.size());
            return;
        }
        journal_->write(frame_.data(), frame_.size());
        unsaid_.hold(0, frame_.data(), frame_.size());
    }

    // The pass's journal handed to the system, then what it holds to the engine: the engine never reads a place the
    // journal does not hold, so one killed at any moment and started again gives no place twice.
    void say() {
        if (!journal_) return;
        journal_->flush();
        unsaid_.say([this](std::size_t, const char* frame, std::size_t length) { emit_(frame, length); });
    }

    template <typename Inbound>
    bool take(Inbound& inbound) {
        return inbound.read([this](std::string_view message) {
            frame_.assign(message.data(), message.size());
            if (asked_again_ > 0 && frame_[2] == IpcType::PhaseRequest) {
                // A change of phase the journal holds, asked for again by a day started again: the
                // engine made it before the venue stopped, and has made it again from the journal.
                --asked_again_;
                return;
            }
            if (!sim::stamp_sequence(frame_.data(), frame_.size(), sequence_ + 1, sim::send_time_nanos())) {
                // A frame of no kind an engine is sent: handed on as it is, and said so.
                std::printf("UNSEQUENCED frame of kind '%c' handed to the engine as it is\n", message.size() > 2 ? message[2] : '?');
                hand();
                return;
            }
            ++sequence_;
            hand();
        });
    }

    Emit          emit_;
    std::string   frame_;          // the message being stamped, kept so it costs no allocation once grown
    std::uint64_t sequence_ = 0;   // the last place it gave
    std::optional<sim::restart::Journal> journal_;   // where a served venue keeps what it hands its engine
    sim::restart::Unsaid unsaid_;    // what the pass put in order, until its journal is with the system
    bool          carried_ = false;  // the day its journal held is handed on
    std::size_t   asked_again_ = 0;  // changes of phase in the journal, which the day started again asks for again
};

}