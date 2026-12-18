#pragma once

#include "../UpdateLocalDatabaseDataMessage.hpp"
#include <span>
#include <cstring>
#include <new>
#include <stdexcept>
#include <string_view>

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

class update_local_database_data_message_group_writer;

class update_local_database_data_message_group_writer {
    std::byte* msg_start_;
    std::byte* pos_;
    std::byte* end_;

public:
    update_local_database_data_message_group_writer(std::byte* msg_start, std::byte* pos, std::byte* end)
        : msg_start_(msg_start), pos_(pos), end_(end) {}

    std::span<std::byte> local_database_data_and_finish(std::string_view v) {
        if (pos_ + v.size() > end_) throw std::runtime_error("buffer overrun writing external-length var-data");
        std::memcpy(pos_, v.data(), v.size());
        auto* next_pos = pos_ + v.size();
        reinterpret_cast<nnfdirect_orderentry::message_header*>(msg_start_)->message_length.set(static_cast<uint16_t>(next_pos - msg_start_));
        return { msg_start_, static_cast<size_t>(next_pos - msg_start_) };
    }
};


inline update_local_database_data_message_group_writer start_group_write(update_local_database_data_message& msg) {
    return { reinterpret_cast<std::byte*>(&msg), msg.tail, msg.tail + update_local_database_data_message::tail_capacity };
}
}
