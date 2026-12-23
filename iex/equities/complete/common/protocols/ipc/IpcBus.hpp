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
#include "internal/matchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/BookRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/BookOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/BookEndMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/BreakTradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/AdjustScheduleMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/MakeChangeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PriceTestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/InstrumentMessage.hpp"
#include <string>
#include "internal/matchingengine-ipc/v2026/structs/ExchangeStateAskedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ExchangeStateStartMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ExchangeStateRestrictionMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ExchangeStateEndMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ClockMessage.hpp"
#include "MatchingEngine.hpp"
#include "iexlisted/TradingPhases.hpp"
#include "noniexlisted/TradingPhases.hpp"

namespace sim {

namespace ipc_ns = iex::iexequities::matchingengine::ipc::v2026;

// The price the trading day's uncross is drawn towards when two prices would cross as much: the
// instrument's reference, as the venue declares it.
inline constexpr std::int64_t instrument_reference = 100000;

// The reference an instrument has, as the venue declares it: a day for each instrument draws its own
// uncross towards its own.
constexpr std::int64_t reference_of(std::string_view instrument) {
    if (instrument == "ZEXIT") return 100000;
    if (instrument == "ZIEXT") return 10000;
    if (instrument == "ZJZZT") return 0;
    if (instrument == "ZXIET") return 1000000;
    return instrument_reference;
}

// The boards the venue runs a trading day for, as it names them.
enum class Board : std::uint8_t { IexListed, NonIexListed, Every };

// A board as the internal messaging model codes it, and back.
inline char boarded(Board board) {
    switch (board) {
        case Board::IexListed: return 'L';
        case Board::NonIexListed: return 'N';
        case Board::Every: return 'A';
    }
    return '?';
}

inline std::optional<Board> board_of(char code) {
    switch (code) {
        case 'L': return Board::IexListed;
        case 'N': return Board::NonIexListed;
        case 'A': return Board::Every;
    }
    return std::nullopt;
}

inline const char* board_name(Board board) {
    switch (board) {
        case Board::IexListed: return "IexListed";
        case Board::NonIexListed: return "NonIexListed";
        case Board::Every: return "Every";
    }
    return "?";
}

// The changes of phase the boards' trading days answer, as their charts name them.
enum class PhaseChange : std::uint8_t { PreOpen, OpeningLockIn, Open, Halt, OpeningLockOut, OperationalHalt, PreClose, OperationalResume, Accept, Resume, Close, End, ClosingLockOut };

// A change as the internal messaging model codes it, and back.
inline char requested(PhaseChange change) {
    switch (change) {
        case PhaseChange::PreOpen: return 'P';
        case PhaseChange::OpeningLockIn: return 'I';
        case PhaseChange::Open: return 'O';
        case PhaseChange::Halt: return 'H';
        case PhaseChange::OpeningLockOut: return 'K';
        case PhaseChange::OperationalHalt: return 'Y';
        case PhaseChange::PreClose: return 'L';
        case PhaseChange::OperationalResume: return 'Z';
        case PhaseChange::Accept: return 'A';
        case PhaseChange::Resume: return 'R';
        case PhaseChange::Close: return 'C';
        case PhaseChange::End: return 'E';
        case PhaseChange::ClosingLockOut: return 'X';
    }
    return '?';
}

inline std::optional<PhaseChange> phase_change(char code) {
    switch (code) {
        case 'P': return PhaseChange::PreOpen;
        case 'I': return PhaseChange::OpeningLockIn;
        case 'O': return PhaseChange::Open;
        case 'H': return PhaseChange::Halt;
        case 'K': return PhaseChange::OpeningLockOut;
        case 'Y': return PhaseChange::OperationalHalt;
        case 'L': return PhaseChange::PreClose;
        case 'Z': return PhaseChange::OperationalResume;
        case 'A': return PhaseChange::Accept;
        case 'R': return PhaseChange::Resume;
        case 'C': return PhaseChange::Close;
        case 'E': return PhaseChange::End;
        case 'X': return PhaseChange::ClosingLockOut;
    }
    return std::nullopt;
}

inline const char* phase_name(PhaseChange change) {
    switch (change) {
        case PhaseChange::PreOpen: return "PreOpen";
        case PhaseChange::OpeningLockIn: return "OpeningLockIn";
        case PhaseChange::Open: return "Open";
        case PhaseChange::Halt: return "Halt";
        case PhaseChange::OpeningLockOut: return "OpeningLockOut";
        case PhaseChange::OperationalHalt: return "OperationalHalt";
        case PhaseChange::PreClose: return "PreClose";
        case PhaseChange::OperationalResume: return "OperationalResume";
        case PhaseChange::Accept: return "Accept";
        case PhaseChange::Resume: return "Resume";
        case PhaseChange::Close: return "Close";
        case PhaseChange::End: return "End";
        case PhaseChange::ClosingLockOut: return "ClosingLockOut";
    }
    return "?";
}

// What serves a Phase Request: the boards' trading days, which answer every change any board's
// chart names, each of the board it is asked of.
template <typename Day>
concept TradingDay = requires(Day& day, Board board) { day.preopen(board); day.openinglockin(board); day.open(board); day.halt(board); day.openinglockout(board); day.operationalhalt(board); day.preclose(board); day.operationalresume(board); day.accept(board); day.resume(board); day.close(board); day.end(board); day.closinglockout(board); };

// Make the change the board's days were asked for: false when the phase they are in has no such
// change, or the board's chart none at all.
template <TradingDay Day>
bool change_phase(Day& day, Board board, PhaseChange change) {
    bool moved = false;
    switch (change) {
        case PhaseChange::PreOpen: moved = day.preopen(board); break;
        case PhaseChange::OpeningLockIn: moved = day.openinglockin(board); break;
        case PhaseChange::Open: moved = day.open(board); break;
        case PhaseChange::Halt: moved = day.halt(board); break;
        case PhaseChange::OpeningLockOut: moved = day.openinglockout(board); break;
        case PhaseChange::OperationalHalt: moved = day.operationalhalt(board); break;
        case PhaseChange::PreClose: moved = day.preclose(board); break;
        case PhaseChange::OperationalResume: moved = day.operationalresume(board); break;
        case PhaseChange::Accept: moved = day.accept(board); break;
        case PhaseChange::Resume: moved = day.resume(board); break;
        case PhaseChange::Close: moved = day.close(board); break;
        case PhaseChange::End: moved = day.end(board); break;
        case PhaseChange::ClosingLockOut: moved = day.closinglockout(board); break;
    }
    std::printf("PHASE %s %s %s\n", moved ? "moved" : "refused", phase_name(change), board_name(board));
    return moved;
}

// Make the change in the day of one instrument the board lists alone, where the venue makes it of one: false
// where the board lists no such instrument, the phase its day is in has no such change, or none is made so.
template <TradingDay Day>
bool change_phase(Day& day, Board board, PhaseChange change, std::string_view instrument) {
    bool moved = false;
    switch (change) {
        case PhaseChange::PreOpen: moved = day.preopen(board, instrument); break;
        case PhaseChange::OpeningLockIn: moved = day.openinglockin(board, instrument); break;
        case PhaseChange::Open: moved = day.open(board, instrument); break;
        case PhaseChange::Halt: moved = day.halt(board, instrument); break;
        case PhaseChange::OpeningLockOut: moved = day.openinglockout(board, instrument); break;
        case PhaseChange::OperationalHalt: moved = day.operationalhalt(board, instrument); break;
        case PhaseChange::PreClose: moved = day.preclose(board, instrument); break;
        case PhaseChange::OperationalResume: moved = day.operationalresume(board, instrument); break;
        case PhaseChange::Accept: moved = day.accept(board, instrument); break;
        case PhaseChange::Resume: moved = day.resume(board, instrument); break;
        case PhaseChange::Close: moved = day.close(board, instrument); break;
        case PhaseChange::End: moved = day.end(board, instrument); break;
        case PhaseChange::ClosingLockOut: moved = day.closinglockout(board, instrument); break;
        default: break;
    }
    std::printf("PHASE %s %s %s, one orderbook\n", moved ? "moved" : "refused", phase_name(change), board_name(board));
    return moved;
}

// The auction a trade ended, as the internal messaging model codes it.
inline char auctioned(matching::Cross cross) {
    switch (cross) {
        case matching::Cross::None: return 'N';
        case matching::Cross::Opening: return 'O';
        case matching::Cross::Intraday: return 'I';
        case matching::Cross::Closing: return 'C';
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
        case 'P': return false;
        default: return std::nullopt;
    }
}

// How long an order lives, by the code of its time in force, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Lifetime> lifetime_of(Code code) {
    switch (static_cast<long long>(code)) {
        case '0': return matching::Lifetime::Session;
        case '3': return matching::Lifetime::Immediate;
        case '4': return matching::Lifetime::Whole;
        case '5': return matching::Lifetime::Extended;
        case '6': return matching::Lifetime::Timed;
        case 'M': return matching::Lifetime::Hours;
        case '2': return matching::Lifetime::Opening;
        case '7': return matching::Lifetime::Closing;
        default: return std::nullopt;
    }
}

// What a pegged order follows, none for one that is not pegged, by the code of its peg, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Peg> peg_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 'N': return matching::Peg::None;
        case 'M': return matching::Peg::Midpoint;
        case 'o': return matching::Peg::Near;
        case 'P': return matching::Peg::Far;
        default: return std::nullopt;
    }
}

// How an order is handled beside its type, by the code of its instruction, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Instruction> instruction_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 'i': return matching::Instruction::Unrouted;
        case 'u': return matching::Instruction::Routed;
        case 'f': return matching::Instruction::Sweep;
        case 'y': return matching::Instruction::TradeAt;
        case 'j': return matching::Instruction::Discretionary;
        default: return std::nullopt;
    }
}

// What is done of two orders of one owner that would trade, by the code of an order's strategy, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Prevention> prevention_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 'N': return matching::Prevention::Newest;
        case 'O': return matching::Prevention::Oldest;
        case 'B': return matching::Prevention::Both;
        case 'S': return matching::Prevention::Smaller;
        case 'D': return matching::Prevention::DecrementLarger;
        default: return std::nullopt;
    }
}

// The one cross an order trades in, none for one that trades continuously, by the code of its cross type, as the venue codes it; none for a code that means nothing to the engine yet.
template <typename Code>
constexpr std::optional<matching::Cross> cross_of(Code code) {
    switch (static_cast<long long>(code)) {
        case 'N': return matching::Cross::None;
        case 'O': return matching::Cross::Opening;
        case 'C': return matching::Cross::Closing;
        case 'H': return matching::Cross::Intraday;
        default: return std::nullopt;
    }
}


// Why the engine refused an order: its type, or how long it lives, is none the engine has.
enum class Refusal { Type, Lifetime, Phase, Cross, Quantity, Tick, Halt };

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
    static constexpr char Heartbeat                = 'H';
    static constexpr char NewOrder                 = 'N';
    static constexpr char CancelOrder              = 'C';
    static constexpr char OrderRested              = 'R';
    static constexpr char OrderCanceled            = 'X';
    static constexpr char Trade                    = 'T';
    static constexpr char OrderRefused             = 'J';
    static constexpr char PhaseAnnounced           = 'S';
    static constexpr char PhaseRequest             = 'P';
    static constexpr char CrossCompleted           = 'U';
    static constexpr char ImbalanceRequest         = 'Q';
    static constexpr char ImbalanceIndicated       = 'I';
    static constexpr char OrderEliminated          = 'E';
    static constexpr char OrderAccepted            = 'A';
    static constexpr char ReplaceOrder             = 'M';
    static constexpr char OrderReplaced            = 'W';
    static constexpr char OrderReduced             = 'Y';
    static constexpr char CancelRefused            = 'K';
    static constexpr char Clock                    = 'L';
    static constexpr char BookRequest              = 'O';
    static constexpr char BookOrder                = 'F';
    static constexpr char BookEnd                  = 'V';
    static constexpr char BreakTrade               = 'k';
    static constexpr char TradeBroken              = 'b';
    static constexpr char PriceTest                = 'r';
    static constexpr char Instrument               = 'i';
    static constexpr char AdjustSchedule           = 's';
    static constexpr char MakeChange               = 'h';
    static constexpr char ExchangeStateAsked       = 'q';
    static constexpr char ExchangeStateStart       = 'd';
    static constexpr char ExchangeStateRestriction = '5';
    static constexpr char ExchangeStateEnd         = 'l';
};

// The instruments the engine trades, a book for each, in the order the venue declares them:
// by symbol.
inline constexpr std::array<std::string_view, 4> instruments{ "ZEXIT", "ZIEXT", "ZJZZT", "ZXIET" };

// The first, which a caller that names no instrument trades.
inline constexpr std::string_view instrument_symbol = instruments[0];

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
        case IpcType::BookRequest: { if (length < 3 + sizeof(ipc_ns::book_request_message)) return false; auto* m = ipc_ns::book_request_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::BreakTrade: { if (length < 3 + sizeof(ipc_ns::break_trade_message)) return false; auto* m = ipc_ns::break_trade_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::Instrument: { if (length < 3 + sizeof(ipc_ns::instrument_message)) return false; auto* m = ipc_ns::instrument_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::AdjustSchedule: { if (length < 3 + sizeof(ipc_ns::adjust_schedule_message)) return false; auto* m = ipc_ns::adjust_schedule_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::MakeChange: { if (length < 3 + sizeof(ipc_ns::make_change_message)) return false; auto* m = ipc_ns::make_change_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::ExchangeStateStart: { if (length < 3 + sizeof(ipc_ns::exchange_state_start_message)) return false; auto* m = ipc_ns::exchange_state_start_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::ExchangeStateRestriction: { if (length < 3 + sizeof(ipc_ns::exchange_state_restriction_message)) return false; auto* m = ipc_ns::exchange_state_restriction_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
        case IpcType::ExchangeStateEnd: { if (length < 3 + sizeof(ipc_ns::exchange_state_end_message)) return false; auto* m = ipc_ns::exchange_state_end_message::parse(data); m->sequence.set(sequence); m->timestamp.set(time); return true; }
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
        case IpcType::BookRequest: return bytes.size() < 3 + sizeof(ipc_ns::book_request_message) ? 0 : ipc_ns::book_request_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::BreakTrade: return bytes.size() < 3 + sizeof(ipc_ns::break_trade_message) ? 0 : ipc_ns::break_trade_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::Instrument: return bytes.size() < 3 + sizeof(ipc_ns::instrument_message) ? 0 : ipc_ns::instrument_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::AdjustSchedule: return bytes.size() < 3 + sizeof(ipc_ns::adjust_schedule_message) ? 0 : ipc_ns::adjust_schedule_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::MakeChange: return bytes.size() < 3 + sizeof(ipc_ns::make_change_message) ? 0 : ipc_ns::make_change_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::ExchangeStateStart: return bytes.size() < 3 + sizeof(ipc_ns::exchange_state_start_message) ? 0 : ipc_ns::exchange_state_start_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::ExchangeStateRestriction: return bytes.size() < 3 + sizeof(ipc_ns::exchange_state_restriction_message) ? 0 : ipc_ns::exchange_state_restriction_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
        case IpcType::ExchangeStateEnd: return bytes.size() < 3 + sizeof(ipc_ns::exchange_state_end_message) ? 0 : ipc_ns::exchange_state_end_message::parse(const_cast<std::byte*>(data))->sequence.get().value();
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
        case IpcType::BookRequest: return bytes.size() < 3 + sizeof(ipc_ns::book_request_message) ? 0 : static_cast<std::int64_t>(ipc_ns::book_request_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::BreakTrade: return bytes.size() < 3 + sizeof(ipc_ns::break_trade_message) ? 0 : static_cast<std::int64_t>(ipc_ns::break_trade_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::Instrument: return bytes.size() < 3 + sizeof(ipc_ns::instrument_message) ? 0 : static_cast<std::int64_t>(ipc_ns::instrument_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::AdjustSchedule: return bytes.size() < 3 + sizeof(ipc_ns::adjust_schedule_message) ? 0 : static_cast<std::int64_t>(ipc_ns::adjust_schedule_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::MakeChange: return bytes.size() < 3 + sizeof(ipc_ns::make_change_message) ? 0 : static_cast<std::int64_t>(ipc_ns::make_change_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::ExchangeStateStart: return bytes.size() < 3 + sizeof(ipc_ns::exchange_state_start_message) ? 0 : static_cast<std::int64_t>(ipc_ns::exchange_state_start_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::ExchangeStateRestriction: return bytes.size() < 3 + sizeof(ipc_ns::exchange_state_restriction_message) ? 0 : static_cast<std::int64_t>(ipc_ns::exchange_state_restriction_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::ExchangeStateEnd: return bytes.size() < 3 + sizeof(ipc_ns::exchange_state_end_message) ? 0 : static_cast<std::int64_t>(ipc_ns::exchange_state_end_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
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
        case IpcType::OrderReduced: { if (length < 3 + sizeof(ipc_ns::order_reduced_message)) return; ipc_ns::order_reduced_message::parse(data)->timestamp.set(time); return; }
        case IpcType::CancelRefused: { if (length < 3 + sizeof(ipc_ns::cancel_refused_message)) return; ipc_ns::cancel_refused_message::parse(data)->timestamp.set(time); return; }
        case IpcType::BookOrder: { if (length < 3 + sizeof(ipc_ns::book_order_message)) return; ipc_ns::book_order_message::parse(data)->timestamp.set(time); return; }
        case IpcType::BookEnd: { if (length < 3 + sizeof(ipc_ns::book_end_message)) return; ipc_ns::book_end_message::parse(data)->timestamp.set(time); return; }
        case IpcType::TradeBroken: { if (length < 3 + sizeof(ipc_ns::trade_broken_message)) return; ipc_ns::trade_broken_message::parse(data)->timestamp.set(time); return; }
        case IpcType::PriceTest: { if (length < 3 + sizeof(ipc_ns::price_test_message)) return; ipc_ns::price_test_message::parse(data)->timestamp.set(time); return; }
        case IpcType::ExchangeStateAsked: { if (length < 3 + sizeof(ipc_ns::exchange_state_asked_message)) return; ipc_ns::exchange_state_asked_message::parse(data)->timestamp.set(time); return; }
        case IpcType::ExchangeStateStart: { if (length < 3 + sizeof(ipc_ns::exchange_state_start_message)) return; ipc_ns::exchange_state_start_message::parse(data)->timestamp.set(time); return; }
        case IpcType::ExchangeStateRestriction: { if (length < 3 + sizeof(ipc_ns::exchange_state_restriction_message)) return; ipc_ns::exchange_state_restriction_message::parse(data)->timestamp.set(time); return; }
        case IpcType::ExchangeStateEnd: { if (length < 3 + sizeof(ipc_ns::exchange_state_end_message)) return; ipc_ns::exchange_state_end_message::parse(data)->timestamp.set(time); return; }
        default: return;
    }
}
// All one message sent the engine makes is one event, timed as one and its last frame of a kind that
// says where an event ends marked as ending it (Ends Event). Whether a frame is of such a kind:
inline bool in_event(const char* frame, std::size_t length) {
    if (length < 3) return false;
    switch (frame[2]) {
        case IpcType::OrderRested: return length >= 3 + sizeof(ipc_ns::order_rested_message);
        case IpcType::OrderCanceled: return length >= 3 + sizeof(ipc_ns::order_canceled_message);
        case IpcType::Trade: return length >= 3 + sizeof(ipc_ns::trade_message);
        case IpcType::OrderEliminated: return length >= 3 + sizeof(ipc_ns::order_eliminated_message);
        case IpcType::OrderReplaced: return length >= 3 + sizeof(ipc_ns::order_replaced_message);
        case IpcType::OrderReduced: return length >= 3 + sizeof(ipc_ns::order_reduced_message);
        default: return false;
    }
}

// the time such a frame carries, 0 for one of no such kind:
inline std::int64_t event_time(const char* frame, std::size_t length) {
    if (length < 3) return 0;
    const std::byte* data = reinterpret_cast<const std::byte*>(frame) + 3;
    switch (frame[2]) {
        case IpcType::OrderRested: return length < 3 + sizeof(ipc_ns::order_rested_message) ? 0 : static_cast<std::int64_t>(ipc_ns::order_rested_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::OrderCanceled: return length < 3 + sizeof(ipc_ns::order_canceled_message) ? 0 : static_cast<std::int64_t>(ipc_ns::order_canceled_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::Trade: return length < 3 + sizeof(ipc_ns::trade_message) ? 0 : static_cast<std::int64_t>(ipc_ns::trade_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::OrderEliminated: return length < 3 + sizeof(ipc_ns::order_eliminated_message) ? 0 : static_cast<std::int64_t>(ipc_ns::order_eliminated_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::OrderReplaced: return length < 3 + sizeof(ipc_ns::order_replaced_message) ? 0 : static_cast<std::int64_t>(ipc_ns::order_replaced_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        case IpcType::OrderReduced: return length < 3 + sizeof(ipc_ns::order_reduced_message) ? 0 : static_cast<std::int64_t>(ipc_ns::order_reduced_message::parse(const_cast<std::byte*>(data))->timestamp.get().value());
        default: return 0;
    }
}

// and such a frame stamped with its event's time, and marked as ending it or not; any other is left as it is.
inline void stamp_event(char* frame, std::size_t length, std::int64_t time, bool ends) {
    if (length < 3) return;
    std::byte* data = reinterpret_cast<std::byte*>(frame) + 3;
    switch (frame[2]) {
        case IpcType::OrderRested: { if (length < 3 + sizeof(ipc_ns::order_rested_message)) return; auto* m = ipc_ns::order_rested_message::parse(data); m->timestamp.set(time); m->ends_event.set(static_cast<std::remove_cvref_t<decltype(m->ends_event.get().value())>>(ends ? 1 : 0)); return; }
        case IpcType::OrderCanceled: { if (length < 3 + sizeof(ipc_ns::order_canceled_message)) return; auto* m = ipc_ns::order_canceled_message::parse(data); m->timestamp.set(time); m->ends_event.set(static_cast<std::remove_cvref_t<decltype(m->ends_event.get().value())>>(ends ? 1 : 0)); return; }
        case IpcType::Trade: { if (length < 3 + sizeof(ipc_ns::trade_message)) return; auto* m = ipc_ns::trade_message::parse(data); m->timestamp.set(time); m->ends_event.set(static_cast<std::remove_cvref_t<decltype(m->ends_event.get().value())>>(ends ? 1 : 0)); return; }
        case IpcType::OrderEliminated: { if (length < 3 + sizeof(ipc_ns::order_eliminated_message)) return; auto* m = ipc_ns::order_eliminated_message::parse(data); m->timestamp.set(time); m->ends_event.set(static_cast<std::remove_cvref_t<decltype(m->ends_event.get().value())>>(ends ? 1 : 0)); return; }
        case IpcType::OrderReplaced: { if (length < 3 + sizeof(ipc_ns::order_replaced_message)) return; auto* m = ipc_ns::order_replaced_message::parse(data); m->timestamp.set(time); m->ends_event.set(static_cast<std::remove_cvref_t<decltype(m->ends_event.get().value())>>(ends ? 1 : 0)); return; }
        case IpcType::OrderReduced: { if (length < 3 + sizeof(ipc_ns::order_reduced_message)) return; auto* m = ipc_ns::order_reduced_message::parse(data); m->timestamp.set(time); m->ends_event.set(static_cast<std::remove_cvref_t<decltype(m->ends_event.get().value())>>(ends ? 1 : 0)); return; }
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

    void on_new_order(const matching::Order& order, std::string_view instrument = instrument_symbol) {
        ipc_ns::new_order_message m{};
        m.timestamp.set(send_time_nanos());
        m.symbol.set(instrument);
        m.order_id.set(order.id);
        m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
        m.price.set(order.peg == matching::Peg::None ? order.price : order.limit == matching::market(order.side) ? 0 : order.limit);
        m.quantity.set(static_cast<std::uint32_t>(order.qty));
        m.order_type.set(static_cast<std::remove_cvref_t<decltype(m.order_type.get().value())>>(order.peg != matching::Peg::None ? 'P' : order.price == matching::market(order.side) ? '1' : '2'));
        m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(order.lifetime == matching::Lifetime::Session ? '0' : order.lifetime == matching::Lifetime::Immediate ? '3' : order.lifetime == matching::Lifetime::Whole ? '4' : order.lifetime == matching::Lifetime::Extended ? '5' : order.lifetime == matching::Lifetime::Timed ? '6' : order.lifetime == matching::Lifetime::Hours ? 'M' : order.lifetime == matching::Lifetime::Opening ? '2' : '7'));
        m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.shown ? 'Y' : 'N'));
        m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>(order.only == matching::Cross::Intraday ? 'H' : order.only == matching::Cross::Closing ? 'C' : order.only == matching::Cross::Opening ? 'O' : 'N'));
        m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>(order.peg == matching::Peg::Far ? 'P' : order.peg == matching::Peg::Near ? 'o' : order.peg == matching::Peg::Midpoint ? 'M' : 'N'));
        m.expire_time.set(static_cast<std::remove_cvref_t<decltype(m.expire_time.get().value())>>(order.expires));
        m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>(order.instruction == matching::Instruction::Discretionary ? 'j' : order.instruction == matching::Instruction::TradeAt ? 'y' : order.instruction == matching::Instruction::Sweep ? 'f' : order.instruction == matching::Instruction::Routed ? 'u' : 'i'));
        detail_ipc::emit_framed(emit_, IpcType::NewOrder, m);
    }

    bool on_cancel(std::uint64_t id, std::string_view instrument = instrument_symbol) {
        ipc_ns::cancel_order_message m{};
        m.order_id.set(id);
        m.symbol.set(instrument);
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
                const std::optional<matching::Cross> only = cross_of(m->cross_type.get().value());
                const std::optional<matching::Peg> peg = peg_of(m->peg.get().value());
                const bool pegged = static_cast<char>(m->order_type.get().value()) == 'P';
                const std::optional<matching::Instruction> instruction = instruction_of(m->instruction.get().value());
                if (m->quantity.get().value() == 0 || !market || !peg || (*peg != matching::Peg::None) != pegged || !instruction || !lifetime || !only) {
                    matching::Order refused{};
                    refused.id    = m->order_id.get().value();
                    refused.side  = side;
                    refused.price = m->price.get().value();
                    refused.qty   = m->quantity.get().value();
                    on_refused_(refused, m->quantity.get().value() == 0 ? Refusal::Quantity : !market ? Refusal::Type : !peg || (*peg != matching::Peg::None) != pegged ? Refusal::Type : !instruction ? Refusal::Type : !lifetime ? Refusal::Lifetime : Refusal::Cross, m->symbol.get_trimmed().value());
                    return true;
                }
                const matching::Order order = [&] { matching::Order made = matching::Order{
                    m->order_id.get().value(),
                    side,
                    *market || (pegged && m->price.get().value() == 0) ? matching::market(side) : m->price.get().value(),
                    m->quantity.get().value(),
                    *lifetime,
                    static_cast<char>(m->display.get().value()) != 'N',
                    *only,
                    *peg,
                    *market || (pegged && m->price.get().value() == 0) ? matching::market(side) : m->price.get().value(),
                    static_cast<std::int64_t>(m->peg_difference.get().value()),
                    static_cast<std::int64_t>(m->expire_time.get().value()),
                    *instruction,
                    static_cast<std::uint64_t>(m->min_qty.get().value()),
                    static_cast<char>(m->minimum_method.get().value()) == 'M' ? matching::MinMethod::EachCanceling : static_cast<char>(m->minimum_method.get().value()) == 'A' ? matching::MinMethod::EachWhole : matching::MinMethod::Composite,
                    static_cast<char>(m->post_only.get().value()) == 'P',
                    static_cast<char>(m->trade_now.get().value()) == 'Y',
                    *peg == matching::Peg::Midpoint && static_cast<char>(m->peg_fixing.get().value()) == 'F',
                    static_cast<char>(m->short_sale.get().value()) == '5',
                    static_cast<std::uint64_t>(m->max_floor.get().value()),
                    static_cast<std::uint64_t>(m->self_match_group.get().value()),
                    prevention_of(m->self_match_modifier.get().value()).value_or(matching::Prevention::None),
                }; made.random = static_cast<std::uint64_t>(m->random_reserve.get().value()); return made; }();
                // To the book of the instrument it names, where the engine keeps one for each.
                if constexpr (requires { engine_.on_new_order(order, m->symbol.get_trimmed().value()); })
                    engine_.on_new_order(order, m->symbol.get_trimmed().value());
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
                if constexpr (requires { engine_.on_cancel(m->order_id.get().value(), m->symbol.get_trimmed().value()); })
                    taken = engine_.on_cancel(m->order_id.get().value(), m->symbol.get_trimmed().value());
                else
                    taken = engine_.on_cancel(m->order_id.get().value());
                if (!taken) on_refused_.cancel(m->order_id.get().value(), m->symbol.get_trimmed().value());
                return true;
            }
            case IpcType::ReplaceOrder: {
                if (bytes.size() < 3 + sizeof(ipc_ns::replace_order_message)) return false;
                const auto* m = ipc_ns::replace_order_message::parse(const_cast<std::byte*>(data));
                const matching::Side side = static_cast<char>(m->side.get().value()) == 'B' ? matching::Side::Buy : matching::Side::Sell;
                const std::optional<bool> market = market_of(m->order_type.get().value());
                const std::optional<matching::Lifetime> lifetime = lifetime_of(m->time_in_force.get().value());
                const std::optional<matching::Cross> only = cross_of(m->cross_type.get().value());
                const std::optional<matching::Peg> peg = peg_of(m->peg.get().value());
                const bool pegged = static_cast<char>(m->order_type.get().value()) == 'P';
                const std::optional<matching::Instruction> instruction = instruction_of(m->instruction.get().value());
                if (m->quantity.get().value() == 0 || !market || !peg || (*peg != matching::Peg::None) != pegged || !instruction || !lifetime || !only) {
                    matching::Order refused{};
                    refused.id    = m->replacement_id.get().value();
                    refused.side  = side;
                    refused.price = m->price.get().value();
                    refused.qty   = m->quantity.get().value();
                    on_refused_(refused, m->quantity.get().value() == 0 ? Refusal::Quantity : !market ? Refusal::Type : !peg || (*peg != matching::Peg::None) != pegged ? Refusal::Type : !instruction ? Refusal::Type : !lifetime ? Refusal::Lifetime : Refusal::Cross, m->symbol.get_trimmed().value());
                    return true;
                }
                const matching::Order order = [&] { matching::Order made = matching::Order{
                    m->replacement_id.get().value(),
                    side,
                    *market || (pegged && m->price.get().value() == 0) ? matching::market(side) : m->price.get().value(),
                    m->quantity.get().value(),
                    *lifetime,
                    static_cast<char>(m->display.get().value()) != 'N',
                    *only,
                    *peg,
                    *market || (pegged && m->price.get().value() == 0) ? matching::market(side) : m->price.get().value(),
                    static_cast<std::int64_t>(m->peg_difference.get().value()),
                    0,
                    *instruction,
                    static_cast<std::uint64_t>(m->min_qty.get().value()),
                    matching::MinMethod::Composite,
                    static_cast<char>(m->post_only.get().value()) == 'P',
                    static_cast<char>(m->trade_now.get().value()) == 'Y',
                    *peg == matching::Peg::Midpoint && static_cast<char>(m->peg_fixing.get().value()) == 'F',
                    static_cast<char>(m->short_sale.get().value()) == '5',
                    static_cast<std::uint64_t>(m->max_floor.get().value()),
                    static_cast<std::uint64_t>(m->self_match_group.get().value()),
                    prevention_of(m->self_match_modifier.get().value()).value_or(matching::Prevention::None),
                }; made.random = static_cast<std::uint64_t>(m->random_reserve.get().value()); return made; }();
                // To the day of the instrument it names, where the engine keeps one for each; an
                // engine without a day - a test's bare book - replaces nothing.
                if constexpr (requires { engine_.on_replace(order, m->order_id.get().value(), m->symbol.get_trimmed().value()); })
                    engine_.on_replace(order, m->order_id.get().value(), m->symbol.get_trimmed().value());
                return true;
            }
            case IpcType::PhaseRequest: {
                if constexpr (TradingDay<Engine>) {
                    if (bytes.size() < 3 + sizeof(ipc_ns::phase_request_message)) return false;
                    const auto* m = ipc_ns::phase_request_message::parse(const_cast<std::byte*>(data));
                    const auto change = phase_change(static_cast<char>(m->phase_change.get().value()));
                    phase_reason_ = std::string(m->reason.get_trimmed().value());   // why, which what is announced of it says
                    const auto board = board_of(static_cast<char>(m->board.get().value()));
                    if (!change || !board) return false;
                    if (const auto named = m->symbol.get_trimmed().value(); named != decltype(named){}) {   // one instrument's day alone
                        change_phase(engine_, *board, *change, named);
                    } else {
                        change_phase(engine_, *board, *change);
                    }
                    phase_reason_.clear();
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
            case IpcType::BookRequest: {
                if (bytes.size() < 3 + sizeof(ipc_ns::book_request_message)) return false;
                book_asked_ = true;
                return true;
            }
            case IpcType::BreakTrade: {
                if (bytes.size() < 3 + sizeof(ipc_ns::break_trade_message)) return false;
                const auto* m = ipc_ns::break_trade_message::parse(const_cast<std::byte*>(data));
                break_asked_ = std::pair<std::uint64_t, char>{ static_cast<std::uint64_t>(m->execution_id.get().value()), static_cast<char>(m->break_reason.get().value()) };
                return true;
            }
            case IpcType::AdjustSchedule:   // the schedule adjusted, as its sequencer applied it: nothing to do
                return bytes.size() >= 3 + sizeof(ipc_ns::adjust_schedule_message);
            case IpcType::MakeChange:   // an operator's change, made by its sequencer's schedule as the Phase Request before it: nothing to do
                return bytes.size() >= 3 + sizeof(ipc_ns::make_change_message);
            case IpcType::ExchangeStateStart: {
                if (bytes.size() < 3 + sizeof(ipc_ns::exchange_state_start_message)) return false;
                exchange_state_taken_.assign(bytes.data(), bytes.size());
                return true;
            }
            case IpcType::ExchangeStateRestriction: {
                if (bytes.size() < 3 + sizeof(ipc_ns::exchange_state_restriction_message)) return false;
                exchange_state_taken_.assign(bytes.data(), bytes.size());
                return true;
            }
            case IpcType::ExchangeStateEnd: {
                if (bytes.size() < 3 + sizeof(ipc_ns::exchange_state_end_message)) return false;
                exchange_state_taken_.assign(bytes.data(), bytes.size());
                return true;
            }
            default:
                return false;
        }
    }

    // Did the message just read ask for the engine's book? Asked once, answered once.
    bool book_asked() { const bool asked = book_asked_; book_asked_ = false; return asked; }

    // The place of the message just read in the order its sequencer put everything in; 0 where none numbered it.
    std::uint64_t book_sequence() const { return sequenced_; }
    // The match the message just read asked to be broken, and why; asked once, answered once.
    std::optional<std::pair<std::uint64_t, char>> break_asked() { auto asked = break_asked_; break_asked_.reset(); return asked; }
    // The exchange state's frame the message just read was; empty for any other. Asked once, answered once.
    std::string exchange_state_taken() { std::string taken; taken.swap(exchange_state_taken_); return taken; }
    // Why the change of phase being made is made, as its request said; nothing while none is.
    std::string_view phase_reason() const { return phase_reason_; }

private:
    Engine& engine_;
    std::string phase_reason_;   // why the change of phase being made is made
    bool book_asked_ = false;   // the message just read asked for the engine's book
    std::optional<std::pair<std::uint64_t, char>> break_asked_;   // the match the message just read asked to be broken, and why
    std::string exchange_state_taken_;   // the exchange state's frame the message just read was, copied; empty for any other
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
template <typename OnTrade, typename OnRest, typename OnCanceled = IgnoreEvent, typename OnAccepted = IgnoreEvent, typename OnEliminated = IgnoreEvent, typename OnRefused = IgnoreEvent, typename OnAnnounced = IgnoreEvent, typename OnCrossed = IgnoreEvent, typename OnIndicated = IgnoreEvent, typename OnReplaced = IgnoreEvent, typename OnReduced = IgnoreEvent, typename OnCancelRefused = IgnoreEvent, typename OnBroken = IgnoreEvent, typename OnPriceTest = IgnoreEvent, typename OnInstrument = IgnoreEvent, typename OnExchangeStateStart = IgnoreEvent, typename OnExchangeStateRestriction = IgnoreEvent, typename OnExchangeStateEnd = IgnoreEvent>
class IpcEventServer {
public:
    IpcEventServer(OnTrade on_trade, OnRest on_rest)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_() {}

    IpcEventServer(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled) {}

    IpcEventServer(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnAccepted on_accepted, OnEliminated on_eliminated, OnRefused on_refused, OnAnnounced on_announced, OnCrossed on_crossed, OnIndicated on_indicated, OnReplaced on_replaced, OnReduced on_reduced, OnCancelRefused on_cancel_refused, OnBroken on_broken, OnPriceTest on_price_test, OnInstrument on_instrument, OnExchangeStateStart on_exchange_state_start, OnExchangeStateRestriction on_exchange_state_restriction, OnExchangeStateEnd on_exchange_state_end)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_accepted_(on_accepted), on_eliminated_(on_eliminated), on_refused_(on_refused), on_announced_(on_announced), on_crossed_(on_crossed), on_indicated_(on_indicated), on_replaced_(on_replaced), on_reduced_(on_reduced), on_cancel_refused_(on_cancel_refused), on_broken_(on_broken), on_price_test_(on_price_test), on_instrument_(on_instrument), on_exchange_state_start_(on_exchange_state_start), on_exchange_state_restriction_(on_exchange_state_restriction), on_exchange_state_end_(on_exchange_state_end) {}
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
            case IpcType::OrderReduced: {
                if (bytes.size() < 3 + sizeof(ipc_ns::order_reduced_message)) return false;
                on_reduced_(*ipc_ns::order_reduced_message::parse(const_cast<std::byte*>(data)));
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
            case IpcType::PriceTest: {
                if (bytes.size() < 3 + sizeof(ipc_ns::price_test_message)) return false;
                on_price_test_(*ipc_ns::price_test_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::Instrument: {
                if (bytes.size() < 3 + sizeof(ipc_ns::instrument_message)) return false;
                on_instrument_(*ipc_ns::instrument_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::ExchangeStateStart: {
                if (bytes.size() < 3 + sizeof(ipc_ns::exchange_state_start_message)) return false;
                on_exchange_state_start_(*ipc_ns::exchange_state_start_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::ExchangeStateRestriction: {
                if (bytes.size() < 3 + sizeof(ipc_ns::exchange_state_restriction_message)) return false;
                on_exchange_state_restriction_(*ipc_ns::exchange_state_restriction_message::parse(const_cast<std::byte*>(data)));
                return true;
            }
            case IpcType::ExchangeStateEnd: {
                if (bytes.size() < 3 + sizeof(ipc_ns::exchange_state_end_message)) return false;
                on_exchange_state_end_(*ipc_ns::exchange_state_end_message::parse(const_cast<std::byte*>(data)));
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
    OnReduced   on_reduced_;
    OnCancelRefused on_cancel_refused_;
    OnBroken    on_broken_;
    OnPriceTest on_price_test_;
    OnInstrument on_instrument_;
    OnExchangeStateStart on_exchange_state_start_;
    OnExchangeStateRestriction on_exchange_state_restriction_;
    OnExchangeStateEnd on_exchange_state_end_;
};

// Event-side encoders: matching-engine events as Ipc messages (consumed by feed
// publishers / the gateway / recorders in a multi-process deployment).
template <typename Emit>
inline void emit_trade(Emit& emit, const matching::Trade& trade, std::string_view instrument = instrument_symbol, std::int64_t session = 'C') {
    ipc_ns::trade_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
    m.aggressor_order_id.set(trade.aggressor_id);
    m.resting_order_id.set(trade.resting_id);
    m.execution_id.set(trade.match_id);
    m.price.set(trade.price);
    m.quantity.set(static_cast<std::uint32_t>(trade.qty));
    m.auction.set(static_cast<std::remove_cvref_t<decltype(m.auction.get().value())>>(auctioned(trade.cross)));
    m.resting_display.set(static_cast<std::remove_cvref_t<decltype(m.resting_display.get().value())>>(trade.resting_shown ? 'Y' : 'N'));
    m.aggressor_display.set(static_cast<std::remove_cvref_t<decltype(m.aggressor_display.get().value())>>(trade.aggressor_shown ? 'Y' : 'N'));
    m.aggressor_instruction.set(static_cast<std::remove_cvref_t<decltype(m.aggressor_instruction.get().value())>>(trade.aggressor_instruction == matching::Instruction::Discretionary ? 'j' : trade.aggressor_instruction == matching::Instruction::TradeAt ? 'y' : trade.aggressor_instruction == matching::Instruction::Sweep ? 'f' : trade.aggressor_instruction == matching::Instruction::Routed ? 'u' : 'i'));
    m.replaced_order_id.set(trade.replaced);
    m.market_session.set(static_cast<std::remove_cvref_t<decltype(m.market_session.get().value())>>(session));
    detail_ipc::emit_framed(emit, IpcType::Trade, m);
}

template <typename Emit>
inline void emit_rested(Emit& emit, const matching::Order& order, std::string_view instrument = instrument_symbol, std::int64_t session = 'C') {
    ipc_ns::order_rested_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
    m.order_id.set(order.id);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.price);
    m.quantity.set(static_cast<std::uint32_t>(matching::showing(order)));
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.shown ? 'Y' : 'N'));
    m.refreshed_from.set(order.renamed);   // the id it stood under, where what it shows was refreshed
    m.market_session.set(static_cast<std::remove_cvref_t<decltype(m.market_session.get().value())>>(session));
    detail_ipc::emit_framed(emit, IpcType::OrderRested, m);
}

template <typename Emit>
inline void emit_canceled(Emit& emit, const matching::Order& order, std::string_view instrument = instrument_symbol, std::int64_t session = 'C') {
    ipc_ns::order_canceled_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.symbol.set(instrument);
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.shown ? 'Y' : 'N'));
    m.prevented.set(static_cast<std::remove_cvref_t<decltype(m.prevented.get().value())>>(order.prevented.qty > 0 ? 'Y' : 'N'));
    if (order.prevented.qty > 0) m.prevented_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.prevented_liquidity.get().value())>>(order.prevented.resting ? 'A' : 'R'));
    m.prevented_display.set(static_cast<std::remove_cvref_t<decltype(m.prevented_display.get().value())>>(order.prevented.shown ? 'Y' : 'N'));
    m.prevented_quantity.set(static_cast<std::remove_cvref_t<decltype(m.prevented_quantity.get().value())>>(order.prevented.qty));
    m.prevented_price.set(static_cast<std::remove_cvref_t<decltype(m.prevented_price.get().value())>>(order.prevented.price));
    m.prevented_against.set(static_cast<std::remove_cvref_t<decltype(m.prevented_against.get().value())>>(order.prevented.against));
    m.market_session.set(static_cast<std::remove_cvref_t<decltype(m.market_session.get().value())>>(session));
    detail_ipc::emit_framed(emit, IpcType::OrderCanceled, m);
}

template <typename Emit>
inline void emit_accepted(Emit& emit, const matching::Order& order, std::string_view instrument = instrument_symbol) {
    ipc_ns::order_accepted_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.symbol.set(instrument);
    detail_ipc::emit_framed(emit, IpcType::OrderAccepted, m);
}


template <typename Emit>
inline void emit_eliminated(Emit& emit, const matching::Order& order, std::string_view = instrument_symbol, std::int64_t session = 'C') {
    ipc_ns::order_eliminated_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.peg == matching::Peg::None ? order.price : order.limit == matching::market(order.side) ? 0 : order.limit);
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.shown ? 'Y' : 'N'));
    m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(order.lifetime == matching::Lifetime::Session ? '0' : order.lifetime == matching::Lifetime::Immediate ? '3' : order.lifetime == matching::Lifetime::Whole ? '4' : order.lifetime == matching::Lifetime::Extended ? '5' : order.lifetime == matching::Lifetime::Timed ? '6' : order.lifetime == matching::Lifetime::Hours ? 'M' : order.lifetime == matching::Lifetime::Opening ? '2' : '7'));
    m.market_session.set(static_cast<std::remove_cvref_t<decltype(m.market_session.get().value())>>(session));
    detail_ipc::emit_framed(emit, IpcType::OrderEliminated, m);
}


template <typename Emit>
inline void emit_replaced(Emit& emit, std::uint64_t replaced, const matching::Order& order, std::string_view instrument = instrument_symbol, std::int64_t session = 'C') {
    ipc_ns::order_replaced_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(replaced);
    m.replacement_id.set(order.id);
    m.symbol.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.peg == matching::Peg::None ? order.price : order.limit == matching::market(order.side) ? 0 : order.limit);
    m.quantity.set(static_cast<std::uint32_t>(matching::showing(order)));
    m.open_quantity.set(static_cast<std::uint32_t>(order.qty));
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.shown ? 'Y' : 'N'));
    m.arrival.set(static_cast<std::remove_cvref_t<decltype(m.arrival.get().value())>>(order.traded_arriving ? 'Y' : 'N'));
    m.market_session.set(static_cast<std::remove_cvref_t<decltype(m.market_session.get().value())>>(session));
    detail_ipc::emit_framed(emit, IpcType::OrderReplaced, m);
}


template <typename Emit>
inline void emit_reduced(Emit& emit, const matching::Order& order, std::uint64_t taken, std::string_view instrument = instrument_symbol, std::int64_t session = 'C') {
    ipc_ns::order_reduced_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
    m.order_id.set(order.id);
    m.quantity.set(static_cast<std::uint32_t>(taken));
    m.remaining.set(static_cast<std::remove_cvref_t<decltype(m.remaining.get().value())>>(order.qty));
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.shown ? 'Y' : 'N'));
    m.prevented.set(static_cast<std::remove_cvref_t<decltype(m.prevented.get().value())>>(order.prevented.qty > 0 ? 'Y' : 'N'));
    if (order.prevented.qty > 0) m.prevented_liquidity.set(static_cast<std::remove_cvref_t<decltype(m.prevented_liquidity.get().value())>>(order.prevented.resting ? 'A' : 'R'));
    m.prevented_display.set(static_cast<std::remove_cvref_t<decltype(m.prevented_display.get().value())>>(order.prevented.shown ? 'Y' : 'N'));
    m.prevented_quantity.set(static_cast<std::remove_cvref_t<decltype(m.prevented_quantity.get().value())>>(order.prevented.qty));
    m.prevented_price.set(static_cast<std::remove_cvref_t<decltype(m.prevented_price.get().value())>>(order.prevented.price));
    m.prevented_against.set(static_cast<std::remove_cvref_t<decltype(m.prevented_against.get().value())>>(order.prevented.against));
    m.market_session.set(static_cast<std::remove_cvref_t<decltype(m.market_session.get().value())>>(session));
    detail_ipc::emit_framed(emit, IpcType::OrderReduced, m);
}


// The question of the engine's own book: every order it holds, as of this message's place in the
// order its sequencer puts everything in.
template <typename Emit>
inline void emit_book_request(Emit& emit) {
    ipc_ns::book_request_message m{};
    m.timestamp.set(send_time_nanos());
    detail_ipc::emit_framed(emit, IpcType::BookRequest, m);
}

// One order of the engine's book, where the engine holds it, and the request it answers.
template <typename Emit>
inline void emit_book_order(Emit& emit, const matching::Order& order, char where, std::uint64_t sequence, std::string_view instrument = instrument_symbol) {
    ipc_ns::book_order_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.symbol.set(instrument);
    m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>(order.side == matching::Side::Buy ? 'B' : 'S'));
    m.price.set(order.peg == matching::Peg::None ? order.price : order.limit == matching::market(order.side) ? 0 : order.limit);
    m.quantity.set(static_cast<std::uint32_t>(order.qty));
    m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>(order.shown ? 'Y' : 'N'));
    m.book_sequence.set(static_cast<std::remove_cvref_t<decltype(m.book_sequence.get().value())>>(sequence));
    m.book_place.set(static_cast<std::remove_cvref_t<decltype(m.book_place.get().value())>>(where));
    detail_ipc::emit_framed(emit, IpcType::BookOrder, m);
}

// The end of the engine's book: how many orders it just said, and the request they answer.
template <typename Emit>
inline void emit_book_end(Emit& emit, std::uint64_t orders, std::uint64_t sequence) {
    ipc_ns::book_end_message m{};
    m.timestamp.set(send_time_nanos());
    m.book_sequence.set(static_cast<std::remove_cvref_t<decltype(m.book_sequence.get().value())>>(sequence));
    m.book_orders.set(static_cast<std::remove_cvref_t<decltype(m.book_orders.get().value())>>(orders));
    detail_ipc::emit_framed(emit, IpcType::BookEnd, m);
}

// The request a Book End answers, where a frame is one: none of any other.
inline std::optional<std::uint64_t> book_end_of(std::string_view bytes) {
    if (bytes.size() < 3 + sizeof(ipc_ns::book_end_message) || bytes[2] != IpcType::BookEnd) return std::nullopt;
    const auto* m = ipc_ns::book_end_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(bytes.data()) + 3));
    return static_cast<std::uint64_t>(m->book_sequence.get().value());
}

// The exchange state (Exchange.ExchangeState): what a trading day leaves for the next. As each board's day ends its engine says its
// open good-till orders - each with its place in its book, its firm, and whether it is held deactivated - and each book's
// reference for the next day, and the gateway says whose each order is; the exchange state keeps them. As the next day starts the
// trading day asks for the day before, and the exchange state says each engine's back, through its sequencer. An exchange state starts and
// ends: its end counts what it holds, and a checksum of it, so an exchange state cut short is known.
namespace exchange_state {

// The start of an exchange state: the business date it is of, and whose it is - the board or the gateway saying it as a day ends;
// blank as a day starts.
struct Start {
    std::uint32_t date = 0;
    std::string   part;
};

// The end of an exchange state: how many orders, references and owners it holds, and their checksum.
struct End {
    std::uint32_t date = 0;
    std::string   part;
    std::uint32_t count = 0;
    std::uint64_t checksum = 0;
};

// The trading day's question: the date it serves, and the trading day before it, whose exchange state it takes.
struct Asked {
    std::uint32_t date = 0;
    std::uint32_t previous = 0;
};

// A restriction a book was put under during the day, kept through the next trading day: the instrument it is of, and the
// board saying it as its day ends; blank as the next day starts.
struct Restriction {
    std::string instrument;
    std::string   part;
};

// Is a frame one of the exchange state's?
inline bool is_exchange_state(std::string_view bytes) {
    if (bytes.size() < 3) {
        return false;
    }
    const char type = bytes[2];
    return type == IpcType::ExchangeStateAsked || type == IpcType::ExchangeStateStart || type == IpcType::ExchangeStateRestriction || type == IpcType::ExchangeStateEnd;
}

// A day as the exchange state's messages date it: YYYYMMDD.
inline std::uint32_t dated(std::chrono::sys_days day) {
    const std::chrono::year_month_day ymd{ day };
    return static_cast<std::uint32_t>(static_cast<int>(ymd.year())) * 10000 + static_cast<unsigned>(ymd.month()) * 100 + static_cast<unsigned>(ymd.day());
}

// The kind of a frame: its type code.
inline char kind_of(std::string_view bytes) { return bytes.size() < 3 ? '\0' : bytes[2]; }

// A checksum of the frames an exchange state holds, each added in turn: FNV-1a over their bytes. Start it at `basis`.
inline constexpr std::uint64_t basis = 14695981039346656037ULL;
inline std::uint64_t checksum(std::uint64_t sum, std::string_view bytes) {
    for (const char byte : bytes) {
        sum ^= static_cast<unsigned char>(byte);
        sum *= 1099511628211ULL;
    }
    return sum;
}

// What a frame says, added to a checksum: its type and everything it holds but its timestamp and its sequence, which
// each component it passes through stamps anew - so an exchange state is summed alike as it is said, kept and said back.
inline std::uint64_t summed(std::uint64_t sum, std::string_view frame) {
    if (frame.size() < 3) {
        return sum;
    }
    sum = checksum(sum, frame.substr(2, 1));
    constexpr std::size_t from = 3 + 16;
    return frame.size() > from ? checksum(sum, frame.substr(from)) : sum;
}

// A text field as a message carries it, without its padding.
inline std::string text(std::string_view field) {
    while (!field.empty() && (field.back() == '\0' || field.back() == ' ')) {
        field.remove_suffix(1);
    }
    return std::string(field);
}

// A text field one character long, which a message carries as a char: blank where it holds nothing.
inline std::string text(char field) {
    return field == '\0' || field == ' ' ? std::string{} : std::string(1, field);
}

// Sets a text field: one that holds text takes it whole; one a character long, which holds a char, takes its one character.
template <typename Field>
inline void set_text(Field& field, std::string_view value) {
    if constexpr (requires { field.set(value); }) {
        field.set(value);
    } else {
        field.set(value.empty() ? '\0' : value.front());
    }
}

template <typename Struct>
inline const Struct* read_as(std::string_view bytes, char type) {
    if (bytes.size() < 3 + sizeof(Struct) || bytes[2] != type) {
        return nullptr;
    }
    return Struct::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(bytes.data()) + 3));
}

// The trading day's question, said as it starts.
template <typename Emit>
inline void emit_asked(Emit& emit, std::uint32_t date, std::uint32_t previous) {
    ipc_ns::exchange_state_asked_message m{};
    m.timestamp.set(send_time_nanos());
    m.business_date.set(static_cast<std::remove_cvref_t<decltype(m.business_date.get().value())>>(date));
    m.previous_day.set(static_cast<std::remove_cvref_t<decltype(m.previous_day.get().value())>>(previous));
    detail_ipc::emit_framed(emit, IpcType::ExchangeStateAsked, m);
}

// The start of an exchange state; false, and nothing said, where its part is longer than the message holds.
template <typename Emit>
inline bool emit_start(Emit& emit, std::uint32_t date, std::string_view part) {
    ipc_ns::exchange_state_start_message m{};
    m.timestamp.set(send_time_nanos());
    m.business_date.set(static_cast<std::remove_cvref_t<decltype(m.business_date.get().value())>>(date));
    if (part.size() > decltype(m.exchange_state_part)::size) { return false; }
    set_text(m.exchange_state_part, part);
    detail_ipc::emit_framed(emit, IpcType::ExchangeStateStart, m);
    return true;
}

// A restriction kept through the next trading day; false, and nothing said, where its part is longer than the message holds.
template <typename Emit>
inline bool emit_restriction(Emit& emit, const Restriction& kept) {
    ipc_ns::exchange_state_restriction_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(kept.instrument);
    if (kept.part.size() > decltype(m.exchange_state_part)::size) { return false; }
    set_text(m.exchange_state_part, kept.part);
    detail_ipc::emit_framed(emit, IpcType::ExchangeStateRestriction, m);
    return true;
}

// The end of an exchange state; false, and nothing said, where its part is longer than the message holds.
template <typename Emit>
inline bool emit_end(Emit& emit, std::uint32_t date, std::string_view part, std::uint32_t count, std::uint64_t sum) {
    ipc_ns::exchange_state_end_message m{};
    m.timestamp.set(send_time_nanos());
    m.business_date.set(static_cast<std::remove_cvref_t<decltype(m.business_date.get().value())>>(date));
    if (part.size() > decltype(m.exchange_state_part)::size) { return false; }
    set_text(m.exchange_state_part, part);
    m.exchange_state_count.set(static_cast<std::remove_cvref_t<decltype(m.exchange_state_count.get().value())>>(count));
    m.exchange_state_checksum.set(static_cast<std::remove_cvref_t<decltype(m.exchange_state_checksum.get().value())>>(sum));
    detail_ipc::emit_framed(emit, IpcType::ExchangeStateEnd, m);
    return true;
}

// Each read from its message, and from its frame: none for a frame of another kind, or one too short.
inline Asked asked_from(const ipc_ns::exchange_state_asked_message& m) {
    return Asked{ static_cast<std::uint32_t>(m.business_date.get().value()), static_cast<std::uint32_t>(m.previous_day.get().value()) };
}

inline Start start_from(const ipc_ns::exchange_state_start_message& m) {
    return Start{ static_cast<std::uint32_t>(m.business_date.get().value()), text(m.exchange_state_part.get().value()) };
}

inline Restriction restriction_from(const ipc_ns::exchange_state_restriction_message& m) {
    return Restriction{ text(m.symbol.get().value()), text(m.exchange_state_part.get().value()) };
}

inline End end_from(const ipc_ns::exchange_state_end_message& m) {
    return End{ static_cast<std::uint32_t>(m.business_date.get().value()), text(m.exchange_state_part.get().value()),
                static_cast<std::uint32_t>(m.exchange_state_count.get().value()), static_cast<std::uint64_t>(m.exchange_state_checksum.get().value()) };
}

inline std::optional<Asked> asked_of(std::string_view bytes) {
    const auto* m = read_as<ipc_ns::exchange_state_asked_message>(bytes, IpcType::ExchangeStateAsked);
    return m == nullptr ? std::nullopt : std::optional<Asked>(asked_from(*m));
}

inline std::optional<Start> start_of(std::string_view bytes) {
    const auto* m = read_as<ipc_ns::exchange_state_start_message>(bytes, IpcType::ExchangeStateStart);
    return m == nullptr ? std::nullopt : std::optional<Start>(start_from(*m));
}

inline std::optional<Restriction> restriction_of(std::string_view bytes) {
    const auto* m = read_as<ipc_ns::exchange_state_restriction_message>(bytes, IpcType::ExchangeStateRestriction);
    return m == nullptr ? std::nullopt : std::optional<Restriction>(restriction_from(*m));
}

inline std::optional<End> end_of(std::string_view bytes) {
    const auto* m = read_as<ipc_ns::exchange_state_end_message>(bytes, IpcType::ExchangeStateEnd);
    return m == nullptr ? std::nullopt : std::optional<End>(end_from(*m));
}

}   // namespace exchange_state

// The codes a match may be broken for, as the venue's Ipc gives them.
inline constexpr std::string_view break_reasons = "RMBH";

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
inline void emit_trade_broken(Emit& emit, std::uint64_t execution, std::uint64_t aggressor, std::uint64_t resting, char reason, const matching::Trade& trade, std::int64_t session, std::string_view instrument = instrument_symbol) {
    ipc_ns::trade_broken_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
    m.execution_id.set(execution);
    m.aggressor_order_id.set(aggressor);
    m.resting_order_id.set(resting);
    m.break_reason.set(static_cast<std::remove_cvref_t<decltype(m.break_reason.get().value())>>(reason));
    m.price.set(trade.price);
    m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(trade.qty));
    m.auction.set(static_cast<std::remove_cvref_t<decltype(m.auction.get().value())>>(auctioned(trade.cross)));
    m.market_session.set(static_cast<std::remove_cvref_t<decltype(m.market_session.get().value())>>(session));
    m.aggressor_instruction.set(static_cast<std::remove_cvref_t<decltype(m.aggressor_instruction.get().value())>>(trade.aggressor_instruction == matching::Instruction::Discretionary ? 'j' : trade.aggressor_instruction == matching::Instruction::TradeAt ? 'y' : trade.aggressor_instruction == matching::Instruction::Sweep ? 'f' : trade.aggressor_instruction == matching::Instruction::Routed ? 'u' : 'i'));
    detail_ipc::emit_framed(emit, IpcType::TradeBroken, m);
}

// An operator's adjustment of the venue's schedule (IEX Rule 11.350(h): the Exchange "may adjust the timing of or
// suspend the auctions"): the change the venue's Ipc codes `change`, made `due` seconds after the day starts, or held -
// not made until adjusted again - where `due` is schedule_suspended. Market operations writes it to each engine's
// sequencer, which applies it to the schedule it holds, then numbers it and hands it on: the engine takes it and does
// nothing with it, hearing the change when it is then due.
inline constexpr std::uint32_t schedule_suspended = 4294967295U;

template <typename Emit>
inline void emit_adjust_schedule(Emit& emit, char change, std::uint32_t due) {
    ipc_ns::adjust_schedule_message m{};
    m.timestamp.set(send_time_nanos());
    m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>(change));
    m.due.set(static_cast<std::remove_cvref_t<decltype(m.due.get().value())>>(due));
    detail_ipc::emit_framed(emit, IpcType::AdjustSchedule, m);
}

// The adjustment a frame holds - the change's code and when it is now due - where it is one.
inline std::optional<std::pair<char, std::uint32_t>> adjustment(std::string_view frame) {
    if (frame.size() < 3 + sizeof(ipc_ns::adjust_schedule_message) || frame[2] != IpcType::AdjustSchedule) return std::nullopt;
    const auto* m = ipc_ns::adjust_schedule_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data())) + 3);
    return std::pair<char, std::uint32_t>{ static_cast<char>(m->phase_change.get().value()), static_cast<std::uint32_t>(m->due.get().value()) };
}

// An operator's change of phase made now: the change the venue's Ipc codes `change`, for `reason`, in the day of the
// one security `instrument` names, or in every day where it names none. Market operations writes it to each engine's
// sequencer, which makes it as its schedule makes its own changes - a Phase Request of its own, so a day read again
// from its journal asks again only what it asked - then numbers it and hands it on: the engine takes it and does
// nothing with it, having heard the change.
template <typename Emit>
inline void emit_make_change(Emit& emit, char change, std::string_view reason, std::string_view instrument) {
    ipc_ns::make_change_message m{};
    m.timestamp.set(send_time_nanos());
    m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>(change));
    m.reason.set(reason);
    m.symbol.set(instrument);
    detail_ipc::emit_framed(emit, IpcType::MakeChange, m);
}

// The change a frame holds - its code, the reason and the security - where it is one.
struct MadeChange {
    char change;
    std::string_view reason;
    std::string_view instrument;
};

inline std::optional<MadeChange> made_change(std::string_view frame) {
    if (frame.size() < 3 + sizeof(ipc_ns::make_change_message) || frame[2] != IpcType::MakeChange) return std::nullopt;
    const auto* m = ipc_ns::make_change_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data())) + 3);
    return MadeChange{ static_cast<char>(m->phase_change.get().value()), m->reason.get_trimmed().value(), m->symbol.get_trimmed().value() };
}

// A security the engine put under its short sale price test: a trade printed at or below its declared trigger, or the day
// before kept it under the test through this one: why, in its reason.
template <typename Emit>
inline void emit_price_test(Emit& emit, char reason, std::string_view instrument = instrument_symbol) {
    ipc_ns::price_test_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
    m.price_test_reason.set(static_cast<std::remove_cvref_t<decltype(m.price_test_reason.get().value())>>(reason));
    detail_ipc::emit_framed(emit, IpcType::PriceTest, m);
}
// The trading day's events: an order the engine did not take - the phase it arrived in does not,
// or its type or time in force is none the engine has - and why, and what the venue announces as
// its phases change, each as the internal messaging model codes it.
template <typename Emit>
inline void emit_refused(Emit& emit, const matching::Order& order, Refusal reason, std::string_view = instrument_symbol) {
    ipc_ns::order_refused_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order.id);
    m.refusal_reason.set(static_cast<std::remove_cvref_t<decltype(m.refusal_reason.get().value())>>(reason == Refusal::Type ? 'T' : reason == Refusal::Lifetime ? 'L' : reason == Refusal::Phase ? 'P' : reason == Refusal::Cross ? 'C' : reason == Refusal::Quantity ? 'Q' : reason == Refusal::Halt ? 'H' : 'I'));
    detail_ipc::emit_framed(emit, IpcType::OrderRefused, m);
}

inline char announced(matching::iexlisted::Announcement announcement) {
    switch (announcement) {
        case matching::iexlisted::Announcement::StartOfMessages: return 'O';
        case matching::iexlisted::Announcement::StartOfSystemHours: return 'S';
        case matching::iexlisted::Announcement::StartOfMarketHours: return 'Q';
        case matching::iexlisted::Announcement::Halted: return 'H';
        case matching::iexlisted::Announcement::OperationallyHalted: return 'Y';
        case matching::iexlisted::Announcement::Paused: return 'P';
        case matching::iexlisted::Announcement::OperationallyResumed: return 'N';
        case matching::iexlisted::Announcement::Accepting: return 'A';
        case matching::iexlisted::Announcement::Resumed: return 'T';
        case matching::iexlisted::Announcement::EndOfMarketHours: return 'M';
        case matching::iexlisted::Announcement::EndOfSystemHours: return 'E';
        case matching::iexlisted::Announcement::EndOfMessages: return 'C';
    }
    return '?';
}

inline char announced(matching::noniexlisted::Announcement announcement) {
    switch (announcement) {
        case matching::noniexlisted::Announcement::StartOfMessages: return 'O';
        case matching::noniexlisted::Announcement::StartOfSystemHours: return 'S';
        case matching::noniexlisted::Announcement::StartOfMarketHours: return 'Q';
        case matching::noniexlisted::Announcement::Halted: return 'H';
        case matching::noniexlisted::Announcement::OperationallyHalted: return 'Y';
        case matching::noniexlisted::Announcement::EndOfMarketHours: return 'M';
        case matching::noniexlisted::Announcement::OperationallyResumed: return 'N';
        case matching::noniexlisted::Announcement::Resumed: return 'T';
        case matching::noniexlisted::Announcement::EndOfSystemHours: return 'E';
        case matching::noniexlisted::Announcement::EndOfMessages: return 'C';
    }
    return '?';
}

// What any board announces, coded by the announced() for its board's Announcement.
template <typename Emit, typename Announcement>
inline void emit_announced(Emit& emit, Announcement announcement, std::string_view reason, std::string_view instrument = instrument_symbol) {
    ipc_ns::phase_announced_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
    m.reason.set(reason);
    m.announcement.set(static_cast<std::remove_cvref_t<decltype(m.announcement.get().value())>>(announced(announcement)));
    detail_ipc::emit_framed(emit, IpcType::PhaseAnnounced, m);
}

// The day's request of the engine: a change of phase of one board's day, framed onto the day's link.
// Of one instrument's day on it where it names one, and of every day on it where it names none.
template <typename Emit>
inline void emit_phase_request(Emit& emit, Board board, PhaseChange change, std::string_view reason = {}, std::string_view instrument = {}) {
    ipc_ns::phase_request_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
    m.reason.set(reason);
    m.board.set(static_cast<std::remove_cvref_t<decltype(m.board.get().value())>>(boarded(board)));
    m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>(requested(change)));
    detail_ipc::emit_framed(emit, IpcType::PhaseRequest, m);
}

// An auction the day uncrossed: which one, the price it crossed at, the shares that traded there
// - none when nothing crossed, which is still a cross completed - and the match number of its
// print, where the internal messaging carries one.
inline char crossed(matching::Cross cross) {
    switch (cross) {
        case matching::Cross::Opening: return 'O';
        case matching::Cross::Intraday: return 'I';
        case matching::Cross::Closing: return 'C';
        default: break;
    }
    return '?';
}

template <typename Emit>
inline void emit_crossed(Emit& emit, matching::Cross cross, const matching::Indicative& at, std::uint64_t match, std::string_view instrument = instrument_symbol) {
    ipc_ns::cross_completed_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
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
inline void emit_indicated(Emit& emit, matching::Cross cross, const matching::Indicative& at, std::int64_t collar_reference, std::int64_t collar_lower, std::int64_t collar_upper, std::uint32_t collar_extension, std::string_view instrument = instrument_symbol) {
    ipc_ns::imbalance_indicated_message m{};
    m.timestamp.set(send_time_nanos());
    m.symbol.set(instrument);
    m.cross.set(static_cast<std::remove_cvref_t<decltype(m.cross.get().value())>>(crossed(cross)));
    m.price.set(at.price);
    m.paired_quantity.set(at.qty);
    m.imbalance_quantity.set(at.surplus);
    m.imbalance_direction.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_direction.get().value())>>(imbalanced(at)));
    m.collar_reference.set(static_cast<std::remove_cvref_t<decltype(m.collar_reference.get().value())>>(collar_reference));
    m.collar_lower.set(static_cast<std::remove_cvref_t<decltype(m.collar_lower.get().value())>>(collar_lower));
    m.collar_upper.set(static_cast<std::remove_cvref_t<decltype(m.collar_upper.get().value())>>(collar_upper));
    m.collar_extension.set(static_cast<std::remove_cvref_t<decltype(m.collar_extension.get().value())>>(collar_extension));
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

// A cancel the engine did not take - its phase refuses it, or the order is no longer in the book.
template <typename Emit>
inline void emit_cancel_refused(Emit& emit, std::uint64_t order, std::string_view = instrument_symbol) {
    ipc_ns::cancel_refused_message m{};
    m.timestamp.set(send_time_nanos());
    m.order_id.set(order);
    detail_ipc::emit_framed(emit, IpcType::CancelRefused, m);
}}
