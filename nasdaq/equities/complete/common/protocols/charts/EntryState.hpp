#pragma once

#include <cstdint>

namespace sim::gateway::entry_state {

// Entry State: the states it can rest in.
enum class State : std::uint8_t {
    Open,
    Blocked,
};

// What a word it hears is answered with: nothing refused, or the refusal the chart sends.
enum class Refusal : std::uint8_t {
    None,
    Blocked,
};

// Entry State: its one instance, and what moves it. Held by the object keeping the state, which is what Param:Port names: no table is kept, so no lookup is made on any message.
class Machine {
public:
    // The state it rests in.
    [[nodiscard]] State state() const { return state_; }

    // Receive.Message.Blocks: the refusal it is answered with, None where nothing is refused.
    Refusal message_blocks() {
        switch (state_) {
        case State::Open:
            state_ = State::Blocked;
            return Refusal::None;
        default:
            break;
        }
        return Refusal::None;
    }

    // Receive.Message.Unblocks: the refusal it is answered with, None where nothing is refused.
    Refusal message_unblocks() {
        switch (state_) {
        case State::Blocked:
            state_ = State::Open;
            return Refusal::None;
        default:
            break;
        }
        return Refusal::None;
    }

    // Receive.Message.Enter: the refusal it is answered with, None where nothing is refused.
    Refusal message_enter() {
        switch (state_) {
        case State::Blocked:
            return Refusal::Blocked;
        default:
            break;
        }
        return Refusal::None;
    }

private:
    State state_ = State::Open;
};

}  // namespace sim::gateway::entry_state
