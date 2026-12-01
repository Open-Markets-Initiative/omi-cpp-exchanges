#pragma once

#include <cstddef>
#include "../types/Refseqnum.hpp"
#include "../types/Refmsgtype.hpp"
#include "../types/Businessrejectreason.hpp"
#include "../types/Text.hpp"

namespace iex::iexequities::orderentry::fix::v2_91 {

namespace fix_orderentry = ::iex::iexequities::orderentry::fix::v2_91;

#pragma pack(push, 1)

struct businessmessagereject {

    fix_orderentry::refseqnum refseqnum;
    fix_orderentry::refmsgtype refmsgtype;
    fix_orderentry::businessrejectreason businessrejectreason;
    fix_orderentry::text text;

    // parse method
    static businessmessagereject* parse(std::byte* buffer) {
        return reinterpret_cast<businessmessagereject*>(buffer);
    }

    // parse method const
    static const businessmessagereject* parse(const std::byte* buffer) {
        return reinterpret_cast<const businessmessagereject*>(buffer);
    }
};

// layout verification
static_assert(offsetof(businessmessagereject, refseqnum) == 0, "unexpected offset of businessmessagereject::refseqnum");
static_assert(offsetof(businessmessagereject, refmsgtype) == 4, "unexpected offset of businessmessagereject::refmsgtype");
static_assert(offsetof(businessmessagereject, businessrejectreason) == 260, "unexpected offset of businessmessagereject::businessrejectreason");
static_assert(offsetof(businessmessagereject, text) == 264, "unexpected offset of businessmessagereject::text");
static_assert(sizeof(businessmessagereject) == 520, "unexpected sizeof businessmessagereject");

#pragma pack(pop)
}
