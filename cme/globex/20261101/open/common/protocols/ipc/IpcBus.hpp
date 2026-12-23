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
#include "internal/matchingengine-ipc/v1.0/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/PhaseRequestMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/IndicativeOpeningRequestMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/IndicativeOpeningMessage.hpp"
#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"

namespace sim {

namespace ipc_ns = cme::matchingengine::v0;

// The lead market maker an order's firm is, by the number the engine knows it by; 0 for any other firm.
inline std::uint64_t maker_of(std::string_view firm) {
    if (firm == "LMM01") return 1;
    if (firm == "LMM02") return 2;
    return 0;
}

// The auction a trade ended, as the internal messaging model codes it.
inline char auctioned(matching::Cross cross) {
    switch (cross) {
        case matching::Cross::None: return 'N';
        default: break;
    }
    return '?';
}

// Whether an order is a market order (true) or a limit (false), by the code of its type, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<bool> market_of(Code code) {
    switch (static_cast<long long>(code)) {
        case '1': return true;
        case '2': return false;
        default: return std::nullopt;
    }
}

// How long an order lives, by the code of its time in force, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Lifetime> lifetime_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 0: return matching::Lifetime::Session;
        case 1: return matching::Lifetime::Canceled;
        case 3: return matching::Lifetime::Immediate;
        case 6: return matching::Lifetime::Date;
        default: return std::nullopt;
    }
}


// Why the engine refused an order: its type, or how long it lives, is none the engine has.
enum class Refusal { Type, Lifetime, Phase, Tick };

// What a server built straight over a book - a test's - does with an order it refuses, with
// nobody to tell: says so, as the engine does of an order for an instrument it does not trade.
struct UnheardRefusal {
    template <typename... Instrument>
    void operator()(const matching::Order& order, Refusal, Instrument...) const {
        std::printf("REFUSED order %llu: nobody listens for refusals here\n", (unsigned long long)order.id);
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
};

// The instruments the engine trades, a book for each, in the order the venue declares them:
// by the number the venue's protocols identify each by.
inline constexpr std::array<std::int32_t, 35> instruments{ 10252, 42301262, 543860, 254052, 141642, 29807, 42131282, 67529, 42654683, 42162170, 42196214, 42709584, 42000874, 7525, 705041, 42211895, 42032528, 42006429, 42033481, 42031480, 42845996, 42010426, 42812432, 42153518, 42141409, 16141, 447685, 641009, 42003813, 42413280, 37056, 255498, 42009092, 42002633, 42369840 };

// The first, which a caller that names no instrument trades.
inline constexpr std::int32_t instrument_id = instruments[0];

// The market segments the engines trade, an engine for each - "a group of products on a given
// trading engine instance", as Cme's iLink Architecture has it - in the order the venue declares
// them, and the instruments of each.
inline constexpr std::size_t segments = 21;
inline constexpr std::array<std::int32_t, 1> segment64_instruments{ 10252 };
inline constexpr std::array<std::int32_t, 1> segment54_instruments{ 42301262 };
inline constexpr std::array<std::int32_t, 1> segment50_instruments{ 543860 };
inline constexpr std::array<std::int32_t, 3> segment82_instruments{ 254052, 141642, 29807 };
inline constexpr std::array<std::int32_t, 1> segment52_instruments{ 42131282 };
inline constexpr std::array<std::int32_t, 1> segment56_instruments{ 67529 };
inline constexpr std::array<std::int32_t, 1> segment58_instruments{ 42654683 };
inline constexpr std::array<std::int32_t, 2> segment60_instruments{ 42162170, 42196214 };
inline constexpr std::array<std::int32_t, 1> segment61_instruments{ 42709584 };
inline constexpr std::array<std::int32_t, 1> segment62_instruments{ 42000874 };
inline constexpr std::array<std::int32_t, 1> segment68_instruments{ 7525 };
inline constexpr std::array<std::int32_t, 4> segment70_instruments{ 705041, 42211895, 42032528, 42006429 };
inline constexpr std::array<std::int32_t, 2> segment71_instruments{ 42033481, 42031480 };
inline constexpr std::array<std::int32_t, 1> segment72_instruments{ 42845996 };
inline constexpr std::array<std::int32_t, 1> segment74_instruments{ 42010426 };
inline constexpr std::array<std::int32_t, 2> segment76_instruments{ 42812432, 42153518 };
inline constexpr std::array<std::int32_t, 2> segment78_instruments{ 42141409, 16141 };
inline constexpr std::array<std::int32_t, 2> segment80_instruments{ 447685, 641009 };
inline constexpr std::array<std::int32_t, 2> segment84_instruments{ 42003813, 42413280 };
inline constexpr std::array<std::int32_t, 3> segment88_instruments{ 37056, 255498, 42009092 };
inline constexpr std::array<std::int32_t, 2> segment90_instruments{ 42002633, 42369840 };

// The segment whose engine trades an instrument: its place among the segments; one past the last
// for an instrument no segment trades.
inline constexpr std::size_t segment_of(std::int32_t instrument) {
    if (instrument == 10252) return 0;   // ESZ6
    if (instrument == 42301262) return 1;   // ESZ6 C7600
    if (instrument == 543860) return 2;   // SR3Z6 C9600
    if (instrument == 254052) return 3;   // SR3Z6
    if (instrument == 141642) return 3;   // ZQZ6
    if (instrument == 29807) return 3;   // SR3:AB 01Y Z6
    if (instrument == 42131282) return 4;   // GBUZ6 C13000
    if (instrument == 67529) return 5;   // LOZ6 C10950
    if (instrument == 42654683) return 6;   // OTNZ6 C1077
    if (instrument == 42162170) return 7;   // FEPOZ6
    if (instrument == 42196214) return 7;   // OZLZ6 C6600
    if (instrument == 42709584) return 8;   // GFF7 C3400
    if (instrument == 42000874) return 9;   // SCVX0Z6
    if (instrument == 7525) return 10;   // ASRZ26
    if (instrument == 705041) return 11;   // CPVZ6
    if (instrument == 42211895) return 11;   // CBZ6
    if (instrument == 42032528) return 11;   // AWZ6
    if (instrument == 42006429) return 11;   // G4J7
    if (instrument == 42033481) return 12;   // PRKZ6
    if (instrument == 42031480) return 12;   // HEZ6
    if (instrument == 42845996) return 13;   // SMEZ6 C7260
    if (instrument == 42010426) return 14;   // 1OZZ6
    if (instrument == 42812432) return 15;   // SOZ6 C7325
    if (instrument == 42153518) return 15;   // OGZ6 C3785
    if (instrument == 42141409) return 16;   // HZ5Z601
    if (instrument == 16141) return 16;   // NNEZ26
    if (instrument == 447685) return 17;   // CLZ6
    if (instrument == 641009) return 17;   // NLSZ6
    if (instrument == 42003813) return 18;   // MGEZ6
    if (instrument == 42413280) return 18;   // ZTZ6
    if (instrument == 37056) return 19;   // 6SH7-6SZ6
    if (instrument == 255498) return 19;   // 6LZ6
    if (instrument == 42009092) return 19;   // ZYSIZ6
    if (instrument == 42002633) return 20;   // 0EOZ6
    if (instrument == 42369840) return 20;   // ECUNEZ6 C0440
    return segments;
}

// The segment a framed order or cancel goes to, by the instrument it names; one past the last for
// a frame that names none.
inline std::size_t segment_of(std::string_view bytes) {
    if (bytes.size() < 3) return segments;
    const std::byte* data = reinterpret_cast<const std::byte*>(bytes.data()) + 3;
    switch (bytes[2]) {
        case IpcType::NewOrder:
            if (bytes.size() < 3 + sizeof(ipc_ns::new_order_message)) return segments;
            return segment_of(ipc_ns::new_order_message::parse(const_cast<std::byte*>(data))->security_id.get().value());
        case IpcType::CancelOrder:
            if (bytes.size() < 3 + sizeof(ipc_ns::cancel_order_message)) return segments;
            return segment_of(ipc_ns::cancel_order_message::parse(const_cast<std::byte*>(data))->security_id.get().value());
        default:
            return segments;
    }
}

// Where an engine's executions follow on from, by an instrument it trades: its market segment in the
// high bits, so an execution number is the venue's alone.
inline constexpr std::uint64_t executions_from(std::int32_t instrument) {
    if (instrument == 10252) return std::uint64_t{ 64 } << 48;   // ESZ6
    if (instrument == 42301262) return std::uint64_t{ 54 } << 48;   // ESZ6 C7600
    if (instrument == 543860) return std::uint64_t{ 50 } << 48;   // SR3Z6 C9600
    if (instrument == 254052) return std::uint64_t{ 82 } << 48;   // SR3Z6
    if (instrument == 141642) return std::uint64_t{ 82 } << 48;   // ZQZ6
    if (instrument == 29807) return std::uint64_t{ 82 } << 48;   // SR3:AB 01Y Z6
    if (instrument == 42131282) return std::uint64_t{ 52 } << 48;   // GBUZ6 C13000
    if (instrument == 67529) return std::uint64_t{ 56 } << 48;   // LOZ6 C10950
    if (instrument == 42654683) return std::uint64_t{ 58 } << 48;   // OTNZ6 C1077
    if (instrument == 42162170) return std::uint64_t{ 60 } << 48;   // FEPOZ6
    if (instrument == 42196214) return std::uint64_t{ 60 } << 48;   // OZLZ6 C6600
    if (instrument == 42709584) return std::uint64_t{ 61 } << 48;   // GFF7 C3400
    if (instrument == 42000874) return std::uint64_t{ 62 } << 48;   // SCVX0Z6
    if (instrument == 7525) return std::uint64_t{ 68 } << 48;   // ASRZ26
    if (instrument == 705041) return std::uint64_t{ 70 } << 48;   // CPVZ6
    if (instrument == 42211895) return std::uint64_t{ 70 } << 48;   // CBZ6
    if (instrument == 42032528) return std::uint64_t{ 70 } << 48;   // AWZ6
    if (instrument == 42006429) return std::uint64_t{ 70 } << 48;   // G4J7
    if (instrument == 42033481) return std::uint64_t{ 71 } << 48;   // PRKZ6
    if (instrument == 42031480) return std::uint64_t{ 71 } << 48;   // HEZ6
    if (instrument == 42845996) return std::uint64_t{ 72 } << 48;   // SMEZ6 C7260
    if (instrument == 42010426) return std::uint64_t{ 74 } << 48;   // 1OZZ6
    if (instrument == 42812432) return std::uint64_t{ 76 } << 48;   // SOZ6 C7325
    if (instrument == 42153518) return std::uint64_t{ 76 } << 48;   // OGZ6 C3785
    if (instrument == 42141409) return std::uint64_t{ 78 } << 48;   // HZ5Z601
    if (instrument == 16141) return std::uint64_t{ 78 } << 48;   // NNEZ26
    if (instrument == 447685) return std::uint64_t{ 80 } << 48;   // CLZ6
    if (instrument == 641009) return std::uint64_t{ 80 } << 48;   // NLSZ6
    if (instrument == 42003813) return std::uint64_t{ 84 } << 48;   // MGEZ6
    if (instrument == 42413280) return std::uint64_t{ 84 } << 48;   // ZTZ6
    if (instrument == 37056) return std::uint64_t{ 88 } << 48;   // 6SH7-6SZ6
    if (instrument == 255498) return std::uint64_t{ 88 } << 48;   // 6LZ6
    if (instrument == 42009092) return std::uint64_t{ 88 } << 48;   // ZYSIZ6
    if (instrument == 42002633) return std::uint64_t{ 90 } << 48;   // 0EOZ6
    if (instrument == 42369840) return std::uint64_t{ 90 } << 48;   // ECUNEZ6 C0440
    return 0;
}

// And where its match events do: MDTradeEntryID is 32 bits and "unique across all iLink sessions and
// market segments per trading week", so its segment takes the high 8 and the engine counts below.
inline constexpr std::uint64_t events_from(std::int32_t instrument) {
    if (instrument == 10252) return std::uint64_t{ 64 } << 24;   // ESZ6
    if (instrument == 42301262) return std::uint64_t{ 54 } << 24;   // ESZ6 C7600
    if (instrument == 543860) return std::uint64_t{ 50 } << 24;   // SR3Z6 C9600
    if (instrument == 254052) return std::uint64_t{ 82 } << 24;   // SR3Z6
    if (instrument == 141642) return std::uint64_t{ 82 } << 24;   // ZQZ6
    if (instrument == 29807) return std::uint64_t{ 82 } << 24;   // SR3:AB 01Y Z6
    if (instrument == 42131282) return std::uint64_t{ 52 } << 24;   // GBUZ6 C13000
    if (instrument == 67529) return std::uint64_t{ 56 } << 24;   // LOZ6 C10950
    if (instrument == 42654683) return std::uint64_t{ 58 } << 24;   // OTNZ6 C1077
    if (instrument == 42162170) return std::uint64_t{ 60 } << 24;   // FEPOZ6
    if (instrument == 42196214) return std::uint64_t{ 60 } << 24;   // OZLZ6 C6600
    if (instrument == 42709584) return std::uint64_t{ 61 } << 24;   // GFF7 C3400
    if (instrument == 42000874) return std::uint64_t{ 62 } << 24;   // SCVX0Z6
    if (instrument == 7525) return std::uint64_t{ 68 } << 24;   // ASRZ26
    if (instrument == 705041) return std::uint64_t{ 70 } << 24;   // CPVZ6
    if (instrument == 42211895) return std::uint64_t{ 70 } << 24;   // CBZ6
    if (instrument == 42032528) return std::uint64_t{ 70 } << 24;   // AWZ6
    if (instrument == 42006429) return std::uint64_t{ 70 } << 24;   // G4J7
    if (instrument == 42033481) return std::uint64_t{ 71 } << 24;   // PRKZ6
    if (instrument == 42031480) return std::uint64_t{ 71 } << 24;   // HEZ6
    if (instrument == 42845996) return std::uint64_t{ 72 } << 24;   // SMEZ6 C7260
    if (instrument == 42010426) return std::uint64_t{ 74 } << 24;   // 1OZZ6
    if (instrument == 42812432) return std::uint64_t{ 76 } << 24;   // SOZ6 C7325
    if (instrument == 42153518) return std::uint64_t{ 76 } << 24;   // OGZ6 C3785
    if (instrument == 42141409) return std::uint64_t{ 78 } << 24;   // HZ5Z601
    if (instrument == 16141) return std::uint64_t{ 78 } << 24;   // NNEZ26
    if (instrument == 447685) return std::uint64_t{ 80 } << 24;   // CLZ6
    if (instrument == 641009) return std::uint64_t{ 80 } << 24;   // NLSZ6
    if (instrument == 42003813) return std::uint64_t{ 84 } << 24;   // MGEZ6
    if (instrument == 42413280) return std::uint64_t{ 84 } << 24;   // ZTZ6
    if (instrument == 37056) return std::uint64_t{ 88 } << 24;   // 6SH7-6SZ6
    if (instrument == 255498) return std::uint64_t{ 88 } << 24;   // 6LZ6
    if (instrument == 42009092) return std::uint64_t{ 88 } << 24;   // ZYSIZ6
    if (instrument == 42002633) return std::uint64_t{ 90 } << 24;   // 0EOZ6
    if (instrument == 42369840) return std::uint64_t{ 90 } << 24;   // ECUNEZ6 C0440
    return 0;
}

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
        case IpcType::ImbalanceRequest: { if (length < 3 + sizeof(ipc_ns::indicative_opening_request_message)) return false; auto* m = ipc_ns::indicative_opening_request_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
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
        case IpcType::ImbalanceRequest: return bytes.size() < 3 + sizeof(ipc_ns::indicative_opening_request_message) ? 0 : ipc_ns::indicative_opening_request_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        default: return 0;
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
        m.security_id.set(instrument);
        m.order_id.set(order.id);
        m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 1 : 2));
        m.price.set(order.price);
        m.quantity.set(static_cast<std::uint32_t>(order.qty));
        m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>(order.price == matching::market(order.side) ? '1' : '2'));
        m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(order.lifetime == matching::Lifetime::Session ? 0 : order.lifetime == matching::Lifetime::Canceled ? 1 : order.lifetime == matching::Lifetime::Immediate ? 3 : 6));
        detail_ipc::emit_framed(emit_, IpcType::NewOrder, m);
    }

    bool on_cancel(std::uint64_t id, std::int32_t instrument = instrument_id) {
        ipc_ns::cancel_order_message m{};
        m.order_id.set(id);
        m.security_id.set(instrument);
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

        switch (bytes[2]) {
            case IpcType::NewOrder: {
                if (bytes.size() < 3 + sizeof(ipc_ns::new_order_message)) return false;
                const auto* m = ipc_ns::new_order_message::parse(const_cast<std::byte*>(data));
                const matching::Side side = static_cast<char>(m->side.get().value()) == 1 ? matching::Side::Buy : matching::Side::Sell;
                const std::optional<bool> market = market_of(m->order_type.get().value());
                const std::optional<matching::Lifetime> lifetime = lifetime_of(m->time_in_force.get().value_or(decltype(m->time_in_force)::null_value));
                if (!market || !lifetime) {
                    matching::Order refused{};
                    refused.id    = m->order_id.get().value();
                    refused.side  = side;
                    refused.price = m->price.get().value();
                    refused.qty   = m->quantity.get().value();
                    on_refused_(refused, !market ? Refusal::Type : Refusal::Lifetime, m->security_id.get().value());
                    return true;
                }
                const matching::Order order = matching::Order{
                    m->order_id.get().value(),
                    side,
                    *market ? matching::market(side) : m->price.get().value(),
                    m->quantity.get().value(),
                    maker_of(m->firm.get_trimmed().value()),
                    *lifetime,
                };
                // To the book of the instrument it names, where the engine keeps one for each.
                if constexpr (requires { engine_.on_new_order(order, m->security_id.get().value()); })
                    engine_.on_new_order(order, m->security_id.get().value());
                else
                    engine_.on_new_order(order);
                return true;
            }
            case IpcType::CancelOrder: {
                if (bytes.size() < 3 + sizeof(ipc_ns::cancel_order_message)) return false;
                const auto* m = ipc_ns::cancel_order_message::parse(const_cast<std::byte*>(data));
                // To the book of the instrument the order is for, where the engine keeps one for each.
                if constexpr (requires { engine_.on_cancel(m->order_id.get().value(), m->security_id.get().value()); })
                    engine_.on_cancel(m->order_id.get().value(), m->security_id.get().value());
                else
                    engine_.on_cancel(m->order_id.get().value());
                return true;
            }
            case IpcType::ImbalanceRequest: {
                if constexpr (requires { engine_.indicate(); }) {
                    if (bytes.size() < 3 + sizeof(ipc_ns::indicative_opening_request_message)) return false;
                    engine_.indicate();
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
template <typename OnTrade, typename OnRest, typename OnCanceled = IgnoreEvent, typename OnAccepted = IgnoreEvent, typename OnEliminated = IgnoreEvent, typename OnRefused = IgnoreEvent>
class IpcEventServer {
public:
    IpcEventServer(OnTrade on_trade, OnRest on_rest)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_() {}

    IpcEventServer(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled) {}

    IpcEventServer(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnAccepted on_accepted, OnEliminated on_eliminated, OnRefused on_refused)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_accepted_(on_accepted), on_eliminated_(on_eliminated), on_refused_(on_refused) {}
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
};

// Event-side encoders: matching-engine events as Ipc messages (consumed by feed
// publishers / the gateway / recorders in a multi-process deployment).
template <typename Emit>
inline void emit_trade(Emit& emit, const matching::Trade& trade, std::int32_t instrument = instrument_id, std::int64_t begun = send_time_nanos(), bool ends = true) {
    ipc_ns::trade_message m{};
    m.timestamp.set(begun);
    m.security_id.set(instrument);
    m.aggressor_order_id.set(trade.aggressor_id);
    m.resting_order_id.set(trade.resting_id);
    m.execution_id.set(trade.execution);
    m.trade_number.set(static_cast<std::remove_cvref_t<decltype(m.trade_number.get().value())>>(trade.match_id));
    m.match_event.set(static_cast<std::remove_cvref_t<decltype(m.match_event.get().value())>>(trade.event));
    m.price.set(trade.price);
    m.quantity.set(static_cast<std::uint32_t>(trade.qty));
    m.auction.set(static_cast<std::remove_cvref_t<decltype(m.auction.get().value())>>(auctioned(trade.cross)));
    m.ends_event.set(static_cast<std::remove_cvref_t<decltype(m.ends_event.get().value())>>(ends));
    detail_ipc::emit_framed(emit, IpcType::Trade, m);
}

template <typename Emit>
inline void emit_rested(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id, std::int64_t begun = send_time_nanos(), bool ends = true) {
    ipc_ns::order_rested_message m{};
    m.timestamp.set(begun);
    m.security_id.set(instrument);
    m.order_id.set(order.id);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 1 : 2));
    m.price.set(order.price);
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    m.ends_event.set(static_cast<std::remove_cvref_t<decltype(m.ends_event.get().value())>>(ends));
    detail_ipc::emit_framed(emit, IpcType::OrderRested, m);
}

template <typename Emit>
inline void emit_canceled(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id, std::int64_t begun = send_time_nanos(), bool ends = true) {
    ipc_ns::order_canceled_message m{};
    m.timestamp.set(begun);
    m.order_id.set(order.id);
    m.security_id.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 1 : 2));
    m.price.set(order.price);
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    m.ends_event.set(static_cast<std::remove_cvref_t<decltype(m.ends_event.get().value())>>(ends));
    detail_ipc::emit_framed(emit, IpcType::OrderCanceled, m);
}

template <typename Emit>
inline void emit_accepted(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id) {
    ipc_ns::order_accepted_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.security_id.set(instrument);
    detail_ipc::emit_framed(emit, IpcType::OrderAccepted, m);
}


template <typename Emit>
inline void emit_eliminated(Emit& emit, const matching::Order& order, std::int32_t instrument = instrument_id, std::int64_t begun = send_time_nanos(), bool ends = true) {
    ipc_ns::order_eliminated_message m{};
    m.timestamp.set(begun);
    m.order_id.set(order.id);
    m.security_id.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 1 : 2));
    m.price.set(order.price);
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    m.ends_event.set(static_cast<std::remove_cvref_t<decltype(m.ends_event.get().value())>>(ends));
    detail_ipc::emit_framed(emit, IpcType::OrderEliminated, m);
}

// The trading day's events: an order the engine did not take - the phase it arrived in does not,
// or its type or time in force is none the engine has - and why, and what the venue announces as
// its phases change, each as the internal messaging model codes it.
template <typename Emit>
inline void emit_refused(Emit& emit, const matching::Order& order, Refusal reason, std::int32_t instrument = instrument_id) {
    ipc_ns::order_refused_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.security_id.set(instrument);
    m.refusal_reason.set(static_cast<std::remove_cvref_t<decltype(m.refusal_reason.get().value())>>(reason == Refusal::Lifetime ? 1013 : reason == Refusal::Type ? 2311 : reason == Refusal::Phase ? 1003 : 1011));
    detail_ipc::emit_framed(emit, IpcType::OrderRefused, m);
}}
