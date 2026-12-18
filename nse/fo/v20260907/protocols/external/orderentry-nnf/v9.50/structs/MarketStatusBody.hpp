#pragma once

#include <cstddef>
#include "../types/Token.hpp"
#include "../structs/SecInfo.hpp"
#include "../types/MarketType.hpp"
#include "../types/StBcastDestination.hpp"
#include "../types/BroadCastMessageLength.hpp"
#include "../types/BroadCastMessage.hpp"

namespace nseindia::nsefo::orderentry::nnf::v9_50 {

namespace nnf_orderentry = ::nseindia::nsefo::orderentry::nnf::v9_50;

#pragma pack(push, 1)

struct market_status_body {

    nnf_orderentry::token token;
    nnf_orderentry::sec_info sec_info;
    nnf_orderentry::market_type market_type;
    nnf_orderentry::st_bcast_destination st_bcast_destination;
    nnf_orderentry::broad_cast_message_length broad_cast_message_length;
    nnf_orderentry::broad_cast_message broad_cast_message;

    // parse method
    static market_status_body* parse(std::byte* buffer) {
        return reinterpret_cast<market_status_body*>(buffer);
    }

    // parse method const
    static const market_status_body* parse(const std::byte* buffer) {
        return reinterpret_cast<const market_status_body*>(buffer);
    }
};

// layout verification
static_assert(offsetof(market_status_body, token) == 0, "unexpected offset of market_status_body::token");
static_assert(offsetof(market_status_body, sec_info) == 4, "unexpected offset of market_status_body::sec_info");
static_assert(offsetof(market_status_body, market_type) == 34, "unexpected offset of market_status_body::market_type");
static_assert(offsetof(market_status_body, st_bcast_destination) == 36, "unexpected offset of market_status_body::st_bcast_destination");
static_assert(offsetof(market_status_body, broad_cast_message_length) == 38, "unexpected offset of market_status_body::broad_cast_message_length");
static_assert(offsetof(market_status_body, broad_cast_message) == 40, "unexpected offset of market_status_body::broad_cast_message");
static_assert(sizeof(market_status_body) == 279, "unexpected sizeof market_status_body");

#pragma pack(pop)
}
