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
#include "internal/matchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ClockMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderbookPriceMessage.hpp"
#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"

namespace sim {

namespace ipc_ns = lseg::lse::matchingengine::ipc::v2026;

// The price the trading day's uncross is drawn towards when two prices would cross as much: the
// instrument's reference, as the venue declares it.
inline constexpr std::int64_t instrument_reference = 100000000000;

// The reference an instrument has, as the venue declares it: a day for each instrument draws its own
// uncross towards its own.
constexpr std::int64_t reference_of(std::int32_t instrument) {
    if (instrument == 1) return 100000000000;
    if (instrument == 4) return 1000000000;
    if (instrument == 5) return 100000000000;
    return instrument_reference;
}

// The changes of phase the trading day answers, as its chart names them.
enum class PhaseChange : std::uint8_t { OpeningCall, RegularTrading, ClosingCall, ClosingCrossing, PostClose, End };

// A change as the internal messaging model codes it, and back.
inline char requested(PhaseChange change) {
    switch (change) {
        case PhaseChange::OpeningCall: return 'A';
        case PhaseChange::RegularTrading: return 'T';
        case PhaseChange::ClosingCall: return 'D';
        case PhaseChange::ClosingCrossing: return 'U';
        case PhaseChange::PostClose: return 'B';
        case PhaseChange::End: return 'X';
    }
    return '?';
}

inline std::optional<PhaseChange> phase_change(char code) {
    switch (code) {
        case 'A': return PhaseChange::OpeningCall;
        case 'T': return PhaseChange::RegularTrading;
        case 'D': return PhaseChange::ClosingCall;
        case 'U': return PhaseChange::ClosingCrossing;
        case 'B': return PhaseChange::PostClose;
        case 'X': return PhaseChange::End;
    }
    return std::nullopt;
}

inline const char* phase_name(PhaseChange change) {
    switch (change) {
        case PhaseChange::OpeningCall: return "OpeningCall";
        case PhaseChange::RegularTrading: return "RegularTrading";
        case PhaseChange::ClosingCall: return "ClosingCall";
        case PhaseChange::ClosingCrossing: return "ClosingCrossing";
        case PhaseChange::PostClose: return "PostClose";
        case PhaseChange::End: return "End";
    }
    return "?";
}

// What serves a Phase Request: a trading day, which answers every change its chart names. A book
// on its own has no phases to change.
template <typename Day>
concept TradingDay = requires(Day& day) { day.openingcall(); day.regulartrading(); day.closingcall(); day.closingcrossing(); day.postclose(); day.end(); };

// Make the change the day was asked for: false when the phase it is in has no such change.
template <TradingDay Day>
bool change_phase(Day& day, PhaseChange change) {
    bool moved = false;
    switch (change) {
        case PhaseChange::OpeningCall: moved = day.openingcall(); break;
        case PhaseChange::RegularTrading: moved = day.regulartrading(); break;
        case PhaseChange::ClosingCall: moved = day.closingcall(); break;
        case PhaseChange::ClosingCrossing: moved = day.closingcrossing(); break;
        case PhaseChange::PostClose: moved = day.postclose(); break;
        case PhaseChange::End: moved = day.end(); break;
    }
    std::printf("PHASE %s %s\n", moved ? "moved" : "refused", phase_name(change));
    return moved;
}

// The auction a trade ended, as the internal messaging model codes it.
inline char auctioned(matching::Cross cross) {
    switch (cross) {
        case matching::Cross::None: return 'N';
        case matching::Cross::Opening: return 'O';
        case matching::Cross::Closing: return 'C';
        case matching::Cross::Intraday: return 'A';
        default: break;
    }
    return '?';
}

// And a fill at the closing price, after the closing auction, which ends none.
inline constexpr char auctioned_at_close = 'X';

// Whether an order is a market order (true) or a limit (false), by the code of its type, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<bool> market_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 'L': return false;
        case 'M': return true;
        default: return std::nullopt;
    }
}

// How long an order lives, by the code of its time in force, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Lifetime> lifetime_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 0: return matching::Lifetime::Session;
        case 3: return matching::Lifetime::Immediate;
        case 4: return matching::Lifetime::Whole;
        case 5: return matching::Lifetime::Opening;
        case 8: return matching::Lifetime::Timed;
        default: return std::nullopt;
    }
}


// Why the engine refused an order: its type, or how long it lives, is none the engine has.
enum class Refusal { Side, Type, Lifetime, Phase, Quantity, Unpriced, Unopened, Expired, Tick, Worth, Band, OffClose, Gone };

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
// Ipc message type codes (ascii) — mirror the Ipc specification.
struct IpcType {
    static constexpr char Heartbeat          = 'H';
    static constexpr char NewOrder           = 'N';
    static constexpr char CancelOrder        = 'C';
    static constexpr char OrderRested        = 'R';
    static constexpr char OrderCanceled      = 'X';
    static constexpr char Trade              = 'T';
    static constexpr char OrderRefused       = 'J';
    static constexpr char PhaseAnnounced     = 'S';
    static constexpr char PhaseRequest       = 'P';
    static constexpr char CrossCompleted     = 'U';
    static constexpr char ImbalanceRequest   = 'Q';
    static constexpr char ImbalanceIndicated = 'I';
    static constexpr char OrderEliminated    = 'E';
    static constexpr char OrderAccepted      = 'A';
    static constexpr char ReplaceOrder       = 'M';
    static constexpr char OrderReplaced      = 'W';
    static constexpr char CancelRefused      = 'K';
    static constexpr char Clock              = 'L';
    static constexpr char OrderbookPrice     = 'B';
};

// The instruments the engine trades, a book for each, in the order the venue declares them:
// by the number the venue's protocols identify each by.
inline constexpr std::array<std::int32_t, 3> instruments{ 1, 4, 5 };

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
        case IpcType::Clock: { if (length < 3 + sizeof(ipc_ns::clock_message)) return false; auto* m = ipc_ns::clock_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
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
        case IpcType::Clock: return bytes.size() < 3 + sizeof(ipc_ns::clock_message) ? 0 : ipc_ns::clock_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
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
        case IpcType::Clock: return bytes.size() < 3 + sizeof(ipc_ns::clock_message) ? 0 : static_cast<std::int64_t>(ipc_ns::clock_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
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
        case IpcType::OrderbookPrice: { if (length < 3 + sizeof(ipc_ns::orderbook_price_message)) return; ipc_ns::orderbook_price_message::parse(data)->timestamp.set(time); return; }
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
        m.instrument_id.set(instrument);
        m.order_id.set(order.id);
        m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
        m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
        m.quantity.set(static_cast<std::uint32_t>(order.qty));
        m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>(order.price == matching::market(order.side) ? 'M' : 'L'));
        m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(order.lifetime == matching::Lifetime::Session ? 0 : order.lifetime == matching::Lifetime::Immediate ? 3 : order.lifetime == matching::Lifetime::Whole ? 4 : order.lifetime == matching::Lifetime::Opening ? 5 : 8));
        m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(order.expires));
        detail_ipc::emit_framed(emit_, IpcType::NewOrder, m);
    }

    bool on_cancel(std::uint64_t id, std::int32_t instrument = instrument_id) {
        ipc_ns::cancel_order_message m{};
        m.order_id.set(id);
        m.instrument_id.set(instrument);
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
                const std::optional<bool> market = market_of(m->order_type.get().value());
                const std::optional<matching::Lifetime> lifetime = lifetime_of(m->time_in_force.get().value());
                if ((static_cast<char>(m->side.get().value()) != 'B' && static_cast<char>(m->side.get().value()) != 'S') || m->quantity.get().value() == 0 || !market || (!*market && m->price.get().value_or(0) <= 0) || !lifetime) {
                    matching::Order refused{};
                    refused.id    = m->order_id.get().value();
                    refused.side  = side;
                    refused.price = m->price.get().value_or(matching::market(side));
                    refused.qty   = m->quantity.get().value();
                    on_refused_(refused, (static_cast<char>(m->side.get().value()) != 'B' && static_cast<char>(m->side.get().value()) != 'S') ? Refusal::Side : m->quantity.get().value() == 0 ? Refusal::Quantity : !market ? Refusal::Type : (!*market && m->price.get().value_or(0) <= 0) ? Refusal::Unpriced : Refusal::Lifetime, m->instrument_id.get().value());
                    return true;
                }
                const matching::Order order = matching::Order{
                    m->order_id.get().value(),
                    side,
                    *market ? matching::market(side) : m->price.get().value_or(0),
                    m->quantity.get().value(),
                    *lifetime,
                    static_cast<std::int64_t>(m->expire_time.get().value()),
                };
                // To the book of the instrument it names, where the engine keeps one for each.
                if constexpr (requires { engine_.on_new_order(order, m->instrument_id.get().value()); })
                    engine_.on_new_order(order, m->instrument_id.get().value());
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
                if constexpr (requires { engine_.on_cancel(m->order_id.get().value(), m->instrument_id.get().value()); })
                    taken = engine_.on_cancel(m->order_id.get().value(), m->instrument_id.get().value());
                else
                    taken = engine_.on_cancel(m->order_id.get().value());
                if (!taken) on_refused_.cancel(m->order_id.get().value(), m->instrument_id.get().value());
                return true;
            }
            case IpcType::ReplaceOrder: {
                if (bytes.size() < 3 + sizeof(ipc_ns::replace_order_message)) return false;
                const auto* m = ipc_ns::replace_order_message::parse(const_cast<std::byte*>(data));
                const matching::Side side = static_cast<char>(m->side.get().value()) == 'B' ? matching::Side::Buy : matching::Side::Sell;
                const std::optional<bool> market = market_of(m->order_type.get().value());
                const std::optional<matching::Lifetime> lifetime = lifetime_of(m->time_in_force.get().value());
                if ((static_cast<char>(m->side.get().value()) != 'B' && static_cast<char>(m->side.get().value()) != 'S') || m->quantity.get().value() == 0 || !market || (!*market && m->price.get().value_or(0) <= 0) || !lifetime) {
                    matching::Order refused{};
                    refused.id    = m->replacement_id.get().value();
                    refused.side  = side;
                    refused.price = m->price.get().value_or(matching::market(side));
                    refused.qty   = m->quantity.get().value();
                    on_refused_(refused, (static_cast<char>(m->side.get().value()) != 'B' && static_cast<char>(m->side.get().value()) != 'S') ? Refusal::Side : m->quantity.get().value() == 0 ? Refusal::Quantity : !market ? Refusal::Type : (!*market && m->price.get().value_or(0) <= 0) ? Refusal::Unpriced : Refusal::Lifetime, m->instrument_id.get().value());
                    return true;
                }
                const matching::Order order = matching::Order{
                    m->replacement_id.get().value(),
                    side,
                    *market ? matching::market(side) : m->price.get().value_or(0),
                    m->quantity.get().value(),
                    *lifetime,
                    0,
                };
                // To the day of the instrument it names, where the engine keeps one for each; an
                // engine without a day - a test's bare book - replaces nothing.
                if constexpr (requires { engine_.on_replace(order, m->order_id.get().value(), m->instrument_id.get().value()); })
                    engine_.on_replace(order, m->order_id.get().value(), m->instrument_id.get().value());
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
            case IpcType::Clock: {
                if constexpr (requires { engine_.clock(std::int64_t{}); }) {
                    if (bytes.size() < 3 + sizeof(ipc_ns::clock_message)) return false;
                    const auto* m = ipc_ns::clock_message::parse(const_cast<std::byte*>(data));
                    engine_.clock(static_cast<std::int64_t>(m->timestamp.get().value()));
                    return true;
                } else {
                    return false;
                }
            }
            default:
                return false;
        }
    }

private:
    Engine& engine_;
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
template <typename OnTrade, typename OnRest, typename OnCanceled = IgnoreEvent, typename OnAccepted = IgnoreEvent, typename OnEliminated = IgnoreEvent, typename OnRefused = IgnoreEvent, typename OnAnnounced = IgnoreEvent, typename OnCrossed = IgnoreEvent, typename OnIndicated = IgnoreEvent, typename OnReplaced = IgnoreEvent, typename OnCancelRefused = IgnoreEvent, typename OnOrderbookPrice = IgnoreEvent>
class IpcEventServer {
public:
    IpcEventServer(OnTrade on_trade, OnRest on_rest)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_() {}

    IpcEventServer(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled) {}

    IpcEventServer(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnAccepted on_accepted, OnEliminated on_eliminated, OnRefused on_refused, OnAnnounced on_announced, OnCrossed on_crossed, OnIndicated on_indicated, OnReplaced on_replaced, OnCancelRefused on_cancel_refused, OnOrderbookPrice on_orderbook_price)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_accepted_(on_accepted), on_eliminated_(on_eliminated), on_refused_(on_refused), on_announced_(on_announced), on_crossed_(on_crossed), on_indicated_(on_indicated), on_replaced_(on_replaced), on_cancel_refused_(on_cancel_refused), on_orderbook_price_(on_orderbook_price) {}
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
            case IpcType::OrderbookPrice: {
                if (bytes.size() < 3 + sizeof(ipc_ns::orderbook_price_message)) return false;
                on_orderbook_price_(*ipc_ns::orderbook_price_message::parse(const_cast<std::byte*>(data)));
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
    OnOrderbookPrice on_orderbook_price_;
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
            case IpcType::OrderbookPrice: return handed<ipc_ns::orderbook_price_message>(bytes);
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
    m.instrument_id.set(instrument);
    m.aggressor_order_id.set(trade.aggressor_id);
    m.resting_order_id.set(trade.resting_id);
    m.execution_id.set(trade.match_id);
    m.price.set(trade.price);
    m.quantity.set(static_cast<std::uint32_t>(trade.qty));
    m.auction.set(static_cast<std::remove_cvref_t<decltype(m.auction.get().value())>>(trade.at_close ? auctioned_at_close : auctioned(trade.cross)));
    m.replaced_order_id.set(trade.replaced);
    detail_ipc::emit_framed(emit, IpcType::Trade, m);
}

template <typename Emit>
inline void emit_rested(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_rested_message m{};
    m.timestamp.set(send_time_nanos());
    m.instrument_id.set(instrument);
    m.order_id.set(order.id);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    detail_ipc::emit_framed(emit, IpcType::OrderRested, m);
}

template <typename Emit>
inline void emit_canceled(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_canceled_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.instrument_id.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    detail_ipc::emit_framed(emit, IpcType::OrderCanceled, m);
}

template <typename Emit>
inline void emit_accepted(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_accepted_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.instrument_id.set(instrument);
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
    m.instrument_id.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(order.lifetime == matching::Lifetime::Session ? 0 : order.lifetime == matching::Lifetime::Immediate ? 3 : order.lifetime == matching::Lifetime::Whole ? 4 : order.lifetime == matching::Lifetime::Opening ? 5 : 8));
    detail_ipc::emit_framed(emit, IpcType::OrderEliminated, m);
}


template <typename Emit>
inline void emit_replaced(Emit& emit, std::uint64_t replaced, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_replaced_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(replaced);
    m.replacement_id.set(order.id);
    m.instrument_id.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.price == matching::market(order.side) ? std::nullopt : std::make_optional(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(order.price)));
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    m.arrival.set(static_cast<std::remove_cvref_t<decltype(m.arrival.get().value())>>(order.traded_arriving ? 'Y' : 'N'));
    detail_ipc::emit_framed(emit, IpcType::OrderReplaced, m);
}

// The trading day's events: an order the engine did not take - the phase it arrived in does not,
// or its type or time in force is none the engine has - and why, and what the venue announces as
// its phases change, each as the internal messaging model codes it.
template <typename Emit>
inline void emit_refused(Emit& emit, const matching::Order& order, Refusal reason, std::int32_t = instrument_id) {
    ipc_ns::order_refused_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.refusal_reason.set(static_cast<std::remove_cvref_t<decltype(m.refusal_reason.get().value())>>(reason == Refusal::Lifetime ? 'O' : reason == Refusal::Phase ? 'R' : reason == Refusal::Side ? 'S' : reason == Refusal::Type ? 'T' : reason == Refusal::Quantity ? 'Q' : reason == Refusal::Unpriced ? 'P' : reason == Refusal::Unopened ? 'U' : reason == Refusal::Gone ? 'G' : reason == Refusal::OffClose ? 'C' : reason == Refusal::Tick ? 'K' : reason == Refusal::Band ? 'B' : reason == Refusal::Worth ? 'W' : 'E'));
    detail_ipc::emit_framed(emit, IpcType::OrderRefused, m);
}

inline char announced(matching::Announcement announcement) {
    switch (announcement) {
        case matching::Announcement::OpeningCallStarted: return 'A';
        case matching::Announcement::OpeningCallExtendedForMarketOrders: return 'H';
        case matching::Announcement::OpeningCallExtended: return 'F';
        case matching::Announcement::StartOfMarketHours: return 'Q';
        case matching::Announcement::AespCallStarted: return 'P';
        case matching::Announcement::ClosingCallStarted: return 'D';
        case matching::Announcement::ClosingCallExtendedForMarketOrders: return 'I';
        case matching::Announcement::PostCloseStarted: return 'B';
        case matching::Announcement::ClosingCallExtended: return 'G';
        case matching::Announcement::ClosingCrossingStarted: return 'U';
        case matching::Announcement::PostCloseEnded: return 'X';
        case matching::Announcement::EndOfMessages: return 'C';
    }
    return '?';
}

template <typename Emit>
inline void emit_announced(Emit& emit, matching::Announcement announcement, std::int64_t phase_end, std::int32_t instrument = instrument_id) {
    ipc_ns::phase_announced_message m{};
    m.timestamp.set(send_time_nanos());
    m.instrument_id.set(instrument);
    m.phase_end.set(static_cast<std::uint64_t>(phase_end));   // when the phase ends, 0 where nothing says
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
        case matching::Cross::Intraday: return 'A';
        case matching::Cross::Closing: return 'C';
        default: break;
    }
    return '?';
}

template <typename Emit>
inline void emit_crossed(Emit& emit, matching::Cross cross, const matching::Indicative& at, std::uint64_t match, std::int32_t instrument = instrument_id) {
    ipc_ns::cross_completed_message m{};
    m.timestamp.set(send_time_nanos());
    m.instrument_id.set(instrument);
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
    m.instrument_id.set(instrument);
    m.cross.set(static_cast<std::remove_cvref_t<decltype(m.cross.get().value())>>(crossed(cross)));
    m.price.set(at.price);
    m.paired_quantity.set(at.qty);
    m.imbalance_quantity.set(at.surplus);
    m.imbalance_direction.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_direction.get().value())>>(imbalanced(at)));
    detail_ipc::emit_framed(emit, IpcType::ImbalanceIndicated, m);
}

// The venue's time, sent to the engine each second its day runs, where the day sets timers: the
// engine keeps no clock of its own, and its timers come due by the time this is put in order at.
template <typename Emit>
inline void emit_clock(Emit& emit) {
    ipc_ns::clock_message m{};
    m.timestamp.set(send_time_nanos());
    detail_ipc::emit_framed(emit, IpcType::Clock, m);
}

// Which price of an orderbook an Orderbook Price states.
enum class OrderbookPriceType : std::uint8_t { Close, Open };

// That price as the internal messaging model codes it.
inline char priced(OrderbookPriceType type) {
    switch (type) {
        case OrderbookPriceType::Close: return '3';
        case OrderbookPriceType::Open: return '2';
    }
    return '?';
}

// What set an opening or closing price, as the internal messaging model codes it.
inline char sourced(matching::PriceSource source) {
    switch (source) {
        case matching::PriceSource::Uncross: return 'A';
        case matching::PriceSource::Automated: return 'B';
        case matching::PriceSource::Midpoint: return 'C';
        case matching::PriceSource::LastUncross: return 'E';
        case matching::PriceSource::LastAutomated: return 'D';
        case matching::PriceSource::Reference: return 'I';
    }
    return '?';
}

// A price of an orderbook as the engine sets it: its static price, one of the limits an order trading
// at or past starts a volatility auction, or its closing price - one message each, as the feeds
// publish them.
template <typename Emit>
inline void emit_orderbook_price(Emit& emit, OrderbookPriceType type, std::int64_t price, std::int32_t instrument = instrument_id, matching::PriceSource source = matching::PriceSource::Reference) {
    ipc_ns::orderbook_price_message m{};
    m.timestamp.set(send_time_nanos());
    m.instrument_id.set(instrument);
    m.price_type.set(static_cast<std::remove_cvref_t<decltype(m.price_type.get().value())>>(priced(type)));
    m.price.set(price);
    m.price_source.set(static_cast<std::remove_cvref_t<decltype(m.price_source.get().value())>>(sourced(source)));
    detail_ipc::emit_framed(emit, IpcType::OrderbookPrice, m);
}

// A cancel the engine did not take - its phase refuses it, or the order is no longer in the book.
template <typename Emit>
inline void emit_cancel_refused(Emit& emit, std::uint64_t order, std::int32_t = instrument_id) {
    ipc_ns::cancel_refused_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order);
    detail_ipc::emit_framed(emit, IpcType::CancelRefused, m);
}}
