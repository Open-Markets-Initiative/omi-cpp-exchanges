#pragma once

#include "protocols/ipc/IpcBus.hpp"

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

namespace sim::components {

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

    // A message the engine of that place said: passed on, or held behind what that engine has held.
    void heard(std::size_t engine, std::string_view bytes) {
        if (engine == 0 || engine > sim::engines) {
            std::printf("OUTBOUND: a message from engine %zu, which the venue does not compose\n", engine);
            return;
        }
        held_[engine - 1].emplace_back(bytes);
        drain();
    }

    // A supervisor's Break Trade, which names the venue's number of a match: the engine that made it is asked to break
    // it by its own number, through its own sequencer. A number the venue never gave is refused, loudly.
    void asked(std::string_view bytes) {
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
        auto to = [this, engine = found->second.first](const char* b, std::size_t n) { broke_(engine, b, n); };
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
        if (crossing_ != 0) std::printf("OUTBOUND HELD: engine %zu's cross was still being passed whole, its Cross Completed never said\n", crossing_);
    }

private:
    // Every engine's held messages passed on, each as far as it may go, until none moves.
    void drain() {
        for (bool moved = true; moved;) {
            moved = false;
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
    bool may_go(std::size_t engine, const std::string& frame) const {
        if (!ends_[engine].empty()) return false;
        if (crossing_ != 0 && crossing_ != engine + 1) return false;   // another engine's cross is being passed whole
        for (const auto& [moment, instrument] : moments(frame)) {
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
        crossed(engine, frame);
        if (frame.size() >= 3 + sizeof(ipc_ns::book_end_message) && frame[2] == IpcType::BookEnd) { ended(engine, std::move(frame)); return; }
        renumber(engine, frame);
        ++told_;
        tell_(frame.data(), frame.size());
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
        tell_(first.data(), first.size());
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
        return auction == 'O' || auction == 'I' || auction == 'C' || auction == 'M' || auction == 'L';
    }

    Tell  tell_;
    Broke broke_;
    std::array<std::deque<std::string>, sim::engines> held_;   // each engine's messages not yet passed on, in its order
    std::uint64_t passed_  = 0;   // the messages passed on
    std::uint64_t told_    = 0;   // the messages told the gateways and the feeds
    std::uint64_t matched_ = 0;   // the venue's last number of a match
    std::map<std::tuple<std::size_t, std::string, std::uint64_t>, std::uint64_t> numbered_;   // (engine, instrument, its number) -> the venue's
    std::map<std::uint64_t, std::pair<std::size_t, std::uint64_t>> made_;   // the venue's number -> (engine, its number)
    static constexpr std::array<bool, 7> first_{ true, true, false, true, true, true, false };   // each moment: the first instrument's, or the last's
    std::array<std::array<std::uint64_t, sim::venue_instruments>, 7> announced_{};   // each moment, how often each listed instrument has announced it
    std::array<std::deque<std::string>, sim::engines> ends_;   // each engine's Book Ends, until every engine has answered
    std::size_t crossing_ = 0;   // the engine whose cross is being passed whole, counted from 1; 0 for none
    std::string crossing_instrument_{};   // and the instrument it crosses
};

}