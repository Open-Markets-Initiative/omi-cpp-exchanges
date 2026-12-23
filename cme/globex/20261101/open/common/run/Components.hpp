#pragma once

#include "protocols/ipc/IpcBus.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <initializer_list>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

namespace sim {

// The widest framed ipc message, so a queue slot always holds one whole message. Sized from
// the generated ipc structs: change the ipc model and the slots follow it.
inline constexpr std::size_t ipc_slot_bytes = 3 + std::max({
    sizeof(ipc_ns::new_order_message),
    sizeof(ipc_ns::cancel_order_message),
    sizeof(ipc_ns::trade_message),
    sizeof(ipc_ns::order_rested_message),
    sizeof(ipc_ns::order_canceled_message),
    sizeof(ipc_ns::order_refused_message),
    sizeof(ipc_ns::phase_announced_message),
    sizeof(ipc_ns::phase_request_message),
    sizeof(ipc_ns::cross_completed_message),
    sizeof(ipc_ns::indicative_opening_request_message),
    sizeof(ipc_ns::indicative_opening_message),
});

// The links inside a cycle of the venue's components, by name: a gateway writes to the engine's sequencer, the engine
// answers the gateway, and a trader and its gateway answer each other. Bounded links in a cycle can each be full at once,
// every writer waiting on the next, and then nothing moves again; so a component waiting to write goes on taking what
// these bring it (write_blocking), and only these - a link outside every cycle still slows its writer down.
inline constexpr std::array<std::string_view, 189> cycled_links{ "gateway64 -> sequencer64", "gateway54 -> sequencer54", "gateway50 -> sequencer50", "gateway82 -> sequencer82", "gateway52 -> sequencer52", "gateway56 -> sequencer56", "gateway58 -> sequencer58", "gateway60 -> sequencer60", "gateway61 -> sequencer61", "gateway62 -> sequencer62", "gateway68 -> sequencer68", "gateway70 -> sequencer70", "gateway71 -> sequencer71", "gateway72 -> sequencer72", "gateway74 -> sequencer74", "gateway76 -> sequencer76", "gateway78 -> sequencer78", "gateway80 -> sequencer80", "gateway84 -> sequencer84", "gateway88 -> sequencer88", "gateway90 -> sequencer90", "gatewayconvenience -> sequencer64", "gatewayconvenience -> sequencer54", "gatewayconvenience -> sequencer50", "gatewayconvenience -> sequencer82", "gatewayconvenience -> sequencer52", "gatewayconvenience -> sequencer56", "gatewayconvenience -> sequencer58", "gatewayconvenience -> sequencer60", "gatewayconvenience -> sequencer61", "gatewayconvenience -> sequencer62", "gatewayconvenience -> sequencer68", "gatewayconvenience -> sequencer70", "gatewayconvenience -> sequencer71", "gatewayconvenience -> sequencer72", "gatewayconvenience -> sequencer74", "gatewayconvenience -> sequencer76", "gatewayconvenience -> sequencer78", "gatewayconvenience -> sequencer80", "gatewayconvenience -> sequencer84", "gatewayconvenience -> sequencer88", "gatewayconvenience -> sequencer90", "sequencer64 -> board64", "sequencer54 -> board54", "sequencer50 -> board50", "sequencer82 -> board82", "sequencer52 -> board52", "sequencer56 -> board56", "sequencer58 -> board58", "sequencer60 -> board60", "sequencer61 -> board61", "sequencer62 -> board62", "sequencer68 -> board68", "sequencer70 -> board70", "sequencer71 -> board71", "sequencer72 -> board72", "sequencer74 -> board74", "sequencer76 -> board76", "sequencer78 -> board78", "sequencer80 -> board80", "sequencer84 -> board84", "sequencer88 -> board88", "sequencer90 -> board90", "board64 -> gateway64", "board64 -> gatewayconvenience", "board54 -> gateway54", "board54 -> gatewayconvenience", "board50 -> gateway50", "board50 -> gatewayconvenience", "board82 -> gateway82", "board82 -> gatewayconvenience", "board52 -> gateway52", "board52 -> gatewayconvenience", "board56 -> gateway56", "board56 -> gatewayconvenience", "board58 -> gateway58", "board58 -> gatewayconvenience", "board60 -> gateway60", "board60 -> gatewayconvenience", "board61 -> gateway61", "board61 -> gatewayconvenience", "board62 -> gateway62", "board62 -> gatewayconvenience", "board68 -> gateway68", "board68 -> gatewayconvenience", "board70 -> gateway70", "board70 -> gatewayconvenience", "board71 -> gateway71", "board71 -> gatewayconvenience", "board72 -> gateway72", "board72 -> gatewayconvenience", "board74 -> gateway74", "board74 -> gatewayconvenience", "board76 -> gateway76", "board76 -> gatewayconvenience", "board78 -> gateway78", "board78 -> gatewayconvenience", "board80 -> gateway80", "board80 -> gatewayconvenience", "board84 -> gateway84", "board84 -> gatewayconvenience", "board88 -> gateway88", "board88 -> gatewayconvenience", "board90 -> gateway90", "board90 -> gatewayconvenience", "gateway64 -> makerbasic64", "makerbasic64 -> gateway64", "gateway64 -> takerbasic64", "takerbasic64 -> gateway64", "gateway54 -> makerbasic54", "makerbasic54 -> gateway54", "gateway54 -> takerbasic54", "takerbasic54 -> gateway54", "gateway50 -> makerbasic50", "makerbasic50 -> gateway50", "gateway50 -> takerbasic50", "takerbasic50 -> gateway50", "gateway82 -> makerbasic82", "makerbasic82 -> gateway82", "gateway82 -> takerbasic82", "takerbasic82 -> gateway82", "gateway52 -> makerbasic52", "makerbasic52 -> gateway52", "gateway52 -> takerbasic52", "takerbasic52 -> gateway52", "gateway56 -> makerbasic56", "makerbasic56 -> gateway56", "gateway56 -> takerbasic56", "takerbasic56 -> gateway56", "gateway58 -> makerbasic58", "makerbasic58 -> gateway58", "gateway58 -> takerbasic58", "takerbasic58 -> gateway58", "gateway60 -> makerbasic60", "makerbasic60 -> gateway60", "gateway60 -> takerbasic60", "takerbasic60 -> gateway60", "gateway61 -> makerbasic61", "makerbasic61 -> gateway61", "gateway61 -> takerbasic61", "takerbasic61 -> gateway61", "gateway62 -> makerbasic62", "makerbasic62 -> gateway62", "gateway62 -> takerbasic62", "takerbasic62 -> gateway62", "gateway68 -> makerbasic68", "makerbasic68 -> gateway68", "gateway68 -> takerbasic68", "takerbasic68 -> gateway68", "gateway70 -> makerbasic70", "makerbasic70 -> gateway70", "gateway70 -> takerbasic70", "takerbasic70 -> gateway70", "gateway71 -> makerbasic71", "makerbasic71 -> gateway71", "gateway71 -> takerbasic71", "takerbasic71 -> gateway71", "gateway72 -> makerbasic72", "makerbasic72 -> gateway72", "gateway72 -> takerbasic72", "takerbasic72 -> gateway72", "gateway74 -> makerbasic74", "makerbasic74 -> gateway74", "gateway74 -> takerbasic74", "takerbasic74 -> gateway74", "gateway76 -> makerbasic76", "makerbasic76 -> gateway76", "gateway76 -> takerbasic76", "takerbasic76 -> gateway76", "gateway78 -> makerbasic78", "makerbasic78 -> gateway78", "gateway78 -> takerbasic78", "takerbasic78 -> gateway78", "gateway80 -> makerbasic80", "makerbasic80 -> gateway80", "gateway80 -> takerbasic80", "takerbasic80 -> gateway80", "gateway84 -> makerbasic84", "makerbasic84 -> gateway84", "gateway84 -> takerbasic84", "takerbasic84 -> gateway84", "gateway88 -> makerbasic88", "makerbasic88 -> gateway88", "gateway88 -> takerbasic88", "takerbasic88 -> gateway88", "gateway90 -> makerbasic90", "makerbasic90 -> gateway90", "gateway90 -> takerbasic90", "takerbasic90 -> gateway90" };

inline bool in_cycle(const std::string_view link) {
    return std::find(cycled_links.begin(), cycled_links.end(), link) != cycled_links.end();
}

// What a bystander needs of a link: whether everything written has been read. Components never
// go through this — it is how quiesce inspects links whose messages are different sizes.
class Link {
public:
    virtual ~Link() = default;
    virtual bool               drained() const = 0;
    virtual const std::string& name()    const = 0;

    // Carry on delivering whatever is still waiting. Nothing ever waits in a queue or a ring - a
    // write either fits or the writer is told it does not - so for them this is nothing to do. A
    // link between machines is the one that can hold a message back, because its peer may not be
    // there yet, and a writer with nothing new to say would otherwise never touch it again: a
    // trader's login, written while the gateway was still coming up, waited for ever. So every
    // component calls this on the links it writes to, once a turn, whichever deployment it is in.
    virtual void deliver() {}

    // Reader side, while its reader waits to write: take everything waiting on the link off it and keep it, to be read
    // in turn, so its writer is never left waiting on a reader that is itself waiting. True when it took any. Only a
    // link inside a cycle is ever asked (Waiting).
    virtual bool spill() { return false; }
};

namespace detail {

// The links inside a cycle the component on this thread reads: what it goes on taking while it waits to write.
inline std::vector<Link*>& waited_on() {
    thread_local std::vector<Link*> links;
    return links;
}

}

// What a link's reader holds of it, where the link is inside a cycle (in_cycle): the messages taken off it while the
// reader waited to write, read before anything still on the link, and the one being handled, taken off before it is
// handled so the reader frees its room even while handling it waits. A link outside every cycle holds nothing.
class Waiting {
public:
    explicit Waiting(const std::string& link) : cycled_(in_cycle(link)) {}

    // A link gone is no longer waited on by the thread that read it, where that thread is the one letting it go: a
    // test reads a venue's links on its own thread, and the next test's would otherwise be waited on beside them.
    ~Waiting() {
        if (joined_) {
            auto& links = detail::waited_on();
            links.erase(std::remove(links.begin(), links.end(), link_), links.end());
        }
    }

    Waiting(const Waiting&)            = delete;
    Waiting& operator=(const Waiting&) = delete;

    bool cycled() const { return cycled_; }

    // The first read says which thread reads the link, and that thread goes on taking from it while it waits.
    void reading(Link* link) {
        if (cycled_ && !joined_) {
            joined_ = true;
            link_   = link;
            detail::waited_on().push_back(link);
        }
    }

    // Is anything taken off the link still to be read? Asked from another thread too, so counted apart.
    bool holds() const { return held_count_.load(std::memory_order_acquire) != 0; }

    void keep(const std::string_view message) {
        held_.emplace_back(message);
        held_count_.fetch_add(1, std::memory_order_release);
    }

    // Hands the oldest message taken off the link to `reader`. False when none is held.
    template <typename Reader>
    bool hand(Reader& reader) {
        if (held_.empty()) return false;
        reader(std::string_view(held_.front()));
        held_.pop_front();
        held_count_.fetch_sub(1, std::memory_order_release);
        return true;
    }

    // The message being handled, kept here rather than in the link's room.
    std::string_view taken(const char* data, const std::size_t length) {
        current_.assign(data, length);
        return current_;
    }

private:
    const bool               cycled_;
    bool                     joined_ = false;
    Link*                    link_   = nullptr;
    std::deque<std::string>  held_;
    std::atomic<std::size_t> held_count_{0};
    std::string              current_;
};

// A component that is a process of its own says it has begun reading its links, as it enters its
// loop: launch.sh starts the next component only then, because a writer whose reader is still
// getting ready waits unanswered, and a trader's session gives up for good on a logon nobody
// answered. Said by making the file launch.sh names in SIM_READING; nothing is said when nothing
// asked - a component run by hand, or by a compose file.
inline void reading() {
    const char* const said = std::getenv("SIM_READING");

    if (said == nullptr) {
        return;
    }

    if (std::FILE* const file = std::fopen(said, "w")) {
        std::fclose(file);
    }
}

// A component that is a process of its own, asked to stop, goes on until what is already on its
// way to it has been read and handed on. One that stopped the moment it was asked would leave what
// its writer said last unread, and a feed that drops the engine's last events no longer publishes
// what the engine emitted. launch.sh stops a component's writers before it, so for those links
// finished means the writer has hung up and nothing is left; for a link inside a cycle - a gateway
// and its engine answer each other, and stop as one - it means nothing is left just then.
//
// Bounded: a writer that never hangs up - one killed, whose end of a ring is never given back -
// would otherwise hold its reader for ever. Past the bound the component stops anyway and says so,
// so a check can tell a stop that finished from one that gave up.
class Stopping {
public:
    explicit Stopping(const char* who) : who_(who) {}

    // Whether the loop goes on once the component has been asked to stop: until its links are
    // finished, or the bound has passed.
    bool owed(bool finished) {
        if (finished) {
            return false;
        }

        const auto now = std::chrono::steady_clock::now();
        if (!asked_) {
            asked_ = true;
            until_ = now + std::chrono::seconds(bound_seconds);
        }

        if (now < until_) {
            return true;
        }

        std::fprintf(stderr, "%s: stopped with messages still on its links %d s after it was asked to stop\n", who_, bound_seconds);
        return false;
    }

private:
    // Well inside the minute launch.sh gives a component before it kills it.
    static constexpr int bound_seconds = 20;

    const char*                           who_;
    bool                                  asked_ = false;
    std::chrono::steady_clock::time_point until_{};
};

// A link between two components: a bounded ring of framed ipc messages, written by one
// component's thread and read by another's. Lock-free — the writer only advances `written_`,
// the reader only advances `read_`, and the release/acquire pair between them publishes the
// bytes. One writer and one reader is the whole contract; fan-out is one queue per consumer.
template <std::size_t Slot, std::size_t Slots>
class Queue final : public Link {
    static_assert((Slots & (Slots - 1)) == 0, "slot count must be a power of two");

public:
    // The widest message a slot holds, framing included.
    static constexpr std::size_t slot_bytes = Slot;

    explicit Queue(std::string name) : name_(std::move(name)), waiting_(name_) {}

    Queue(const Queue&)            = delete;
    Queue& operator=(const Queue&) = delete;

    const std::string& name() const override { return name_; }

    // Writer side. False when the reader is far enough behind that the ring is full; the
    // caller decides whether to retry (backpressure) or drop.
    bool write(const char* data, std::size_t length) {
        if (length > Slot) return false;

        const auto written = written_.load(std::memory_order_relaxed);
        if (written - read_.load(std::memory_order_acquire) >= Slots) return false;

        auto& slot = slots_[written & (Slots - 1)];
        std::memcpy(slot.bytes.data(), data, length);
        slot.length = length;
        written_.store(written + 1, std::memory_order_release);
        return true;
    }

    // Reader side: hands one message to `reader`. False when the queue is empty. Inside a cycle, what was taken off it
    // while its reader waited comes first, and a message is taken off before it is handled (Waiting).
    template <typename Reader>
    bool read(Reader&& reader) {
        waiting_.reading(this);
        if (waiting_.hand(reader)) return true;

        const auto read = read_.load(std::memory_order_relaxed);
        if (read == written_.load(std::memory_order_acquire)) return false;

        const auto& slot = slots_[read & (Slots - 1)];
        if (!waiting_.cycled()) {
            reader(std::string_view(slot.bytes.data(), slot.length));
            read_.store(read + 1, std::memory_order_release);
            return true;
        }
        const auto taken = waiting_.taken(slot.bytes.data(), slot.length);
        read_.store(read + 1, std::memory_order_release);
        reader(taken);
        return true;
    }

    bool spill() override {
        bool took = false;
        for (auto read = read_.load(std::memory_order_relaxed); read != written_.load(std::memory_order_acquire); ++read) {
            const auto& slot = slots_[read & (Slots - 1)];
            waiting_.keep(std::string_view(slot.bytes.data(), slot.length));
            read_.store(read + 1, std::memory_order_release);
            took = true;
        }
        return took;
    }

    bool          drained() const override { return !waiting_.holds() && read_.load(std::memory_order_acquire) == written_.load(std::memory_order_acquire); }
    std::uint64_t written() const { return written_.load(std::memory_order_relaxed); }
    std::uint64_t read()    const { return read_.load(std::memory_order_relaxed); }

    // Its reader has stopped and will not read again, so a writer waiting for room stops waiting.
    void close()        { closed_.store(true, std::memory_order_release); }
    bool closed() const { return closed_.load(std::memory_order_acquire); }

private:
    struct Cell {
        std::array<char, Slot> bytes{};
        std::size_t            length = 0;
    };

    std::string                          name_;
    std::vector<Cell>                    slots_ = std::vector<Cell>(Slots);
    alignas(64) std::atomic<std::uint64_t> written_{0};
    alignas(64) std::atomic<std::uint64_t> read_{0};
    std::atomic<bool>                    closed_{false};
    Waiting                              waiting_;
};

// The links between the exchange's own components carry ipc frames.
using IpcQueue = Queue<ipc_slot_bytes, 4096>;

// A link carrying a participant protocol's messages instead — a trader's FIX order on its way to
// the gateway, say — framed the same way: [len u16][type u8][bytes].
using MessageQueue = Queue<512, 4096>;

// A component: a named thread running one step function until it is stopped. The step does
// as much as it can without blocking and reports whether it found work; when it finds none
// the component backs off, so an idle venue does not spin a core per component.
class Component {
public:
    template <typename Step>
    Component(std::string name, Step step) : name_(std::move(name)), step_(std::move(step)) {}

    ~Component() { stop(); }

    Component(const Component&)            = delete;
    Component& operator=(const Component&) = delete;

    void start() {
        if (thread_.joinable()) return;
        running_.store(true, std::memory_order_release);
        thread_ = std::thread([this] { run(); });
    }

    void stop() {
        running_.store(false, std::memory_order_release);
        if (thread_.joinable()) thread_.join();
    }

    const std::string& name()  const { return name_; }
    std::uint64_t      steps() const { return worked_.load(std::memory_order_relaxed); }

    // Between steps with nothing to do: the component holds no message part-way through.
    bool idle() const { return idle_.load(std::memory_order_acquire); }

private:
    void run() {
        unsigned quiet = 0;
        while (running_.load(std::memory_order_acquire)) {
            idle_.store(false, std::memory_order_release);
            const bool worked = step_();
            if (worked) {
                worked_.fetch_add(1, std::memory_order_relaxed);
                quiet = 0;
                idle_.store(false, std::memory_order_release);
                continue;
            }

            idle_.store(true, std::memory_order_release);
            // Backoff: spin briefly (a burst usually follows a message), then sleep, so a
            // quiet venue costs nothing while a busy one never pays the wakeup latency.
            if (++quiet < 64) std::this_thread::yield();
            else              std::this_thread::sleep_for(std::chrono::microseconds(quiet < 1024 ? 100 : 1000));
        }
    }

    std::string           name_;
    std::function<bool()> step_;
    std::thread           thread_;
    std::atomic<bool>     running_{false};
    std::atomic<bool>     idle_{true};
    std::atomic<std::uint64_t> worked_{0};
};

// A turn a component takes only when it is asked to. A run made of turns is the same run every
// time: one component acts, the venue settles, the next one acts — whatever order the threads
// would otherwise have raced into. A venue that is serving never takes turns; it is live.
class Turn {
public:
    // The component's side: is it my turn, and I have taken it.
    bool asked() const { return asked_.load(std::memory_order_acquire) != taken_.load(std::memory_order_acquire); }
    void taken()       { taken_.fetch_add(1, std::memory_order_release); }

    // The run's side: ask for one step, then wait for it to be taken.
    void ask() { asked_.fetch_add(1, std::memory_order_release); }

    bool wait(std::chrono::milliseconds timeout = std::chrono::milliseconds(5000)) const {
        const auto deadline = std::chrono::steady_clock::now() + timeout;
        while (asked()) {
            if (std::chrono::steady_clock::now() >= deadline) return false;
            std::this_thread::sleep_for(std::chrono::microseconds(50));
        }
        return true;
    }

private:
    std::atomic<std::uint64_t> asked_{0};
    std::atomic<std::uint64_t> taken_{0};
};

// Wait until every queue is drained and every component is between steps — everything fed in
// has then reached the far end of every link.
//
// This is a quiescence check, not a barrier: it is exact only while nothing outside the
// process is still feeding the links, which is where it is used (the startup self-check and
// the tests). A serving venue never quiesces, and does not ask.
inline bool quiesce(std::initializer_list<const Link*>      queues,
                    std::initializer_list<const Component*> components,
                    std::chrono::milliseconds               timeout = std::chrono::milliseconds(2000)) {
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    unsigned   settled  = 0;

    while (std::chrono::steady_clock::now() < deadline) {
        bool quiet = true;
        for (const auto* queue : queues)         quiet = quiet && queue->drained();
        for (const auto* component : components) quiet = quiet && component->idle();

        // Stable across consecutive passes: one pass can catch a component that has taken a
        // message off its queue but has not yet written to the next one.
        settled = quiet ? settled + 1 : 0;
        if (settled >= 4) return true;

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return false;
}

// Write to a link, waiting for room rather than losing the message: a slow consumer slows its
// producer down instead of leaving a gap in the stream. A link whose reader has stopped is not
// waited on - nothing will make room - so what is written to it then is lost, as it would be
// unread anyway; components that write to each other would otherwise wait on each other for
// ever as they stop.
//
// While it waits, the writer goes on taking what the links inside a cycle with it bring (Waiting):
// otherwise a gateway waiting on its engine's sequencer stops reading the engine, the engine waits
// on the gateway, the sequencer on the engine, and the venue stops for good with nothing said.
//
// Any link with a write() will do, which is what lets the same call serve both versions of a
// venue: a Queue inside the single binary, and a SharedRing between the component processes.
template <typename Link>
inline void write_blocking(Link& link, const char* data, std::size_t length)
    requires requires(Link& to) { to.write(data, length); }
{
    while (!link.write(data, length)) {
        if constexpr (requires { link.closed(); }) {
            if (link.closed()) return;
        }
        bool took = false;
        for (sim::Link* const waited : detail::waited_on()) { took = waited->spill() || took; }
        if (!took) std::this_thread::yield();
    }
}

}