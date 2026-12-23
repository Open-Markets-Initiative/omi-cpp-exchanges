#pragma once

#include "protocols/ipc/IpcBus.hpp"
#include "restart/Restart.hpp"
#include "run/Components.hpp"
#include "schedule/Schedule.hpp"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace sim::components {

// The sequencer of one matching engine: everything bound for the engine - each gateway's orders and
// cancels - put into one order, the order it reads them in, with the venue's schedule among them:
// each change of phase, and what the day asks of the engine, put in order when its time comes, before
// the links are read. Each is stamped with its place in that order and the time it was put there,
// and handed to the engine on one link. Whatever reached it from many producers at once reaches the
// engine one after another, in one order the engine and everything after it agree on.
template <typename Emit>
class Sequencer {
    // What the schedule asks, put in order as what it reads is: written through the sequencer's own stamping.
    struct Inject {
        Sequencer* to;
        void operator()(const char* frame, std::size_t length) const { to->sequence(std::string_view(frame, length)); }
    };
public:
    // The venue's schedule it puts in order: its times, what its settings turn off and how often it asks,
    // set as a served venue's settings say before it is served.
    using Scheduling = Schedule<Inject>;

    // What the startup run asks of the schedule, which keeps no time: a scheduled change by its place, or a
    // question of the auction collecting. The run's thread tells it, and the sequencer's makes it on its next pass,
    // before it reads its links, so it is put in order where the day's own link put it; one at a time, the run
    // waiting for it as for a link, drained once made.
    class Asks final : public sim::Link {
    public:
        static constexpr int Indicate = -1;   // what the auction collecting would cross at

        void tell(int asked) {
            asked_.store(asked, std::memory_order_relaxed);
            told_.fetch_add(1, std::memory_order_release);
        }

        // The one told and not yet made, where there is one.
        bool owed(int& asked) const {
            if (made_.load(std::memory_order_relaxed) == told_.load(std::memory_order_acquire)) return false;
            asked = asked_.load(std::memory_order_relaxed);
            return true;
        }

        void made() { made_.fetch_add(1, std::memory_order_release); }

        bool drained() const override { return made_.load(std::memory_order_acquire) == told_.load(std::memory_order_acquire); }
        const std::string& name() const override { return name_; }

    private:
        std::atomic<int>           asked_{0};
        std::atomic<std::uint64_t> told_{0};
        std::atomic<std::uint64_t> made_{0};
        std::string                name_ = "startup run -> schedule";
    };

    Scheduling& schedule() { return schedule_; }

    // Serve the schedule on the clock, its day starting on the sequencer's first pass once every instrument the store
    // lists is in order: nothing reaches the engine before them, so a day started sooner would make its first change
    // late by as long as the listing took.
    template <typename... Served>
    void serve(const Served&... served) { start_ = [this, served...] { schedule_.serve(served...); }; }

    // The startup run asks for a scheduled change, or what the auction collecting would cross at: made on the
    // sequencer's next pass, the run waiting on `asks()` until it is.
    void ask(const typename Scheduling::Scheduled& scheduled) { asks_.tell(static_cast<int>(&scheduled - Scheduling::schedule.data())); }
    void indicate() { asks_.tell(Asks::Indicate); }
    const sim::Link& asks() const { return asks_; }

    explicit Sequencer(Emit emit) : emit_(std::move(emit)), schedule_(Inject{ this }) {}

    Sequencer(const Sequencer&)            = delete;
    Sequencer& operator=(const Sequencer&) = delete;

    // A served venue's sequencer: keeps everything it hands its engine in the journal at `path`, and
    // carries on the day one already there holds - handed to the engine on its first pass, before
    // it takes anything new.
    void keep(const std::string& path) { journal_.emplace(path); }

    // How many of the instruments the store lists for its engine it has put in order.
    std::size_t listed() const { return listed_; }

    // One pass: at most one message off each link it reads, in the order they are given, so no
    // producer waits behind another - each numbered and handed on. False when none had one, which
    // is what tells a component thread to back off.
    // The instrument store's link is the first it is handed, and it reads that link alone until it has put
    // every instrument the store lists for its engine in order - as many as each of them says, none known
    // before the first: nothing else reaches the engine before them, whichever component came up first.
    template <typename Listed, typename ExchangeStateLink, typename... Inbound>
    bool step(Listed& listed, ExchangeStateLink& exchange_state, Inbound&... inbound) {
        if (journal_ && !carried_) return carry_on();
        if (listing_ == 0 || listed_ < listing_) {
            if (!take(listed)) return false;
            ++listed_;
            say();
            return true;
        }
        if (!exchange_state_in_) {
            const bool worked = take(exchange_state);
            say();
            return worked;
        }
        return each(listed, exchange_state, inbound...);
    }

    // Every link in turn, once every instrument is in order.
    template <typename... Inbound>
    bool each(Inbound&... inbound) {
        bool worked = injected();   // what the schedule has due, put in order before what the links bring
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
            else if (frame[2] == IpcType::MakeChange && asked_again_ > 0) --asked_again_;   // the change before it was an operator's, which the day does not ask again
            if (const std::uint64_t place = sim::sequence_of(std::string_view(frame, length)); place != 0) sequence_ = place;
            if (frame[2] == IpcType::ExchangeStateEnd) exchange_state_in_ = true;   // the day's exchange state, in already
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

    // What the schedule has to put in order now: what the startup run asked, then every change, question,
    // time and book request due by the venue's clock, each stamped and handed on before the links are read.
    bool injected() {
        if (start_) {   // a served schedule's day starts now, every instrument in order
            const auto start = std::move(start_);
            start_ = nullptr;
            start();
        }
        bool worked = false;
        int asked = 0;
        if (asks_.owed(asked)) {
            if (asked >= 0) schedule_.request(Scheduling::schedule[static_cast<std::size_t>(asked)]);
            else if (asked == Asks::Indicate) schedule_.indicate();
            asks_.made();
            worked = true;
        }
        while (schedule_.step()) worked = true;
        return worked;
    }

    template <typename Inbound>
    bool take(Inbound& inbound) {
        return inbound.read([this](std::string_view message) { sequence(message); });
    }

    // One message put in order: stamped with its place and the time, and handed on.
    // An operator's adjustment of the schedule it holds is applied where it is read among them, then put in order as any is.
    // An operator's change is made by that schedule where it is read - its Phase Request put in order first - then put in order as any is.
    void sequence(std::string_view message) {
        if (const auto adjusted = sim::adjustment(message)) {   // the schedule adjusted, as market operations asks
            schedule_.adjust(adjusted->change, adjusted->due, adjusted->instrument);
        }
        if (const auto made = sim::made_change(message)) {   // an operator's change made now, as market operations asks
            making_ = true;
            schedule_.make(made->change, made->reason, made->instrument);
            making_ = false;
        }
        if (exchange_state_in_ && sim::exchange_state::is_exchange_state(message)) {
            std::printf("EXCHANGE STATE said again after one was in: left out\n");
            return;
        }
        frame_.assign(message.data(), message.size());
        if (frame_.size() > 2 && frame_[2] == IpcType::ExchangeStateEnd) {
            exchange_state_in_ = true;
        }
        if (asked_again_ > 0 && !making_ && frame_[2] == IpcType::PhaseRequest) {
            // A change of phase the journal holds, asked for again by a day started again: the
            // engine made it before the venue stopped, and has made it again from the journal.
            --asked_again_;
            return;
        }
        if (frame_.size() >= 3 + sizeof(ipc_ns::instrument_message) && frame_[2] == IpcType::Instrument) {
            listing_ = static_cast<std::size_t>(ipc_ns::instrument_message::parse(reinterpret_cast<std::byte*>(frame_.data()) + 3)->listed.get().value());
        }
        if (!sim::stamp_sequence(frame_.data(), frame_.size(), sequence_ + 1, sim::send_time_nanos())) {
            // A frame of no kind an engine is sent: handed on as it is, and said so.
            std::printf("UNSEQUENCED frame of kind '%c' handed to the engine as it is\n", message.size() > 2 ? message[2] : '?');
            hand();
            return;
        }
        ++sequence_;
        hand();
    }

    Emit          emit_;
    std::string   frame_;          // the message being stamped, kept so it costs no allocation once grown
    std::uint64_t sequence_ = 0;   // the last place it gave
    std::size_t   listing_ = 0;    // the instruments the store lists for its engine, as its messages say: none known before the first
    std::size_t   listed_ = 0;     // how many of them it has put in order
    bool          exchange_state_in_ = false;   // the exchange state's end is in order: what it carried is in
    std::optional<sim::restart::Journal> journal_;   // where a served venue keeps what it hands its engine
    sim::restart::Unsaid unsaid_;    // what the pass put in order, until its journal is with the system
    bool          carried_ = false;  // the day its journal held is handed on
    std::size_t   asked_again_ = 0;  // changes of phase in the journal, which the day started again asks for again
    Scheduling    schedule_;       // the venue's schedule, put in order as it comes due
    Asks          asks_;           // what the startup run asks of it, made on the next pass
    std::function<void()> start_;  // a served schedule's start, made once every instrument is in order
    bool          making_ = false; // is the schedule making an operator's change, whose Phase Request is never one asked again
};

}