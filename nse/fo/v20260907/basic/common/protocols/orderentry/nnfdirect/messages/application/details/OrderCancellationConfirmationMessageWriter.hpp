#pragma once

#include "../OrderCancellationConfirmationMessage.hpp"
#include <span>
#include <cstring>
#include <new>
#include <stdexcept>
#include <string_view>

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;

class order_cancellation_confirmation_message_group_writer;

class order_cancellation_confirmation_message_group_writer {
    std::byte* msg_start_;
    std::byte* pos_;
    std::byte* end_;

public:
    order_cancellation_confirmation_message_group_writer(std::byte* msg_start, std::byte* pos, std::byte* end)
        : msg_start_(msg_start), pos_(pos), end_(end) {}

    std::span<std::byte> cancellation_confirmation_body_and_finish(std::string_view v) {
        if (pos_ + sizeof(std::uint32_t) + v.size() > end_) throw std::runtime_error("buffer overrun writing var-data");
        *reinterpret_cast<std::uint32_t*>(pos_) = static_cast<std::uint32_t>(v.size());
        std::memcpy(pos_ + sizeof(std::uint32_t), v.data(), v.size());
        auto* next_pos = pos_ + sizeof(std::uint32_t) + v.size();
        reinterpret_cast<nnfdirect_orderentry::message_header*>(msg_start_)->message_length.set(static_cast<uint16_t>(next_pos - msg_start_));
        return { msg_start_, static_cast<size_t>(next_pos - msg_start_) };
    }
};


inline order_cancellation_confirmation_message_group_writer start_group_write(order_cancellation_confirmation_message& msg) {
    return { reinterpret_cast<std::byte*>(&msg), msg.tail, msg.tail + order_cancellation_confirmation_message::tail_capacity };
}
}
