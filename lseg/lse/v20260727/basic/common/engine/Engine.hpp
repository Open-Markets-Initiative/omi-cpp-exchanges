#pragma once

#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"
#include "protocols/ipc/IpcBus.hpp"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>

namespace sim::components {

// The matching engine as a component: framed Ipc orders in from one link, framed Ipc events out
// through `emit`, and a book of its own that nothing else touches.
template <typename Emit>
class Engine {
    // The book's callbacks, as named types rather than lambdas.
    //
    // MatchingEngine takes its callbacks as template arguments so that a match calls through
    // nothing, and the venue deduces them from the lambdas it passes. A component cannot: a
    // lambda capturing `this` has no name to declare a member with. So each callback is a struct
    // holding the component it belongs to, which deduces the same way and costs the same
    // nothing - a std::function here would put an indirect call on every trade.
    struct OnTrade {
        Engine* self;
        void operator()(const matching::Trade& trade) const { self->matched(trade); }
    };

    struct OnRested {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_rested(self->emit_, order); }
    };

    struct OnCanceled {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_canceled(self->emit_, order); }
    };

    struct OnEliminated {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_eliminated(self->emit_, order); }
    };

    struct OnAccepted {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_accepted(self->emit_, order); }
    };

    struct OnReplaced {
        Engine* self;
        void operator()(std::uint64_t replaced, const matching::Order& order) const { sim::emit_replaced(self->emit_, replaced, order); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted, OnReplaced>;

    // The day's callback: an order the phase it arrived in does not accept, framed onto the Ipc
    // for the gateway.
    struct OnRefused {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_refused(self->emit_, order, sim::Refusal::Phase); }
        void operator()(const matching::Order& order, sim::Refusal reason) const { sim::emit_refused(self->emit_, order, reason); }
                  void cancel(std::uint64_t id) const { sim::emit_cancel_refused(self->emit_, id); }
        // why the phase refused it, as its chart says
        void operator()(const matching::Order& order, matching::Reason reason) const {
            switch (reason) {
                case matching::Reason::Type: sim::emit_refused(self->emit_, order, sim::Refusal::Type); return;
                case matching::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime); return;
                case matching::Reason::Quantity: sim::emit_refused(self->emit_, order, sim::Refusal::Quantity); return;
                case matching::Reason::Gone: sim::emit_refused(self->emit_, order, sim::Refusal::Gone); return;
            }
        }
    };

    using Day = matching::TradingPhases<Book, OnRefused>;

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          book_(OnTrade{this}, OnRested{this}, OnCanceled{this}, OnEliminated{this}, OnAccepted{this}, OnReplaced{this}),
          day_(book_, OnRefused{this}),
          server_(day_, OnRefused{ this }) {}

    // The callbacks hold the component itself, so it stays where it was built.
    Engine(const Engine&)            = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&)                 = delete;
    Engine& operator=(Engine&&)      = delete;

    // One pass: at most one order off the link, matched and its events emitted. False when there
    // was nothing there, which is what tells a component thread to back off.
    template <typename Inbound>
    bool step(Inbound& inbound) {
        return inbound.read([this](std::string_view message) { server_.on_message(message); });
    }

    // The book itself, for a test that puts an order in without going through a link.
    Book& book() { return book_; }

    // The trading day, for a test that walks it by hand.
    Day& day() { return day_; }

private:
    void matched(const matching::Trade& trade) {
        trades_.fetch_add(1, std::memory_order_relaxed);
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        sim::emit_trade(emit_, trade);
    }

    // What the engine says, each event of a kind a gateway answers a client upon stamped with the partition of the
    // venue's matching system the engine is and, in each field it holds for a message to a client, the next of the
    // one sequence the partition keeps across every client - in the order the event holds them, a Trade's one for
    // each order it executes - and handed on to where `emit` writes. Every gateway answering it writes the numbers
    // the engine gave, whichever gateway it is: "the Sequence No will be a sequence number assigned to messages of
    // the given partition" (MIT203 21.3, 5.2.1). Any other frame is handed on as it is.
    struct Numbering {
        explicit Numbering(Emit to) : emit(std::move(to)) {}

        static constexpr std::uint64_t partition = 1;   // the partition the engine is, as the venue numbers it

        template <typename Field>
        using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

        void operator()(const char* bytes, std::size_t length) {
            frame.assign(bytes, length);
            stamp(frame.data(), frame.size());
            emit(frame.data(), frame.size());
        }

        void stamp(char* bytes, std::size_t length) {
            if (length < 3) return;
            std::byte* data = reinterpret_cast<std::byte*>(bytes) + 3;
            switch (bytes[2]) {
                case sim::IpcType::OrderCanceled: { if (length < 3 + sizeof(sim::ipc_ns::order_canceled_message)) return; auto* m = sim::ipc_ns::order_canceled_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::Trade: { if (length < 3 + sizeof(sim::ipc_ns::trade_message)) return; auto* m = sim::ipc_ns::trade_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->resting_sequence.set(static_cast<value_of<decltype(m->resting_sequence)>>(next++)); m->aggressor_sequence.set(static_cast<value_of<decltype(m->aggressor_sequence)>>(next++)); return; }
                case sim::IpcType::OrderRefused: { if (length < 3 + sizeof(sim::ipc_ns::order_refused_message)) return; auto* m = sim::ipc_ns::order_refused_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::OrderEliminated: { if (length < 3 + sizeof(sim::ipc_ns::order_eliminated_message)) return; auto* m = sim::ipc_ns::order_eliminated_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::OrderAccepted: { if (length < 3 + sizeof(sim::ipc_ns::order_accepted_message)) return; auto* m = sim::ipc_ns::order_accepted_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::OrderReplaced: { if (length < 3 + sizeof(sim::ipc_ns::order_replaced_message)) return; auto* m = sim::ipc_ns::order_replaced_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::CancelRefused: { if (length < 3 + sizeof(sim::ipc_ns::cancel_refused_message)) return; auto* m = sim::ipc_ns::cancel_refused_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                default: return;
            }
        }

        Emit          emit;
        std::uint64_t next = 1;   // the partition's next number: its first message to a client is 1
        std::string   frame;      // the event being stamped, kept so it costs no allocation once grown
    };

    Numbering                   emit_;
    std::atomic<std::uint64_t>& trades_;
    Book                        book_;
    Day                         day_;
    sim::IpcEngineServer<Day, OnRefused>  server_;
};

}