#pragma once

#include "protocols/ipc/IpcBus.hpp"
#include "restart/Restart.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <map>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>
#include <fstream>
#include <iterator>
#include <optional>
#include <stdexcept>

namespace sim::components {

// The order a served venue's outbound sequencer passed its engines' events on in: one byte for each, the place of the
// engine it was of, counted from 1, after its statement of the Ipc whose events it orders (sim::restart::journal_statement).
// Opened on one already there it holds the day so far, which the venue started again
// passes on again in that order as its engines make it again from their sequencers' journals; what is written after
// carries that day on. A byte is whole or not written, so a journal cut short holds every pass it says.
class Passes {
public:
    static_assert(sim::engines < 256, "an engine's place is kept in one byte");

    explicit Passes(std::string path) : path_(std::move(path)) {
        if (std::ifstream in(path_, std::ios::binary); in) kept_.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
        const std::size_t stated = sim::restart::stated(path_, kept_, sim::restart::journal_statement);
        kept_.erase(0, stated == 0 ? kept_.size() : stated);
        out_ = std::fopen(path_.c_str(), "ab");
        if (out_ == nullptr) throw std::runtime_error("cannot write the outbound journal " + path_);
        sim::restart::state(out_, path_, sim::restart::journal_statement, stated);
    }

    ~Passes() {
        if (out_ != nullptr) std::fclose(out_);
    }

    Passes(const Passes&)            = delete;
    Passes& operator=(const Passes&) = delete;

    const std::string& path() const { return path_; }

    // How many passes the day it was opened on holds, and the engine of each.
    std::size_t held() const { return kept_.size(); }
    std::size_t engine(std::size_t at) const { return static_cast<unsigned char>(kept_[at]); }

    // A pass made, after the day so far.
    void write(std::size_t engine) {
        if (std::fputc(static_cast<unsigned char>(engine), out_) == EOF) throw std::runtime_error("cannot write the outbound journal " + path_);
        unflushed_ = true;
    }

    // What was written handed to the system: a process killed then loses none of it.
    void flush() {
        if (!unflushed_) return;
        if (std::fflush(out_) != 0) throw std::runtime_error("cannot write the outbound journal " + path_);
        unflushed_ = false;
    }

private:
    std::string path_;
    std::FILE*  out_ = nullptr;
    std::string kept_;               // the day it was opened on, one byte for each pass
    bool        unflushed_ = false;  // written since the system was last handed it
};

// The venue's outbound sequencer: every engine's events, read in turn, passed on to the gateways and the feeds with the
// venue's matches numbered once in the order passed on; the moments the venue's own messages are published at held so
// they come out as one engine would say them; one Book End for the venue; a supervisor's Break Trade asked of the
// engine that made the match. tell(bytes, length) is everything passed on; broke(engine, bytes, length) an Engine
// Break Trade for the engine of that place, counted from 1.
template <typename Tell, typename Broke>
class Outbound {
public:
    Outbound(Tell tell, Broke broke) : tell_(std::move(tell)), broke_(std::move(broke)) {}

    Outbound(const Outbound&)            = delete;
    Outbound& operator=(const Outbound&) = delete;

    // A message the engine of that place said, from one of its publishers: the engine itself (0) or its hot standby (1),
    // which make the same outputs from the same sequenced stream. Each publisher's are counted as it says them, and an
    // output is passed on once, from whichever publisher is primary: the other's are held past what has been passed on,
    // so a switch carries on at the next output with none lost and none twice.
    void heard(std::size_t engine, std::size_t publisher, std::string_view bytes) {
        if (engine == 0 || engine > sim::engines || publisher > 1) {
            std::printf("OUTBOUND: a message from engine %zu's publisher %zu, which the venue does not compose\n", engine, publisher);
            return;
        }
        auto& from = publishers_[engine - 1];
        const std::uint64_t number = ++from.said[publisher];
        if (number <= from.passed) return;   // passed on already, from the other
        if (publisher != from.primary) {
            from.spare.emplace_back(number, std::string(bytes));
            return;
        }
        from.passed = number;
        while (!from.spare.empty() && from.spare.front().first <= from.passed) from.spare.pop_front();
        held_[engine - 1].emplace_back(bytes);
        drain();
    }

    // An operator's switch of an engine's standby in: from the next output of that engine not passed on, the other
    // publisher's are passed on - those it holds first, in order, then each it says.
    void switch_over(std::size_t engine) {
        if (engine == 0 || engine > sim::engines) {
            std::printf("OUTBOUND SWITCH REFUSED: engine %zu, which the venue does not compose\n", engine);
            return;
        }
        auto& from = publishers_[engine - 1];
        from.primary = 1 - from.primary;
        const std::uint64_t at = from.passed;
        for (auto& [number, frame] : from.spare) {
            if (number != from.passed + 1) break;
            from.passed = number;
            held_[engine - 1].push_back(std::move(frame));
        }
        from.spare.clear();
        std::printf("OUTBOUND SWITCHED: engine %zu passed on from its %s, from output %llu (%llu held were passed on)\n", engine,
                    from.primary == 0 ? "engine" : "standby", static_cast<unsigned long long>(at + 1), static_cast<unsigned long long>(from.passed - at));
        drain();
    }

    // Each engine's outputs as its publishers said them and as passed on, said as the venue stops.
    void followed() const {
        for (std::size_t at = 0; at < publishers_.size(); ++at) {
            const auto& from = publishers_[at];
            std::printf("OUTBOUND FOLLOWED: engine %zu passed on %llu outputs, from its %s; the engine said %llu, its standby %llu\n", at + 1,
                        static_cast<unsigned long long>(from.passed), from.primary == 0 ? "engine" : "standby",
                        static_cast<unsigned long long>(from.said[0]), static_cast<unsigned long long>(from.said[1]));
        }
    }

    // A served venue's outbound sequencer: keeps the order it passes on in, in the journal at `path`, and carries on the
    // day one already there holds - its engines' events, made again from their sequencers' journals, passed on in the
    // order kept, so each is told under the number it was told under before and each match keeps the venue's number.
    void keep(const std::string& path) {
        passes_.emplace(path);
        if (passes_->held() > 0) std::printf("OUTBOUND carrying the day in %s on: %zu passes\n", passes_->path().c_str(), passes_->held());
    }

    // The order this pass of its loop passed on in handed to the system, then what it passed on told: nothing is told
    // whose place its journal does not hold, so one killed at any moment and started again tells the day in one order.
    void release() {
        if (!passes_) return;
        passes_->flush();
        unsaid_.say([this](std::size_t to, const char* bytes, std::size_t length) {
            if (to == 0) tell_(bytes, length);
            else         broke_(to, bytes, length);
        });
    }

    // The outbound stream's number: each message told the gateways and the feeds is numbered one past the last.
    std::uint64_t number() const { return told_; }

private:
    // A message for the gateways and the feeds, or for the sequencer of the engine at a place: held until the order it
    // was passed on in is kept (release), or said at once where it keeps none.
    void tell(const char* bytes, std::size_t length) {
        if (passes_) unsaid_.hold(0, bytes, length);
        else         tell_(bytes, length);
    }
    void ask(std::size_t engine, const char* bytes, std::size_t length) {
        if (passes_) unsaid_.hold(engine, bytes, length);
        else         broke_(engine, bytes, length);
    }

    // The next pass the journal holds made again, once its engine has said it again: false until it has.
    bool again() {
        const std::size_t engine = passes_->engine(again_);
        if (engine == 0 || engine > sim::engines) throw std::runtime_error("the outbound journal names an engine the venue does not compose");
        if (held_[engine - 1].empty()) return false;
        pass(engine, std::move(held_[engine - 1].front()));
        held_[engine - 1].pop_front();
        if (++again_ == passes_->held()) std::printf("OUTBOUND carried the day on: %zu passes made again, %llu told\n", again_, (unsigned long long)told_);
        return true;
    }

public:
    // A supervisor's Break Trade, which names the venue's number of a match: the engine that made it is asked to break
    // it by its own number, through its own sequencer. A number the venue never gave is refused, loudly.
    // An operator's Switch Over, on the same link, is acted on in the order it is read.
    // A Withdraw Orders, on the same link, is asked of every engine as it is.
    // An operator's adjustment of the schedule or change of phase, on the same link, is handed to every engine's sequencer, whose schedule it is.
    void asked(std::string_view bytes) {
        if (const auto engine = sim::switched(bytes)) { switch_over(*engine); return; }
        if (bytes.size() >= 3 && (bytes[2] == IpcType::WithdrawOrders || bytes[2] == IpcType::AdjustSchedule || bytes[2] == IpcType::MakeChange)) {
            for (std::size_t engine = 1; engine <= sim::engines; ++engine) ask(engine, bytes.data(), bytes.size());
            return;
        }
        if (bytes.size() < 3 + sizeof(ipc_ns::break_trade_message) || bytes[2] != IpcType::BreakTrade) return;
        const auto* m = ipc_ns::break_trade_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(bytes.data()) + 3));
        const std::uint64_t match = static_cast<std::uint64_t>(m->execution_id.get().value());
        const auto found = made_.find(match);
        if (found == made_.end()) {
            std::printf("BREAK REFUSED: match %llu is none the venue numbered\n", static_cast<unsigned long long>(match));
            return;
        }
        ipc_ns::engine_break_trade_message asking{};
        asking.timestamp.set(send_time_nanos());
        asking.execution_id.set(found->second.second);
        asking.break_reason.set(m->break_reason.get().value());
        auto to = [this, engine = found->second.first](const char* b, std::size_t n) { ask(engine, b, n); };
        detail_ipc::emit_framed(to, IpcType::EngineBreakTrade, asking);
    }

    // How many messages it has passed on, how many it told the gateways and the feeds - one Book End for every engine's -
    // and how many it holds.
    std::uint64_t passed() const { return passed_; }
    std::uint64_t told() const { return told_; }
    std::size_t held() const {
        std::size_t count = 0;
        for (const auto& each : held_) count += each.size();
        return count;
    }

    // As the venue stops: an engine still held waited for a moment the others never announced, which every
    // instrument's day does - said loudly, as it is no day the venue should have.
    void report() const {
        for (std::size_t at = 0; at < held_.size(); ++at) {
            if (!held_[at].empty()) std::printf("OUTBOUND HELD: engine %zu still holds %zu message(s), waiting at a moment the venue's others never announced\n", at + 1, held_[at].size());
        }
        followed();
        if (passes_ && again_ < passes_->held()) std::printf("OUTBOUND NOT CARRIED ON: %zu of the %zu passes its journal holds made again\n", again_, passes_->held());
        if (!listed_) std::printf("OUTBOUND HELD: the venue's moments waited for every instrument it lists, and the engines did not say them all\n");
        if (crossing_ != 0) std::printf("OUTBOUND HELD: engine %zu's cross was still being passed whole, its Cross Completed never said\n", crossing_);
    }

private:
    // Every engine's held messages passed on, each as far as it may go, until none moves.
    // Carrying on a kept day, in the order it kept, until every pass it kept is made again.
    void drain() {
        for (bool moved = true; moved;) {
            moved = false;
            if (passes_ && again_ < passes_->held()) {
                moved = again();
                continue;
            }
            for (std::size_t at = 0; at < held_.size(); ++at) {
                while (!held_[at].empty() && may_go(at, held_[at].front())) {
                    pass(at + 1, std::move(held_[at].front()));
                    held_[at].pop_front();
                    moved = true;
                }
            }
        }
    }

    // The moments a frame announces, each with the listed instrument it announces it for.
    std::vector<std::pair<std::size_t, std::size_t>> moments(const std::string& frame) const {
        std::vector<std::pair<std::size_t, std::size_t>> said;
        if (frame.size() < 3) return said;
        if (frame[2] == IpcType::PhaseAnnounced && frame.size() >= 3 + sizeof(ipc_ns::phase_announced_message)) {
            const auto& m = *ipc_ns::phase_announced_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (static_cast<char>(m.announcement.get().value()) != 'O' && static_cast<char>(m.announcement.get().value()) != 'C' && (static_cast<char>(m.announcement.get().value()) == 'O' || static_cast<char>(m.announcement.get().value()) == 'S' || static_cast<char>(m.announcement.get().value()) == 'Q' || static_cast<char>(m.announcement.get().value()) == 'M' || static_cast<char>(m.announcement.get().value()) == 'E' || static_cast<char>(m.announcement.get().value()) == 'C')) said.push_back({ 0, sim::venue_at(m.symbol.get_trimmed().value()) });   // First
        }
        if (frame[2] == IpcType::PhaseAnnounced && frame.size() >= 3 + sizeof(ipc_ns::phase_announced_message)) {
            const auto& m = *ipc_ns::phase_announced_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (static_cast<char>(m.announcement.get().value()) == 'O') said.push_back({ 1, sim::venue_at(m.symbol.get_trimmed().value()) });   // First
        }
        if (frame[2] == IpcType::PhaseAnnounced && frame.size() >= 3 + sizeof(ipc_ns::phase_announced_message)) {
            const auto& m = *ipc_ns::phase_announced_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (static_cast<char>(m.announcement.get().value()) == 'C') said.push_back({ 2, sim::venue_at(m.symbol.get_trimmed().value()) });   // Last
        }
        if (frame[2] == IpcType::PhaseAnnounced && frame.size() >= 3 + sizeof(ipc_ns::phase_announced_message)) {
            const auto& m = *ipc_ns::phase_announced_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (m.reason.get_trimmed().value() == std::string_view{"MWC1"}) said.push_back({ 3, sim::venue_at(m.symbol.get_trimmed().value()) });   // First
        }
        if (frame[2] == IpcType::PhaseAnnounced && frame.size() >= 3 + sizeof(ipc_ns::phase_announced_message)) {
            const auto& m = *ipc_ns::phase_announced_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (m.reason.get_trimmed().value() == std::string_view{"MWC2"}) said.push_back({ 4, sim::venue_at(m.symbol.get_trimmed().value()) });   // First
        }
        if (frame[2] == IpcType::PhaseAnnounced && frame.size() >= 3 + sizeof(ipc_ns::phase_announced_message)) {
            const auto& m = *ipc_ns::phase_announced_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (m.reason.get_trimmed().value() == std::string_view{"MWC3"}) said.push_back({ 5, sim::venue_at(m.symbol.get_trimmed().value()) });   // First
        }
        if (frame[2] == IpcType::PhaseAnnounced && frame.size() >= 3 + sizeof(ipc_ns::phase_announced_message)) {
            const auto& m = *ipc_ns::phase_announced_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (static_cast<char>(m.announcement.get().value()) == 'S') said.push_back({ 6, sim::venue_at(m.symbol.get_trimmed().value()) });   // Last
        }
        return said;
    }

    // May a frame of the engine at that place go on: a First moment announced for an instrument once the venue's first
    // instrument has announced it as often; a Last moment for the venue's last instrument once every other has announced
    // it more often; and nothing of an engine that has answered a Book Request until every engine has, so the
    // venue's book is said as of one point in what goes on.
    // No moment goes at all until the engines have said every instrument the store lists, so a feed's
    // start of the day, sent at the first, lists every one.
    bool may_go(std::size_t engine, const std::string& frame) const {
        if (!ends_[engine].empty()) return false;
        if (crossing_ != 0 && crossing_ != engine + 1) return false;   // another engine's cross is being passed whole
        for (const auto& [moment, instrument] : moments(frame)) {
            if (!listed_) return false;   // not before every instrument the venue lists is told
            if (instrument >= sim::venue_instruments) continue;
            const auto& count = announced_[moment];
            if (first_[moment]) {
                if (instrument != 0 && count[instrument] >= count[0]) return false;
            } else if (instrument == sim::venue_instruments - 1) {
                for (std::size_t other = 0; other + 1 < sim::venue_instruments; ++other) {
                    if (count[other] <= count[instrument]) return false;
                }
            }
        }
        return true;
    }

    // A frame passed on: its moments counted, its matches renumbered, a Book End held for the venue's.
    void pass(std::size_t engine, std::string frame) {
        for (const auto& [moment, instrument] : moments(frame)) {
            if (instrument < sim::venue_instruments) ++announced_[moment][instrument];
        }
        ++passed_;
        if (passes_ && again_ >= passes_->held()) passes_->write(engine);   // a pass the journal does not hold yet
        crossed(engine, frame);
        if (!listed_ && frame.size() >= 3 + sizeof(ipc_ns::instrument_message) && frame[2] == IpcType::Instrument) {
            listing_ = static_cast<std::size_t>(ipc_ns::instrument_message::parse(reinterpret_cast<std::byte*>(frame.data()) + 3)->listed.get().value());
            listed_ = ++heard_ >= listing_;   // every engine hears every instrument and says on its own: together, each once
        }
        if (frame.size() >= 3 + sizeof(ipc_ns::book_end_message) && frame[2] == IpcType::BookEnd) { ended(engine, std::move(frame)); return; }
        renumber(engine, frame);
        ++told_;
        tell(frame.data(), frame.size());
    }

    // The venue's number of a match an engine numbered: the next the first time, the same each time after.
    std::uint64_t venue(std::size_t engine, std::string instrument, std::uint64_t local) {
        auto [found, made] = numbered_.try_emplace(std::tuple{ engine, std::move(instrument), local }, 0);
        if (made) {
            found->second = ++matched_;
            made_[matched_] = { engine, local };
        }
        return found->second;
    }

    // Each field of a frame numbering a match, set to the venue's number.
    void renumber(std::size_t engine, std::string& frame) {
        if (frame.size() < 3) return;
        switch (frame[2]) {
            case IpcType::Trade: {
                if (frame.size() < 3 + sizeof(ipc_ns::trade_message)) return;
                auto* m = ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(frame.data()) + 3);
                const std::uint64_t local = static_cast<std::uint64_t>(m->execution_id.get().value());
                if (local != 0) { m->execution_id.set(static_cast<std::remove_cvref_t<decltype(m->execution_id.get().value())>>(venue(engine, std::string(m->symbol.get_trimmed().value()), local))); }
                const std::uint64_t aggressor = static_cast<std::uint64_t>(m->aggressor_execution_id.get().value());
                if (aggressor != 0) { m->aggressor_execution_id.set(static_cast<std::remove_cvref_t<decltype(m->aggressor_execution_id.get().value())>>(venue(engine, std::string(m->symbol.get_trimmed().value()), aggressor))); }
                return;
            }
            case IpcType::CrossCompleted: {
                if (frame.size() < 3 + sizeof(ipc_ns::cross_completed_message)) return;
                auto* m = ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(frame.data()) + 3);
                const std::uint64_t local = static_cast<std::uint64_t>(m->execution_id.get().value());
                if (local != 0) { m->execution_id.set(static_cast<std::remove_cvref_t<decltype(m->execution_id.get().value())>>(venue(engine, std::string(m->symbol.get_trimmed().value()), local))); }
                return;
            }
            case IpcType::TradeBroken: {
                if (frame.size() < 3 + sizeof(ipc_ns::trade_broken_message)) return;
                auto* m = ipc_ns::trade_broken_message::parse(reinterpret_cast<std::byte*>(frame.data()) + 3);
                const std::uint64_t local = static_cast<std::uint64_t>(m->execution_id.get().value());
                if (local != 0) { m->execution_id.set(static_cast<std::remove_cvref_t<decltype(m->execution_id.get().value())>>(venue(engine, std::string(m->symbol.get_trimmed().value()), local))); }
                const std::uint64_t aggressor = static_cast<std::uint64_t>(m->aggressor_execution_id.get().value());
                if (aggressor != 0) { m->aggressor_execution_id.set(static_cast<std::remove_cvref_t<decltype(m->aggressor_execution_id.get().value())>>(venue(engine, std::string(m->symbol.get_trimmed().value()), aggressor))); }
                return;
            }
            default:
                return;
        }
    }

    // A Book End, held: once every engine has answered the request, one Book End goes on, counting every engine's
    // orders and naming the request as the first declared engine's names it - each engine numbers the request by its
    // own sequencer, and the first's is the one the venue's book is said as of.
    void ended(std::size_t engine, std::string frame) {
        ends_[engine - 1].push_back(std::move(frame));
        for (const auto& each : ends_) {
            if (each.empty()) return;
        }
        std::string first = std::move(ends_[0].front());
        std::uint64_t orders = 0;
        for (auto& each : ends_) {
            const auto* m = ipc_ns::book_end_message::parse(reinterpret_cast<std::byte*>(each.front().data()) + 3);
            orders += static_cast<std::uint64_t>(m->book_orders.get().value());
            each.pop_front();
        }
        auto* folded = ipc_ns::book_end_message::parse(reinterpret_cast<std::byte*>(first.data()) + 3);
        folded->book_orders.set(static_cast<std::remove_cvref_t<decltype(folded->book_orders.get().value())>>(orders));
        ++told_;
        tell(first.data(), first.size());
    }

    // A security's cross passed on whole, as the venue prints it: from an engine's first fill of an uncross, that engine's
    // frames alone go on until its Cross Completed for the instrument, every other engine's held in order meanwhile. An
    // uncross is one step of its engine, so nothing of the engine's but the uncross falls inside it; a cross of no shares
    // is its Cross Completed alone, and holds nothing.
    void crossed(std::size_t engine, const std::string& frame) {
        if (crossing_ == 0 && frame.size() >= 3 + sizeof(ipc_ns::trade_message) && frame[2] == IpcType::Trade) {
            const auto* m = ipc_ns::trade_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (uncrossing(static_cast<char>(m->auction.get().value()))) {
                crossing_ = engine;
                crossing_instrument_ = std::string(m->symbol.get_trimmed().value());
            }
        } else if (crossing_ == engine && frame.size() >= 3 + sizeof(ipc_ns::cross_completed_message) && frame[2] == IpcType::CrossCompleted) {
            const auto* m = ipc_ns::cross_completed_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(frame.data()) + 3));
            if (std::string(m->symbol.get_trimmed().value()) == crossing_instrument_) crossing_ = 0;
        }
    }

    // Is a Trade's Auction code a fill of an uncross: one of the crosses an uncross ends, or an imbalance-only order's offset in one.
    static bool uncrossing(char auction) {
        return auction == 'O' || auction == 'I' || auction == 'R' || auction == 'C' || auction == 'M' || auction == 'L';
    }

    Tell  tell_;
    Broke broke_;
    std::array<std::deque<std::string>, sim::engines> held_;   // each engine's messages not yet passed on, in its order
    // An engine's publishers: which is primary, how many outputs each has said, how many were passed on, and the outputs
    // the other has said past that, numbered.
    struct Publishers {
        std::size_t primary = 0;
        std::array<std::uint64_t, 2> said{};
        std::uint64_t passed = 0;
        std::deque<std::pair<std::uint64_t, std::string>> spare;
    };
    std::array<Publishers, sim::engines> publishers_;
    std::uint64_t passed_  = 0;   // the messages passed on
    std::optional<Passes> passes_;   // where a served venue keeps the order it passes on in
    sim::restart::Unsaid unsaid_;   // what this pass of its loop passed on, until that order is with the system
    std::size_t   again_ = 0;      // the passes its journal held made again
    std::uint64_t told_    = 0;   // the messages told the gateways and the feeds
    std::uint64_t matched_ = 0;   // the venue's last number of a match
    std::map<std::tuple<std::size_t, std::string, std::uint64_t>, std::uint64_t> numbered_;   // (engine, instrument, its number) -> the venue's
    std::map<std::uint64_t, std::pair<std::size_t, std::uint64_t>> made_;   // the venue's number -> (engine, its number)
    static constexpr std::array<bool, 7> first_{ true, true, false, true, true, true, false };   // each moment: the first instrument's, or the last's
    std::array<std::array<std::uint64_t, sim::venue_instruments>, 7> announced_{};   // each moment, how often each listed instrument has announced it
    std::array<std::deque<std::string>, sim::engines> ends_;   // each engine's Book Ends, until every engine has answered
    std::size_t crossing_ = 0;   // the engine whose cross is being passed whole, counted from 1; 0 for none
    std::string crossing_instrument_{};   // and the instrument it crosses
    std::size_t listing_ = 0;   // the instruments the store lists, as its Instrument Messages say; 0 until one has
    std::size_t heard_   = 0;   // the Instrument Messages passed on, of every engine
    bool listed_ = false;   // as many passed on as the store lists
};

}