#pragma once

#include <cstddef>
#include "../types/Token.hpp"
#include "../structs/SecInfo.hpp"
#include "../types/MarketType.hpp"
#include "../types/StBcastDestination.hpp"
#include "../types/BroadCastMessageLength.hpp"
#include "../types/BroadCastMessage.hpp"

namespace nse::nsefo::orderentry::nnf::v9_50 {

namespace nnf_orderentry = ::nse::nsefo::orderentry::nnf::v9_50;

#pragma pack(push, 1)

struct turnover_vct_messages_body {

    nnf_orderentry::token token;
    nnf_orderentry::sec_info sec_info;
    nnf_orderentry::market_type market_type;
    nnf_orderentry::st_bcast_destination st_bcast_destination;
    nnf_orderentry::broad_cast_message_length broad_cast_message_length;
    nnf_orderentry::broad_cast_message broad_cast_message;

    // parse method
    static turnover_vct_messages_body* parse(std::byte* buffer) {
        return reinterpret_cast<turnover_vct_messages_body*>(buffer);
    }

    // parse method const
    static const turnover_vct_messages_body* parse(const std::byte* buffer) {
        return reinterpret_cast<const turnover_vct_messages_body*>(buffer);
    }
};

// layout verification
static_assert(offsetof(turnover_vct_messages_body, token) == 0, "unexpected offset of turnover_vct_messages_body::token");
static_assert(offsetof(turnover_vct_messages_body, sec_info) == 4, "unexpected offset of turnover_vct_messages_body::sec_info");
static_assert(offsetof(turnover_vct_messages_body, market_type) == 34, "unexpected offset of turnover_vct_messages_body::market_type");
static_assert(offsetof(turnover_vct_messages_body, st_bcast_destination) == 36, "unexpected offset of turnover_vct_messages_body::st_bcast_destination");
static_assert(offsetof(turnover_vct_messages_body, broad_cast_message_length) == 38, "unexpected offset of turnover_vct_messages_body::broad_cast_message_length");
static_assert(offsetof(turnover_vct_messages_body, broad_cast_message) == 40, "unexpected offset of turnover_vct_messages_body::broad_cast_message");
static_assert(sizeof(turnover_vct_messages_body) == 279, "unexpected sizeof turnover_vct_messages_body");

#pragma pack(pop)
}
