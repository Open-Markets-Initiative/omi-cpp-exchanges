#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <array>
#include <chrono>
#include "../../run/Clock.hpp"
#include <cstdio>
#include <optional>
#include <string_view>
#include <type_traits>
#include <utility>
#include "internal/matchingengine-ipc/v2026.session/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/BreakTradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/TradeBrokenMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/WithdrawOrdersMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderTriggeredMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/MarketStateRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/MarketStateDecisionMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderPublishedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/PhaseRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/ImbalanceRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/ImbalanceIndicatedMessage.hpp"
#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"

namespace sim {

namespace ipc_ns = nseindia::nsefo::matchingengine::ipc::v2026_session;

// The price the trading day's uncross is drawn towards when two prices would cross as much: the
// instrument's reference, as the venue declares it.
inline constexpr std::int64_t instrument_reference = 6350880;

// The reference an instrument has, as the venue declares it: a day for each instrument draws its own
// uncross towards its own.
constexpr std::int64_t reference_of(std::int32_t instrument) {
    if (instrument == 78753) return 6350880;
    if (instrument == 78754) return 2573320;
    if (instrument == 78755) return 1362600;
    if (instrument == 78756) return 3396;
    if (instrument == 78757) return 6393220;
    if (instrument == 78758) return 2591440;
    return instrument_reference;
}

// The changes of phase the trading day answers, as its chart names them.
enum class PhaseChange : std::uint8_t { PreOpen, LimitOnly, EntryClose, OrderMatching, Open, LastHalfHour, ClosingRangeHalfHour, ClosingRangeWindow, ClosingRange, Close };

// A change as the internal messaging model codes it, and back.
inline char requested(PhaseChange change) {
    switch (change) {
        case PhaseChange::PreOpen: return 'P';
        case PhaseChange::LimitOnly: return 'L';
        case PhaseChange::EntryClose: return 'X';
        case PhaseChange::OrderMatching: return 'M';
        case PhaseChange::Open: return 'O';
        case PhaseChange::LastHalfHour: return 'F';
        case PhaseChange::ClosingRangeHalfHour: return 'G';
        case PhaseChange::ClosingRangeWindow: return 'W';
        case PhaseChange::ClosingRange: return 'B';
        case PhaseChange::Close: return 'C';
    }
    return '?';
}

inline std::optional<PhaseChange> phase_change(char code) {
    switch (code) {
        case 'P': return PhaseChange::PreOpen;
        case 'L': return PhaseChange::LimitOnly;
        case 'X': return PhaseChange::EntryClose;
        case 'M': return PhaseChange::OrderMatching;
        case 'O': return PhaseChange::Open;
        case 'F': return PhaseChange::LastHalfHour;
        case 'G': return PhaseChange::ClosingRangeHalfHour;
        case 'W': return PhaseChange::ClosingRangeWindow;
        case 'B': return PhaseChange::ClosingRange;
        case 'C': return PhaseChange::Close;
    }
    return std::nullopt;
}

inline const char* phase_name(PhaseChange change) {
    switch (change) {
        case PhaseChange::PreOpen: return "PreOpen";
        case PhaseChange::LimitOnly: return "LimitOnly";
        case PhaseChange::EntryClose: return "EntryClose";
        case PhaseChange::OrderMatching: return "OrderMatching";
        case PhaseChange::Open: return "Open";
        case PhaseChange::LastHalfHour: return "LastHalfHour";
        case PhaseChange::ClosingRangeHalfHour: return "ClosingRangeHalfHour";
        case PhaseChange::ClosingRangeWindow: return "ClosingRangeWindow";
        case PhaseChange::ClosingRange: return "ClosingRange";
        case PhaseChange::Close: return "Close";
    }
    return "?";
}

// What serves a Phase Request: a trading day, which answers every change its chart names. A book
// on its own has no phases to change.
template <typename Day>
concept TradingDay = requires(Day& day) { day.preopen(); day.limitonly(); day.entryclose(); day.ordermatching(); day.open(); day.lasthalfhour(); day.closingrangehalfhour(); day.closingrangewindow(); day.closingrange(); day.close(); };

// Make the change the day was asked for: false when the phase it is in has no such change.
template <TradingDay Day>
bool change_phase(Day& day, PhaseChange change) {
    bool moved = false;
    switch (change) {
        case PhaseChange::PreOpen: moved = day.preopen(); break;
        case PhaseChange::LimitOnly: moved = day.limitonly(); break;
        case PhaseChange::EntryClose: moved = day.entryclose(); break;
        case PhaseChange::OrderMatching: moved = day.ordermatching(); break;
        case PhaseChange::Open: moved = day.open(); break;
        case PhaseChange::LastHalfHour: moved = day.lasthalfhour(); break;
        case PhaseChange::ClosingRangeHalfHour: moved = day.closingrangehalfhour(); break;
        case PhaseChange::ClosingRangeWindow: moved = day.closingrangewindow(); break;
        case PhaseChange::ClosingRange: moved = day.closingrange(); break;
        case PhaseChange::Close: moved = day.close(); break;
    }
    std::printf("PHASE %s %s\n", moved ? "moved" : "refused", phase_name(change));
    return moved;
}

// The auction a trade ended, as the internal messaging model codes it.
inline char auctioned(matching::Cross cross) {
    switch (cross) {
        case matching::Cross::None: return 'N';
        case matching::Cross::Opening: return 'O';
        default: break;
    }
    return '?';
}

// How long an order lives, by the code of its time in force, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Lifetime> lifetime_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 0: return matching::Lifetime::Session;
        case 1: return matching::Lifetime::Immediate;
        default: return std::nullopt;
    }
}

// What is done of two orders of one owner that would trade, by the code of an order's strategy, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Prevention> prevention_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 'W': return matching::Prevention::Newest;
        case 'O': return matching::Prevention::Oldest;
        default: return std::nullopt;
    }
}


// Why the engine refused an order: its type, or how long it lives, is none the engine has.
enum class Refusal { Lifetime, Phase, Ineligible, Disclosing, Stop, Tick, Limit, UnderLot, Lot, SelfMatch, Type, Unopened, Band, Disclosure, DisclosedUnderLot, DisclosedLot, DisclosedImmediate, TriggerTick, Trigger, Distance, Reached, Untraded, Halt, Locked };

// What a server built straight over a book - a test's - does with an order it refuses, with
// nobody to tell: says so, as the engine does of an order for an instrument it does not trade.
struct UnheardRefusal {
    template <typename... Instrument>
    void operator()(const matching::Order& order, Refusal, Instrument...) const {
        std::printf("REFUSED order %llu: nobody listens for refusals here\n", (unsigned long long)order.id);
    }
                 template <typename... Instrument>
                 void cancel(std::uint64_t id, Instrument...) const {
                     std::printf("REFUSED cancel of %llu: nobody listens for refusals here\n", (unsigned long long)id);
                 }
};


// An exchange's own withdrawal of resting orders, as its engine reads one: the order, the orderbook and the firm it
// names, each none where 0 or blank - so one names an order, an orderbook's orders or a firm's, or every one.
struct Withdrawal {
    std::uint64_t order;
    std::int32_t instrument;
};

// A firm as a message carries it, without its padding: the spaces it is filled with, or the NULs of a message built
// field by field that never set it. Blank names none.
inline std::string firm_named(std::string_view text) {
    while (!text.empty() && (text.back() == ' ' || text.back() == '\0')) text.remove_suffix(1);
    while (!text.empty() && (text.front() == ' ' || text.front() == '\0')) text.remove_prefix(1);
    return std::string(text);
}// Ipc message type codes (ascii) — mirror the Ipc specification.
struct IpcType {
    static constexpr char Heartbeat           = 'H';
    static constexpr char NewOrder            = 'N';
    static constexpr char CancelOrder         = 'C';
    static constexpr char OrderRested         = 'R';
    static constexpr char OrderCanceled       = 'X';
    static constexpr char Trade               = 'T';
    static constexpr char OrderRefused        = 'J';
    static constexpr char PhaseAnnounced      = 'S';
    static constexpr char PhaseRequest        = 'P';
    static constexpr char CrossCompleted      = 'U';
    static constexpr char ImbalanceRequest    = 'Q';
    static constexpr char ImbalanceIndicated  = 'I';
    static constexpr char OrderEliminated     = 'E';
    static constexpr char OrderAccepted       = 'A';
    static constexpr char ReplaceOrder        = 'M';
    static constexpr char OrderReplaced       = 'W';
    static constexpr char CancelRefused       = 'K';
    static constexpr char BreakTrade          = 'k';
    static constexpr char TradeBroken         = 'b';
    static constexpr char OrderTriggered      = 'g';
    static constexpr char OrderPublished      = 'u';
    static constexpr char WithdrawOrders      = 'w';
    static constexpr char MarketStateRequest  = '1';
    static constexpr char MarketStateDecision = '2';
};

// The instruments the engine trades, a book for each, in the order the venue declares them:
// by the number the venue's protocols identify each by.
inline constexpr std::array<std::int32_t, 6> instruments{ 78753, 78754, 78755, 78756, 78757, 78758 };

// The first, which a caller that names no instrument trades.
inline constexpr std::int32_t instrument_id = instruments[0];

// A message bound for an engine, stamped by the engine's sequencer with its place in the one
// order it puts everything in and the time it put it there - the time the engine's order is
// kept by. False for a frame of no kind an engine is sent, which it leaves as it is.
inline bool stamp_sequence(char* frame, std::size_t length, std::uint64_t sequence, std::int64_t time) {
    if (length < 3) return false;
    std::byte* data = reinterpret_cast<std::byte*>(frame) + 3;
    switch (frame[2]) {
        case IpcType::NewOrder: { if (length < 3 + sizeof(ipc_ns::new_order_message)) return false; auto* m = ipc_ns::new_order_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::CancelOrder: { if (length < 3 + sizeof(ipc_ns::cancel_order_message)) return false; auto* m = ipc_ns::cancel_order_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::PhaseRequest: { if (length < 3 + sizeof(ipc_ns::phase_request_message)) return false; auto* m = ipc_ns::phase_request_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::ImbalanceRequest: { if (length < 3 + sizeof(ipc_ns::imbalance_request_message)) return false; auto* m = ipc_ns::imbalance_request_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::ReplaceOrder: { if (length < 3 + sizeof(ipc_ns::replace_order_message)) return false; auto* m = ipc_ns::replace_order_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::BreakTrade: { if (length < 3 + sizeof(ipc_ns::break_trade_message)) return false; auto* m = ipc_ns::break_trade_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::WithdrawOrders: { if (length < 3 + sizeof(ipc_ns::withdraw_orders_message)) return false; auto* m = ipc_ns::withdraw_orders_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::MarketStateDecision: { if (length < 3 + sizeof(ipc_ns::market_state_decision_message)) return false; auto* m = ipc_ns::market_state_decision_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        default: return false;
    }
}

// A message's place in its sequencer's order; 0 for one no sequencer numbered - a test's,
// put straight to the engine.
inline std::uint64_t sequence_of(std::string_view bytes) {
    if (bytes.size() < 3) return 0;
    const std::byte* data = reinterpret_cast<const std::byte*>(bytes.data()) + 3;
    switch (bytes[2]) {
        case IpcType::NewOrder: return bytes.size() < 3 + sizeof(ipc_ns::new_order_message) ? 0 : ipc_ns::new_order_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::CancelOrder: return bytes.size() < 3 + sizeof(ipc_ns::cancel_order_message) ? 0 : ipc_ns::cancel_order_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::PhaseRequest: return bytes.size() < 3 + sizeof(ipc_ns::phase_request_message) ? 0 : ipc_ns::phase_request_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::ImbalanceRequest: return bytes.size() < 3 + sizeof(ipc_ns::imbalance_request_message) ? 0 : ipc_ns::imbalance_request_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::ReplaceOrder: return bytes.size() < 3 + sizeof(ipc_ns::replace_order_message) ? 0 : ipc_ns::replace_order_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::BreakTrade: return bytes.size() < 3 + sizeof(ipc_ns::break_trade_message) ? 0 : ipc_ns::break_trade_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::WithdrawOrders: return bytes.size() < 3 + sizeof(ipc_ns::withdraw_orders_message) ? 0 : ipc_ns::withdraw_orders_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::MarketStateDecision: return bytes.size() < 3 + sizeof(ipc_ns::market_state_decision_message) ? 0 : ipc_ns::market_state_decision_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        default: return 0;
    }
}
// When the engine's sequencer put a message in order, as it stamped it; 0 for one no
// sequencer numbered - a test's, put straight to the engine.
inline std::int64_t time_of(std::string_view bytes) {
    if (bytes.size() < 3) return 0;
    const std::byte* data = reinterpret_cast<const std::byte*>(bytes.data()) + 3;
    switch (bytes[2]) {
        case IpcType::NewOrder: return bytes.size() < 3 + sizeof(ipc_ns::new_order_message) ? 0 : static_cast<std::int64_t>(ipc_ns::new_order_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::CancelOrder: return bytes.size() < 3 + sizeof(ipc_ns::cancel_order_message) ? 0 : static_cast<std::int64_t>(ipc_ns::cancel_order_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::PhaseRequest: return bytes.size() < 3 + sizeof(ipc_ns::phase_request_message) ? 0 : static_cast<std::int64_t>(ipc_ns::phase_request_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::ImbalanceRequest: return bytes.size() < 3 + sizeof(ipc_ns::imbalance_request_message) ? 0 : static_cast<std::int64_t>(ipc_ns::imbalance_request_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::ReplaceOrder: return bytes.size() < 3 + sizeof(ipc_ns::replace_order_message) ? 0 : static_cast<std::int64_t>(ipc_ns::replace_order_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::BreakTrade: return bytes.size() < 3 + sizeof(ipc_ns::break_trade_message) ? 0 : static_cast<std::int64_t>(ipc_ns::break_trade_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::WithdrawOrders: return bytes.size() < 3 + sizeof(ipc_ns::withdraw_orders_message) ? 0 : static_cast<std::int64_t>(ipc_ns::withdraw_orders_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::MarketStateDecision: return bytes.size() < 3 + sizeof(ipc_ns::market_state_decision_message) ? 0 : static_cast<std::int64_t>(ipc_ns::market_state_decision_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        default: return 0;
    }
}

// An event the engine says, stamped with the time its sequencer put the message it answers
// in order, so the day its journal holds says the same each time it is read again. A frame
// of no kind the engine says is left as it is.
inline void stamp_time(char* frame, std::size_t length, std::int64_t time) {
    if (length < 3) return;
    std::byte* data = reinterpret_cast<std::byte*>(frame) + 3;
    switch (frame[2]) {
        case IpcType::OrderRested: { if (length < 3 + sizeof(ipc_ns::order_rested_message)) return; ipc_ns::order_rested_message::parse(data)->timestamp.set(time); return; }
        case IpcType::OrderCanceled: { if (length < 3 + sizeof(ipc_ns::order_canceled_message)) return; ipc_ns::order_canceled_message::parse(data)->timestamp.set(time); return; }
        case IpcType::Trade: { if (length < 3 + sizeof(ipc_ns::trade_message)) return; ipc_ns::trade_message::parse(data)->timestamp.set(time); return; }
        case IpcType::OrderRefused: { if (length < 3 + sizeof(ipc_ns::order_refused_message)) return; ipc_ns::order_refused_message::parse(data)->timestamp.set(time); return; }
        case IpcType::PhaseAnnounced: { if (length < 3 + sizeof(ipc_ns::phase_announced_message)) return; ipc_ns::phase_announced_message::parse(data)->timestamp.set(time); return; }
        case IpcType::CrossCompleted: { if (length < 3 + sizeof(ipc_ns::cross_completed_message)) return; ipc_ns::cross_completed_message::parse(data)->timestamp.set(time); return; }
        case IpcType::ImbalanceIndicated: { if (length < 3 + sizeof(ipc_ns::imbalance_indicated_message)) return; ipc_ns::imbalance_indicated_message::parse(data)->timestamp.set(time); return; }
        case IpcType::OrderEliminated: { if (length < 3 + sizeof(ipc_ns::order_eliminated_message)) return; ipc_ns::order_eliminated_message::parse(data)->timestamp.set(time); return; }
        case IpcType::OrderAccepted: { if (length < 3 + sizeof(ipc_ns::order_accepted_message)) return; ipc_ns::order_accepted_message::parse(data)->timestamp.set(time); return; }
        case IpcType::OrderReplaced: { if (length < 3 + sizeof(ipc_ns::order_replaced_message)) return; ipc_ns::order_replaced_message::parse(data)->timestamp.set(time); return; }
        case IpcType::CancelRefused: { if (length < 3 + sizeof(ipc_ns::cancel_refused_message)) return; ipc_ns::cancel_refused_message::parse(data)->timestamp.set(time); return; }
        case IpcType::TradeBroken: { if (length < 3 + sizeof(ipc_ns::trade_broken_message)) return; ipc_ns::trade_broken_message::parse(data)->timestamp.set(time); return; }
        case IpcType::OrderTriggered: { if (length < 3 + sizeof(ipc_ns::order_triggered_message)) return; ipc_ns::order_triggered_message::parse(data)->timestamp.set(time); return; }
        case IpcType::OrderPublished: { if (length < 3 + sizeof(ipc_ns::order_published_message)) return; ipc_ns::order_published_message::parse(data)->timestamp.set(time); return; }
        case IpcType::MarketStateRequest: { if (length < 3 + sizeof(ipc_ns::market_state_request_message)) return; ipc_ns::market_state_request_message::parse(data)->timestamp.set(time); return; }
        default: return;
    }
}

// Send-time clock (Ipc SendTime action): wall-clock nanoseconds since the POSIX epoch,
// captured as each message is framed onto the bus. Carried through the transforms onto
// every feed message's timestamp field.
inline std::int64_t send_time_nanos() {
    return sim::clock::now_nanos();   // the venue's clock: the wall clock, or its simulated day
}

namespace detail_ipc {

// Frame one packed ipc struct: [len u16 le][type u8][struct bytes]; emit the frame.
template <typename Emit, typename Struct>
inline void emit_framed(Emit& emit, char type, const Struct& payload) {
    char frame[3 + sizeof(Struct)];
    std::uint16_t length = static_cast<std::uint16_t>(1 + sizeof(Struct));
    std::memcpy(frame, &length, 2);
    frame[2] = type;
    std::memcpy(frame + 3, &payload, sizeof payload);
    emit(frame, sizeof frame);
}

}

// Gateway-side engine proxy: encodes engine calls as Ipc messages. Drop-in for the
// gateway's `Engine` template parameter — same on_new_order/on_cancel surface as
// matching::MatchingEngine.
template <typename Emit>
class IpcEngineClient {
public:
    explicit IpcEngineClient(Emit emit) : emit_(emit) {}

    void on_new_order(const matching::Order& order, std::int32_t instrument = instrument_id) {
        ipc_ns::new_order_message m{};
        m.timestamp.set(send_time_nanos());
        m.token.set(instrument);
        m.order_id.set(order.id);
        m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
        m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
        m.quantity.set(static_cast<std::uint32_t>(order.qty));
        m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(order.lifetime == matching::Lifetime::Session ? 0 : 1));
        detail_ipc::emit_framed(emit_, IpcType::NewOrder, m);
    }

    bool on_cancel(std::uint64_t id, std::int32_t instrument = instrument_id) {
        ipc_ns::cancel_order_message m{};
        m.order_id.set(id);
        m.token.set(instrument);
        detail_ipc::emit_framed(emit_, IpcType::CancelOrder, m);
        return true;   // fire-and-forget over the bus; the engine result flows back as events
    }

private:
    Emit emit_;
};

// Engine-side endpoint: decodes Ipc messages and drives the real matching engine.
template <typename Engine, typename OnRefused = UnheardRefusal>
class IpcEngineServer {
public:
    explicit IpcEngineServer(Engine& engine, OnRefused on_refused = {}) : engine_(engine), on_refused_(on_refused) {}

    // Handle one framed Ipc message; returns false on an unknown/short frame.
    bool on_message(std::string_view bytes) {
        if (bytes.size() < 3) return false;
        const std::byte* data = reinterpret_cast<const std::byte*>(bytes.data()) + 3;
        // Its place in the order the engine's sequencer put everything in: the next, or a message was
        // lost between them. One no sequencer numbered - a test's, put straight here - is read as it is.
        // INTERIM (Replay.md case 2, until Omi.IpcStream stage H): past a gap nothing is applied.
        if (gapped_) return false;
        if (const std::uint64_t sequence = sequence_of(bytes); sequence != 0) {
            if (sequence != sequenced_ + 1) {
                std::printf("SEQUENCE GAP: expected %llu, read %llu; the engine stops, applying nothing after %llu\n", (unsigned long long)(sequenced_ + 1), (unsigned long long)sequence, (unsigned long long)sequenced_);
                gapped_ = true;
                return false;
            }
            sequenced_ = sequence;
        }

        // The time it was put in order at, handed to the days first: a timer the message sets is
        // due from it. One no sequencer stamped leaves the time as it was.
        if constexpr (requires { engine_.at(std::int64_t{}); }) {
            if (const std::int64_t now = time_of(bytes); now != 0) {
                engine_.at(now);
            }
        }

        switch (bytes[2]) {
            case IpcType::NewOrder: {
                if (bytes.size() < 3 + sizeof(ipc_ns::new_order_message)) return false;
                const auto* m = ipc_ns::new_order_message::parse(const_cast<std::byte*>(data));
                const matching::Side side = static_cast<char>(m->side.get().value()) == 'B' ? matching::Side::Buy : matching::Side::Sell;
                const bool market = !m->price.get().has_value();   // it states no price
                const std::optional<matching::Lifetime> lifetime = lifetime_of(m->time_in_force.get().value());
                if (!lifetime) {
                    matching::Order refused{};
                    refused.id    = m->order_id.get().value();
                    refused.side  = side;
                    refused.price = m->price.get().value_or(matching::market(side));
                    refused.qty   = m->quantity.get().value();
                    on_refused_(refused, Refusal::Lifetime, m->token.get().value());
                    return true;
                }
                const matching::Order order = [&] { matching::Order made = matching::Order{
                    m->order_id.get().value(),
                    side,
                    market ? matching::market(side) : m->price.get().value(),
                    m->quantity.get().value(),
                    *lifetime,
                    static_cast<std::uint64_t>(m->disclosed_quantity.get().value()),
                    static_cast<std::uint64_t>(m->owner_group.get().value()),
                    prevention_of(m->self_match_action.get().value()).value_or(matching::Prevention::None),
                }; made.trigger = static_cast<std::int64_t>(m->trigger_price.get().value()); made.client = matching::key_of(m->client.get_trimmed().value()); made.member = matching::key_of(m->member.get_trimmed().value()); return made; }();
                // To the book of the instrument it names, where the engine keeps one for each.
                if constexpr (requires { engine_.on_new_order(order, m->token.get().value()); })
                    engine_.on_new_order(order, m->token.get().value());
                else
                    engine_.on_new_order(order);
                return true;
            }
            case IpcType::CancelOrder: {
                if (bytes.size() < 3 + sizeof(ipc_ns::cancel_order_message)) return false;
                const auto* m = ipc_ns::cancel_order_message::parse(const_cast<std::byte*>(data));
                // To the book of the instrument the order is for, where the engine keeps one for each; one
                // its phase refuses, or no longer in the book, is told as refused, so its client is answered.
                bool taken = false;
                if constexpr (requires { engine_.on_cancel(m->order_id.get().value(), m->token.get().value()); })
                    taken = engine_.on_cancel(m->order_id.get().value(), m->token.get().value());
                else
                    taken = engine_.on_cancel(m->order_id.get().value());
                if (!taken) on_refused_.cancel(m->order_id.get().value(), m->token.get().value());
                return true;
            }
            case IpcType::ReplaceOrder: {
                if (bytes.size() < 3 + sizeof(ipc_ns::replace_order_message)) return false;
                const auto* m = ipc_ns::replace_order_message::parse(const_cast<std::byte*>(data));
                const matching::Side side = static_cast<char>(m->side.get().value()) == 'B' ? matching::Side::Buy : matching::Side::Sell;
                const bool market = !m->price.get().has_value();   // it states no price
                const std::optional<matching::Lifetime> lifetime = lifetime_of(m->time_in_force.get().value());
                if (!lifetime) {
                    matching::Order refused{};
                    refused.id    = m->replacement_id.get().value();
                    refused.side  = side;
                    refused.price = m->price.get().value_or(matching::market(side));
                    refused.qty   = m->quantity.get().value();
                    on_refused_(refused, Refusal::Lifetime, m->token.get().value());
                    return true;
                }
                const matching::Order order = [&] { matching::Order made = matching::Order{
                    m->replacement_id.get().value(),
                    side,
                    market ? matching::market(side) : m->price.get().value(),
                    m->quantity.get().value(),
                    *lifetime,
                    static_cast<std::uint64_t>(m->disclosed_quantity.get().value()),
                    static_cast<std::uint64_t>(m->owner_group.get().value()),
                    prevention_of(m->self_match_action.get().value()).value_or(matching::Prevention::None),
                }; made.trigger = static_cast<std::int64_t>(m->trigger_price.get().value()); made.client = matching::key_of(m->client.get_trimmed().value()); made.member = matching::key_of(m->member.get_trimmed().value()); return made; }();
                // To the day of the instrument it names, where the engine keeps one for each; an
                // engine without a day - a test's bare book - replaces nothing.
                if constexpr (requires { engine_.on_replace(order, m->order_id.get().value(), m->token.get().value()); })
                    engine_.on_replace(order, m->order_id.get().value(), m->token.get().value());
                return true;
            }
            case IpcType::PhaseRequest: {
                if constexpr (TradingDay<Engine>) {
                    if (bytes.size() < 3 + sizeof(ipc_ns::phase_request_message)) return false;
                    const auto* m = ipc_ns::phase_request_message::parse(const_cast<std::byte*>(data));
                    const auto change = phase_change(static_cast<char>(m->phase_change.get().value()));
                    if (!change) return false;
                    change_phase(engine_, *change);
                    return true;
                } else {
                    return false;
                }
            }
            case IpcType::ImbalanceRequest: {
                if constexpr (requires { engine_.indicate(); }) {
                    if (bytes.size() < 3 + sizeof(ipc_ns::imbalance_request_message)) return false;
                    engine_.indicate();
                    return true;
                } else {
                    return false;
                }
            }
            case IpcType::MarketStateDecision: {
                if constexpr (requires { engine_.decided(std::declval<const ipc_ns::market_state_decision_message&>(), std::int32_t{}, std::string_view{}, true); }) {
                    if (bytes.size() < 3 + sizeof(ipc_ns::market_state_decision_message)) return false;
                    const auto* m = ipc_ns::market_state_decision_message::parse(const_cast<std::byte*>(data));
                    const char scope = static_cast<char>(m->market_scope.get().value());
                    if (scope == 'M') {
                        std::printf("HALT REFUSED: a decision on the whole market is not applied yet\n");
                        return false;
                    }
                    return engine_.decided(*m, m->token.get().value(), m->symbol.get_trimmed().value(), scope == 'S');
                } else {
                    return false;
                }
            }
            case IpcType::BreakTrade: {
                if (bytes.size() < 3 + sizeof(ipc_ns::break_trade_message)) return false;
                const auto* m = ipc_ns::break_trade_message::parse(const_cast<std::byte*>(data));
                break_asked_ = std::pair<std::uint64_t, char>{ static_cast<std::uint64_t>(m->execution_id.get().value()), static_cast<char>(m->break_reason.get().value()) };
                return true;
            }
            case IpcType::WithdrawOrders: {
                if (bytes.size() < 3 + sizeof(ipc_ns::withdraw_orders_message)) return false;
                const auto* m = ipc_ns::withdraw_orders_message::parse(const_cast<std::byte*>(data));
                withdraw_asked_ = Withdrawal{ m->order_id.get().value(), m->token.get().value() };
                return true;
            }
            default:
                return false;
        }
    }

    // The match the message just read asked to be broken, and why; asked once, answered once.
    std::optional<std::pair<std::uint64_t, char>> break_asked() { auto asked = break_asked_; break_asked_.reset(); return asked; }
    // What the message just read asked to be withdrawn; asked once, answered once.
    std::optional<Withdrawal> withdraw_asked() { auto asked = withdraw_asked_; withdraw_asked_.reset(); return asked; }
private:
    Engine& engine_;
    std::optional<std::pair<std::uint64_t, char>> break_asked_;   // the match the message just read asked to be broken, and why
    std::optional<Withdrawal> withdraw_asked_;   // what the message just read asked to be withdrawn
    OnRefused on_refused_;
    std::uint64_t sequenced_ = 0;   // the last place in its sequencer's order it read
    bool          gapped_ = false;  // INTERIM (Replay.md case 2): a place came that was not the next, so it applies nothing more
};

// The event callback of a consumer that does not listen for that event.
struct IgnoreEvent {
    template <typename Message>
    void operator()(const Message&) const {}
};

// Event-side endpoint: decodes engine events off the bus and hands them to the
// consumers (feed publishers / gateway exec reports) as matching types.
template <typename OnTrade, typename OnRest, typename OnCanceled = IgnoreEvent, typename OnAccepted = IgnoreEvent, typename OnEliminated = IgnoreEvent, typename OnRefused = IgnoreEvent, typename OnAnnounced = IgnoreEvent, typename OnCrossed = IgnoreEvent, typename OnIndicated = IgnoreEvent, typename OnReplaced = IgnoreEvent, typename OnCancelRefused = IgnoreEvent, typename OnBroken = IgnoreEvent, typename OnTriggered = IgnoreEvent, typename OnPublished = IgnoreEvent>
class IpcEventServer {
public:
    IpcEventServer(OnTrade on_trade, OnRest on_rest)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_() {}

    IpcEventServer(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled) {}

    IpcEventServer(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnAccepted on_accepted, OnEliminated on_eliminated, OnRefused on_refused, OnAnnounced on_announced, OnCrossed on_crossed, OnIndicated on_indicated, OnReplaced on_replaced, OnCancelRefused on_cancel_refused, OnBroken on_broken, OnTriggered on_triggered, OnPublished on_published)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_accepted_(on_accepted), on_eliminated_(on_eliminated), on_refused_(on_refused), on_announced_(on_announced), on_crossed_(on_crossed), on_indicated_(on_indicated), on_replaced_(on_replaced), on_cancel_refused_(on_cancel_refused), on_broken_(on_broken), on_triggered_(on_triggered), on_published_(on_published) {}
    bool on_message(std::string_view bytes) {
        if (bytes.size() < 3) return false;
        const std::byte* data = reinterpret_cast<const std::byte*>(bytes.data()) + 3;

        switch (bytes[2]) {
            case IpcType::Trade: {
                if (bytes.size() < 3 + sizeof(ipc_ns::trade_message)) return false;
                on_trade_(*ipc_ns::trade_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::OrderRested: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_rested_message)) return false;
                on_rest_(*ipc_ns::order_rested_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::OrderCanceled: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_canceled_message)) return false;
                on_canceled_(*ipc_ns::order_canceled_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::OrderAccepted: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_accepted_message)) return false;
                on_accepted_(*ipc_ns::order_accepted_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::OrderEliminated: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_eliminated_message)) return false;
                on_eliminated_(*ipc_ns::order_eliminated_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::OrderRefused: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_refused_message)) return false;
                on_refused_(*ipc_ns::order_refused_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::PhaseAnnounced: {
                if (bytes.size() < 3 + sizeof(ipc_ns::phase_announced_message)) return false;
                on_announced_(*ipc_ns::phase_announced_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::CrossCompleted: {
                if (bytes.size() < 3 + sizeof(ipc_ns::cross_completed_message)) return false;
                on_crossed_(*ipc_ns::cross_completed_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::ImbalanceIndicated: {
                if (bytes.size() < 3 + sizeof(ipc_ns::imbalance_indicated_message)) return false;
                on_indicated_(*ipc_ns::imbalance_indicated_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::OrderReplaced: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_replaced_message)) return false;
                on_replaced_(*ipc_ns::order_replaced_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::CancelRefused: {
                if (bytes.size() < 3 + sizeof(ipc_ns::cancel_refused_message)) return false;
                on_cancel_refused_(*ipc_ns::cancel_refused_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::TradeBroken: {
                if (bytes.size() < 3 + sizeof(ipc_ns::trade_broken_message)) return false;
                on_broken_(*ipc_ns::trade_broken_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::OrderTriggered: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_triggered_message)) return false;
                on_triggered_(*ipc_ns::order_triggered_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::OrderPublished: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_published_message)) return false;
                on_published_(*ipc_ns::order_published_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            default:
                return false;
        }
    }

private:
    OnTrade    on_trade_;
    OnRest     on_rest_;
    OnCanceled on_canceled_;
    OnAccepted  on_accepted_;
    OnEliminated on_eliminated_;
    OnRefused   on_refused_;
    OnAnnounced on_announced_;
    OnCrossed   on_crossed_;
    OnIndicated on_indicated_;
    OnReplaced  on_replaced_;
    OnCancelRefused on_cancel_refused_;
    OnBroken    on_broken_;
    OnTriggered on_triggered_;
    OnPublished on_published_;
};

// The callbacks of a component's events, called by the message each takes.
template <typename... On>
struct IpcHandlers : On... {
    using On::operator()...;
};

// Event-side endpoint of a component whose routes carry part of what an engine says: a callback for each message
// they carry, and none for any other. A message no callback takes is not handled.
template <typename... On>
class IpcRouteEventServer {
public:
    explicit IpcRouteEventServer(On... on) : on_{std::move(on)...} {}

    bool on_message(std::string_view bytes) {
        if (bytes.size() < 3) return false;
        switch (bytes[2]) {
            case IpcType::Trade: return handed<ipc_ns::trade_message>(bytes);
            case IpcType::OrderRested: return handed<ipc_ns::order_rested_message>(bytes);
            case IpcType::OrderCanceled: return handed<ipc_ns::order_canceled_message>(bytes);
            case IpcType::OrderAccepted: return handed<ipc_ns::order_accepted_message>(bytes);
            case IpcType::OrderEliminated: return handed<ipc_ns::order_eliminated_message>(bytes);
            case IpcType::OrderRefused: return handed<ipc_ns::order_refused_message>(bytes);
            case IpcType::PhaseAnnounced: return handed<ipc_ns::phase_announced_message>(bytes);
            case IpcType::CrossCompleted: return handed<ipc_ns::cross_completed_message>(bytes);
            case IpcType::ImbalanceIndicated: return handed<ipc_ns::imbalance_indicated_message>(bytes);
            case IpcType::OrderReplaced: return handed<ipc_ns::order_replaced_message>(bytes);
            case IpcType::CancelRefused: return handed<ipc_ns::cancel_refused_message>(bytes);
            case IpcType::TradeBroken: return handed<ipc_ns::trade_broken_message>(bytes);
            case IpcType::OrderTriggered: return handed<ipc_ns::order_triggered_message>(bytes);
            case IpcType::OrderPublished: return handed<ipc_ns::order_published_message>(bytes);
            default: return false;
        }
    }

private:
    template <typename Message>
    bool handed(std::string_view bytes) {
        if constexpr (std::is_invocable_v<IpcHandlers<On...>&, const Message&>) {
            if (bytes.size() < 3 + sizeof(Message)) return false;
            on_(*Message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(bytes.data()) + 3)));
            return true;
        } else {
            return false;
        }
    }

    IpcHandlers<On...> on_;
};

// Event-side encoders: matching-engine events as Ipc messages (consumed by feed
// publishers / the gateway / recorders in a multi-process deployment).
template <typename Emit>
inline void emit_trade(Emit& emit, const matching::Trade& trade, std::int32_t instrument = instrument_id) {
    ipc_ns::trade_message m{};
    m.timestamp.set(send_time_nanos());
    m.token.set(instrument);
    m.aggressor_order_id.set(trade.aggressor_id);
    m.resting_order_id.set(trade.resting_id);
    m.execution_id.set(trade.match_id);
    m.price.set(trade.price);
    m.quantity.set(static_cast<std::uint32_t>(trade.qty));
    m.auction.set(static_cast<std::remove_cvref_t<decltype(m.auction.get().value())>>(auctioned(trade.cross)));
    m.aggressor_side.set(static_cast<std::remove_cvref_t<decltype(m.aggressor_side.get().value())>>(trade.aggressor_side == matching::Side::Buy ? 'B' : 'S'));
    m.replaced_order_id.set(trade.replaced);
    detail_ipc::emit_framed(emit, IpcType::Trade, m);
}

template <typename Emit>
inline void emit_rested(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_rested_message m{};
    m.timestamp.set(send_time_nanos());
    m.token.set(instrument);
    m.order_id.set(order.id);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(matching::showing(order)));
    detail_ipc::emit_framed(emit, IpcType::OrderRested, m);
}

template <typename Emit>
inline void emit_canceled(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_canceled_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.token.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(order.trigger));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(matching::showing(order)));
    m.open_quantity.set(static_cast<std::uint32_t>(order.qty));
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.published ? 'Y' : 'N'));
    m.prevented.set(static_cast<std::remove_cvref_t<decltype(m.prevented.get().value())>>(order.prevented.qty > 0 ? 'Y' : 'N'));
    m.elimination_reason.set(static_cast<std::remove_cvref_t<decltype(m.elimination_reason.get().value())>>(order.eliminated == matching::Elimination::Expired ? 'E' : order.eliminated == matching::Elimination::Withdrawn ? 'W' : order.eliminated == matching::Elimination::Bounded ? 'B' : order.eliminated == matching::Elimination::Band ? 'P' : order.eliminated == matching::Elimination::Limit ? 'R' : 'N'));
    detail_ipc::emit_framed(emit, IpcType::OrderCanceled, m);
}

template <typename Emit>
inline void emit_accepted(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_accepted_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.token.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    detail_ipc::emit_framed(emit, IpcType::OrderAccepted, m);
}


template <typename Emit>
inline void emit_eliminated(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_eliminated_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.token.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(order.trigger));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(matching::showing(order)));
    m.open_quantity.set(static_cast<std::uint32_t>(order.qty));
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.published ? 'Y' : 'N'));
    m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(order.lifetime == matching::Lifetime::Session ? 0 : 1));
    m.elimination_reason.set(static_cast<std::remove_cvref_t<decltype(m.elimination_reason.get().value())>>(order.eliminated == matching::Elimination::Expired ? 'E' : order.eliminated == matching::Elimination::Withdrawn ? 'W' : order.eliminated == matching::Elimination::Bounded ? 'B' : order.eliminated == matching::Elimination::Band ? 'P' : order.eliminated == matching::Elimination::Limit ? 'R' : 'N'));
    detail_ipc::emit_framed(emit, IpcType::OrderEliminated, m);
}


template <typename Emit>
inline void emit_replaced(Emit& emit, std::uint64_t replaced, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_replaced_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(replaced);
    m.replacement_id.set(order.id);
    m.token.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(order.trigger));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(matching::showing(order)));
    m.open_quantity.set(static_cast<std::uint32_t>(order.qty));
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.published && order.trigger == 0 ? 'Y' : 'N'));
    m.arrival.set(static_cast<std::remove_cvref_t<decltype(m.arrival.get().value())>>(order.traded_arriving ? 'Y' : 'N'));
    detail_ipc::emit_framed(emit, IpcType::OrderReplaced, m);
}


// The codes a match may be broken for, as the venue's Ipc gives them.
inline constexpr std::string_view break_reasons = "X";

// A supervisor's request that a match be broken - its number as the venue told its fills - for a
// reason, one of break_reasons: put in order by the engine's sequencer as anything bound for it is.
template <typename Emit>
inline void emit_break_trade(Emit& emit, std::uint64_t execution, char reason) {
    ipc_ns::break_trade_message m{};
    m.timestamp.set(send_time_nanos());
    m.execution_id.set(execution);
    m.break_reason.set(static_cast<std::remove_cvref_t<decltype(m.break_reason.get().value())>>(reason));
    detail_ipc::emit_framed(emit, IpcType::BreakTrade, m);
}

// A match the engine made, broken: its number, its two orders, and why - and the trade itself, said again as its Trade said it. The book is not changed by it.
template <typename Emit>
inline void emit_trade_broken(Emit& emit, std::uint64_t execution, std::uint64_t aggressor, std::uint64_t resting, char reason, const matching::Trade& trade, std::int32_t instrument = instrument_id) {
    ipc_ns::trade_broken_message m{};
    m.timestamp.set(send_time_nanos());
    m.token.set(instrument);
    m.execution_id.set(execution);
    m.aggressor_order_id.set(aggressor);
    m.resting_order_id.set(resting);
    m.break_reason.set(static_cast<std::remove_cvref_t<decltype(m.break_reason.get().value())>>(reason));
    m.price.set(trade.price);
    m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(trade.qty));
    m.auction.set(static_cast<std::remove_cvref_t<decltype(m.auction.get().value())>>(auctioned(trade.cross)));
    m.aggressor_side.set(static_cast<std::remove_cvref_t<decltype(m.aggressor_side.get().value())>>(trade.aggressor_side == matching::Side::Buy ? 'B' : 'S'));
    detail_ipc::emit_framed(emit, IpcType::TradeBroken, m);
}

// A supervisor's withdrawal, put in order by the engine's sequencer as anything bound for it is.
template <typename Emit>
inline void emit_withdraw_orders(Emit& emit, std::uint64_t order, std::int32_t instrument) {
    ipc_ns::withdraw_orders_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order);
    m.token.set(instrument);
    detail_ipc::emit_framed(emit, IpcType::WithdrawOrders, m);
}


// A request of the market state, as market operations asks the trading day: a halt or a lift (`action`), of a security
// by its symbol or of one orderbook by its number (`scope`), the halt a lift ends (`halt`, 0 in a halt), and why
// (`reason`), each coded as the venue's Ipc codes it, numbered by market operations (`request`).
template <typename Emit>
inline void emit_market_state_request(Emit& emit, std::uint64_t request, char action, char scope, std::string_view symbol, std::int32_t orderbook, std::uint64_t halt, char reason) {
    ipc_ns::market_state_request_message m{};
    m.timestamp.set(send_time_nanos());
    m.market_request.set(static_cast<std::remove_cvref_t<decltype(m.market_request.get().value())>>(request));
    m.market_action.set(static_cast<std::remove_cvref_t<decltype(m.market_action.get().value())>>(action));
    m.market_scope.set(static_cast<std::remove_cvref_t<decltype(m.market_scope.get().value())>>(scope));
    m.symbol.set(symbol);
    m.token.set(orderbook);
    m.halt_id.set(static_cast<std::remove_cvref_t<decltype(m.halt_id.get().value())>>(halt));
    m.halt_reason.set(static_cast<std::remove_cvref_t<decltype(m.halt_reason.get().value())>>(reason));
    detail_ipc::emit_framed(emit, IpcType::MarketStateRequest, m);
}

// What a request of the market state asks, read off its frame; the symbol is kept past the frame.
struct MarketStateAsked {
    std::uint64_t request;
    char          action;
    char          scope;
    std::string   symbol;
    std::int32_t orderbook;
    std::uint64_t halt;
    char          reason;
};

inline std::optional<MarketStateAsked> market_state_asked(std::string_view frame) {
    if (frame.size() < 3 + sizeof(ipc_ns::market_state_request_message) || frame[2] != IpcType::MarketStateRequest) return std::nullopt;
    const auto* m = ipc_ns::market_state_request_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data())) + 3);
    return MarketStateAsked{ m->market_request.get().value(), static_cast<char>(m->market_action.get().value()), static_cast<char>(m->market_scope.get().value()),
                             std::string(m->symbol.get_trimmed().value()), m->token.get().value(), m->halt_id.get().value(), static_cast<char>(m->halt_reason.get().value()) };
}

// The trading day's decision on the market state: numbered in the venue's one order of them (`decision`), the request it
// answers (`request`, 0 for one of its own), made or refused and why (`refusal`), and what it decides, as the request
// asked it; `halt` the halt it makes or ends, by the number of the decision that made it. Every engine's sequencer puts
// it in order among what it reads, and every board applies what it lists of it.
template <typename Emit>
inline void emit_market_state_decision(Emit& emit, std::uint64_t decision, std::uint64_t request, char refusal, char action, char scope, std::string_view symbol, std::int32_t orderbook, std::uint64_t halt, char reason) {
    ipc_ns::market_state_decision_message m{};
    m.timestamp.set(send_time_nanos());
    m.market_decision.set(static_cast<std::remove_cvref_t<decltype(m.market_decision.get().value())>>(decision));
    m.market_request.set(static_cast<std::remove_cvref_t<decltype(m.market_request.get().value())>>(request));
    m.market_refusal.set(static_cast<std::remove_cvref_t<decltype(m.market_refusal.get().value())>>(refusal));
    m.market_action.set(static_cast<std::remove_cvref_t<decltype(m.market_action.get().value())>>(action));
    m.market_scope.set(static_cast<std::remove_cvref_t<decltype(m.market_scope.get().value())>>(scope));
    m.symbol.set(symbol);
    m.token.set(orderbook);
    m.halt_id.set(static_cast<std::remove_cvref_t<decltype(m.halt_id.get().value())>>(halt));
    m.halt_reason.set(static_cast<std::remove_cvref_t<decltype(m.halt_reason.get().value())>>(reason));
    detail_ipc::emit_framed(emit, IpcType::MarketStateDecision, m);
}

// What a decision on the market state says, read off its frame: for the one who asked it, and for the trading day
// reading its decisions back from the sequenced stream; the symbol is kept past the frame.
struct MarketStateDecided {
    std::uint64_t decision;
    std::uint64_t request;
    char          refusal;
    std::uint64_t halt;
    char          action;
    char          scope;
    std::string   symbol;
    std::int32_t orderbook;
    char          reason;
};

inline std::optional<MarketStateDecided> market_state_decided(std::string_view frame) {
    if (frame.size() < 3 + sizeof(ipc_ns::market_state_decision_message) || frame[2] != IpcType::MarketStateDecision) return std::nullopt;
    const auto* m = ipc_ns::market_state_decision_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data())) + 3);
    return MarketStateDecided{ m->market_decision.get().value(), m->market_request.get().value(), static_cast<char>(m->market_refusal.get().value()), m->halt_id.get().value(),
                               static_cast<char>(m->market_action.get().value()), static_cast<char>(m->market_scope.get().value()),
                               std::string(m->symbol.get_trimmed().value()), m->token.get().value(), static_cast<char>(m->halt_reason.get().value()) };
}

// A stop released into the book, its trigger reached by the book's last trade: the order as it is released,
// said before anything the release makes of it.
template <typename Emit>
inline void emit_triggered(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_triggered_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.token.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.trigger_price.set(static_cast<std::remove_cvref_t<decltype(m.trigger_price.get().value())>>(order.trigger));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    detail_ipc::emit_framed(emit, IpcType::OrderTriggered, m);
}

// An order entering its book's trading, for the feeds: said ahead of anything it trades, at what the book shows of it.
template <typename Emit>
inline void emit_published(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_published_message m{};
    m.timestamp.set(send_time_nanos());
    m.token.set(instrument);
    m.order_id.set(order.id);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(matching::showing(order)));
    detail_ipc::emit_framed(emit, IpcType::OrderPublished, m);
}
// The trading day's events: an order the engine did not take - the phase it arrived in does not,
// or its type or time in force is none the engine has - and why, and what the venue announces as
// its phases change, each as the internal messaging model codes it.
template <typename Emit>
inline void emit_refused(Emit& emit, const matching::Order& order, Refusal reason, std::int32_t = instrument_id) {
    ipc_ns::order_refused_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.refusal_reason.set(static_cast<std::remove_cvref_t<decltype(m.refusal_reason.get().value())>>(reason == Refusal::Lifetime ? 'O' : reason == Refusal::Phase ? 'R' : reason == Refusal::Unopened ? 'B' : reason == Refusal::Locked ? 'A' : reason == Refusal::Type ? 'T' : reason == Refusal::Halt ? 'H' : reason == Refusal::Tick ? 'K' : reason == Refusal::Limit ? 'L' : reason == Refusal::Disclosing ? 'D' : reason == Refusal::Disclosure ? 'Q' : reason == Refusal::Stop ? 'S' : reason == Refusal::Trigger ? 'W' : reason == Refusal::TriggerTick ? 'I' : reason == Refusal::Reached ? 'P' : reason == Refusal::Untraded ? 'N' : reason == Refusal::Lot ? 'M' : reason == Refusal::UnderLot ? 'U' : reason == Refusal::DisclosedLot ? 'E' : reason == Refusal::DisclosedUnderLot ? 'F' : reason == Refusal::DisclosedImmediate ? 'C' : reason == Refusal::Band ? 'X' : reason == Refusal::Distance ? 'G' : reason == Refusal::SelfMatch ? 'J' : 'Y'));
    detail_ipc::emit_framed(emit, IpcType::OrderRefused, m);
}

inline char announced(matching::Announcement announcement) {
    switch (announcement) {
        case matching::Announcement::PreOpenStarted: return 'P';
        case matching::Announcement::MarketOrdersRestricted: return 'R';
        case matching::Announcement::PreOpenEnded: return 'N';
        case matching::Announcement::StartOfMarketHours: return 'Q';
        case matching::Announcement::EndOfMarketHours: return 'M';
        case matching::Announcement::Suspended: return 'V';
        case matching::Announcement::Trading: return 'T';
    }
    return '?';
}

template <typename Emit>
inline void emit_announced(Emit& emit, matching::Announcement announcement, std::int32_t instrument = instrument_id) {
    ipc_ns::phase_announced_message m{};
    m.timestamp.set(send_time_nanos());
    m.token.set(instrument);
    m.announcement.set(static_cast<std::remove_cvref_t<decltype(m.announcement.get().value())>>(announced(announcement)));
    detail_ipc::emit_framed(emit, IpcType::PhaseAnnounced, m);
}

// The day's request of the engine: a change of phase, framed onto the day's link.
template <typename Emit>
inline void emit_phase_request(Emit& emit, PhaseChange change) {
    ipc_ns::phase_request_message m{};
    m.timestamp.set(send_time_nanos());
    m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>(requested(change)));
    detail_ipc::emit_framed(emit, IpcType::PhaseRequest, m);
}

// An auction the day uncrossed: which one, the price it crossed at, the shares that traded there
// - none when nothing crossed, which is still a cross completed - and the match number of its
// print, where the internal messaging carries one.
inline char crossed(matching::Cross cross) {
    switch (cross) {
        case matching::Cross::Opening: return 'O';
        default: break;
    }
    return '?';
}

template <typename Emit>
inline void emit_crossed(Emit& emit, matching::Cross cross, const matching::Indicative& at, std::uint64_t match, std::int32_t instrument = instrument_id) {
    ipc_ns::cross_completed_message m{};
    m.timestamp.set(send_time_nanos());
    m.token.set(instrument);
    m.cross.set(static_cast<std::remove_cvref_t<decltype(m.cross.get().value())>>(crossed(cross)));
    m.price.set(at.price);
    m.quantity.set(static_cast<std::uint32_t>(at.qty));
    m.execution_id.set(match);
    detail_ipc::emit_framed(emit, IpcType::CrossCompleted, m);
}

// The day's question of the engine: what would the auction it collects for cross at now?
template <typename Emit>
inline void emit_imbalance_request(Emit& emit) {
    ipc_ns::imbalance_request_message m{};
    m.timestamp.set(send_time_nanos());
    detail_ipc::emit_framed(emit, IpcType::ImbalanceRequest, m);
}

// The engine's answer: which auction, the price it would cross at, the shares that would pair
// there, and those left over and on which side - insufficient when nothing would cross, and no
// side when nothing is left over.
inline char imbalanced(const matching::Indicative& at) {
    if (at.qty == 0) return 'O';
    if (at.surplus == 0) return 'N';
    return at.buyers ? 'B' : 'S';
}

template <typename Emit>
inline void emit_indicated(Emit& emit, matching::Cross cross, const matching::Indicative& at, std::int32_t instrument = instrument_id) {
    ipc_ns::imbalance_indicated_message m{};
    m.timestamp.set(send_time_nanos());
    m.token.set(instrument);
    m.cross.set(static_cast<std::remove_cvref_t<decltype(m.cross.get().value())>>(crossed(cross)));
    m.price.set(at.price);
    m.paired_quantity.set(at.qty);
    m.imbalance_quantity.set(at.surplus);
    m.imbalance_direction.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_direction.get().value())>>(imbalanced(at)));
    detail_ipc::emit_framed(emit, IpcType::ImbalanceIndicated, m);
}

// A cancel the engine did not take - its phase refuses it, or the order is no longer in the book.
template <typename Emit>
inline void emit_cancel_refused(Emit& emit, std::uint64_t order, std::int32_t = instrument_id, Refusal reason = Refusal::Phase) {
    ipc_ns::cancel_refused_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order);
    m.cancel_refusal_reason.set(static_cast<std::remove_cvref_t<decltype(m.cancel_refusal_reason.get().value())>>(reason == Refusal::Locked ? 'A' : reason == Refusal::Unopened ? 'B' : 'R'));
    detail_ipc::emit_framed(emit, IpcType::CancelRefused, m);
}}
