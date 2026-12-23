#pragma once

#include <compare>
#include <cstddef>
#include <cstdint>
#include <map>
#include <type_traits>
#include <utility>

#include "internal/matchingengine-ipc/v2026.session/structs/MarketStateDecisionMessage.hpp"

namespace sim::engine::orderbookhalts {

namespace protocol = ::nseindia::nsefo::matchingengine::ipc::v2026_session;

// Orderbook Halts: the states an instance can rest in.
enum class State : std::uint8_t {
    Trading,
    Halted,
    Lifted,
};

// What tells one instance from another: Param:Orderbook.
struct Key {
    std::uint64_t orderbook{};

    auto operator<=>(const Key&) const = default;
};

// Every instance of Orderbook Halts the messages have started and not yet ended, by its key.
class Instances {
public:
    // One instance: the state it rests in, and what it keeps.
    struct Instance {
        State state = State::Trading;
        std::uint64_t halts = 0;
        std::uint64_t lifts = 0;
    };

    // The instance a key holds, where it holds one.
    [[nodiscard]] const Instance* find(const Key& key) const {
        const auto found = instances_.find(key);
        return found == instances_.end() ? nullptr : &found->second;
    }

    // How many instances are held.
    [[nodiscard]] std::size_t size() const { return instances_.size(); }

    // Receive.Ipc.MarketStateDecision: answered, or not.
    bool on(const protocol::market_state_decision_message& message, std::uint64_t orderbook) {
        const Key key{orderbook};
        const auto found = instances_.find(key);
        Instance started{};
        Instance& instance = found == instances_.end() ? started : found->second;
        bool answered = false;
        bool ended = false;

        switch (instance.state) {
        case State::Trading:
            if (message.market_action.get().value() == static_cast<std::remove_cvref_t<decltype(message.market_action.get().value())>>('H')) {
                instance.halts = 1;
                instance.state = State::Halted;
                answered = true;
                break;
            }
            break;
        case State::Halted:
            if (message.market_action.get().value() == static_cast<std::remove_cvref_t<decltype(message.market_action.get().value())>>('H')) {
                instance.halts = instance.halts + 1;
                answered = true;
                break;
            }
            if (message.market_action.get().value() == static_cast<std::remove_cvref_t<decltype(message.market_action.get().value())>>('L') && instance.halts > instance.lifts + 1) {
                instance.lifts = instance.lifts + 1;
                answered = true;
                break;
            }
            if (message.market_action.get().value() == static_cast<std::remove_cvref_t<decltype(message.market_action.get().value())>>('L')) {
                instance.state = State::Lifted;
                ended = true;
                answered = true;
                break;
            }
            break;
        default:
            break;
        }

        if (!answered) return false;
        if (ended) {
            if (found != instances_.end()) instances_.erase(found);
        } else if (found == instances_.end()) {
            instances_.emplace(key, started);
        }
        return true;
    }

private:
    std::map<Key, Instance> instances_;
};

}
