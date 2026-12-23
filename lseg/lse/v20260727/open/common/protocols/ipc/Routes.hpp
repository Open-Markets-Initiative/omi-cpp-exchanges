#pragma once

// What each route of London Stock Exchange Open carries: the messages its own Ipc defines, and no others.
// A component frames what it says once, in the Ipc whose types the routes share, and writes it
// to each link through that link's route.

#include "internal/matchingengine-ipc/v2026/structs/HeartbeatMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ClockMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderbookPriceMessage.hpp"
#include "internal/open-inboundsequencermatchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/open-inboundsequencermatchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/open-inboundsequencermatchingengine-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/open-inboundsequencermatchingengine-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/open-inboundsequencermatchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/open-inboundsequencermatchingengine-ipc/v2026/structs/ClockMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/open-matchingenginegtpfeed-ipc/v2026/structs/OrderbookPriceMessage.hpp"
#include "internal/open-matchingengineordercache-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/open-matchingengineordercache-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/open-matchingengineordercache-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/open-matchingengineordercache-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/open-matchingengineordercache-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/open-matchingengineordercache-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/open-matchingengineordercache-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/open-ordercacheinboundsequencer-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/open-ordercacheinboundsequencer-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/open-ordercacheinboundsequencer-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/open-tradingdayinboundsequencer-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/open-tradingdayinboundsequencer-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/open-tradingdayinboundsequencer-ipc/v2026/structs/ClockMessage.hpp"
#include "run/Components.hpp"

#include <cstddef>

namespace sim {
namespace routes {

// Lseg.Lse.Open.v20260727.InboundSequencerMatchingEngine.Ipc.v2026
struct inbound_sequencer_matching_engine {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'R':   // Order Rested Message
        case 'X':   // Order Canceled Message
        case 'T':   // Trade Message
        case 'J':   // Order Refused Message
        case 'S':   // Phase Announced Message
        case 'U':   // Cross Completed Message
        case 'I':   // Imbalance Indicated Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'W':   // Order Replaced Message
        case 'K':   // Cancel Refused Message
        case 'B':   // Orderbook Price Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::lseg::lse::open::v20260727::inboundsequencermatchingengine::ipc::v2026::new_order_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::new_order_message));
static_assert(sizeof(::lseg::lse::open::v20260727::inboundsequencermatchingengine::ipc::v2026::cancel_order_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::cancel_order_message));
static_assert(sizeof(::lseg::lse::open::v20260727::inboundsequencermatchingengine::ipc::v2026::phase_request_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::phase_request_message));
static_assert(sizeof(::lseg::lse::open::v20260727::inboundsequencermatchingengine::ipc::v2026::imbalance_request_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::imbalance_request_message));
static_assert(sizeof(::lseg::lse::open::v20260727::inboundsequencermatchingengine::ipc::v2026::replace_order_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::replace_order_message));
static_assert(sizeof(::lseg::lse::open::v20260727::inboundsequencermatchingengine::ipc::v2026::clock_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::clock_message));

// Lseg.Lse.Open.v20260727.MatchingEngineGtpFeed.Ipc.v2026
struct matching_engine_gtp_feed {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'J':   // Order Refused Message
        case 'P':   // Phase Request Message
        case 'Q':   // Imbalance Request Message
        case 'A':   // Order Accepted Message
        case 'M':   // Replace Order Message
        case 'K':   // Cancel Refused Message
        case 'L':   // Clock Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::order_rested_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_rested_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::order_canceled_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::trade_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::phase_announced_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::phase_announced_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::cross_completed_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::cross_completed_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::imbalance_indicated_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::imbalance_indicated_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::order_eliminated_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::order_replaced_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_replaced_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingenginegtpfeed::ipc::v2026::orderbook_price_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::orderbook_price_message));

// Lseg.Lse.Open.v20260727.MatchingEngineOrderCache.Ipc.v2026
struct matching_engine_order_cache {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'R':   // Order Rested Message
        case 'S':   // Phase Announced Message
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'M':   // Replace Order Message
        case 'L':   // Clock Message
        case 'B':   // Orderbook Price Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026::order_canceled_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026::trade_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026::order_refused_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_refused_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026::order_eliminated_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026::order_accepted_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_accepted_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026::order_replaced_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::order_replaced_message));
static_assert(sizeof(::lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026::cancel_refused_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::cancel_refused_message));

// Lseg.Lse.Open.v20260727.OrderCacheInboundSequencer.Ipc.v2026
struct order_cache_inbound_sequencer {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'R':   // Order Rested Message
        case 'X':   // Order Canceled Message
        case 'T':   // Trade Message
        case 'J':   // Order Refused Message
        case 'S':   // Phase Announced Message
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'W':   // Order Replaced Message
        case 'K':   // Cancel Refused Message
        case 'L':   // Clock Message
        case 'B':   // Orderbook Price Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::lseg::lse::open::v20260727::ordercacheinboundsequencer::ipc::v2026::new_order_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::new_order_message));
static_assert(sizeof(::lseg::lse::open::v20260727::ordercacheinboundsequencer::ipc::v2026::cancel_order_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::cancel_order_message));
static_assert(sizeof(::lseg::lse::open::v20260727::ordercacheinboundsequencer::ipc::v2026::replace_order_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::replace_order_message));

// Lseg.Lse.Open.v20260727.TradingDayInboundSequencer.Ipc.v2026
struct trading_day_inbound_sequencer {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'R':   // Order Rested Message
        case 'X':   // Order Canceled Message
        case 'T':   // Trade Message
        case 'J':   // Order Refused Message
        case 'S':   // Phase Announced Message
        case 'U':   // Cross Completed Message
        case 'I':   // Imbalance Indicated Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'M':   // Replace Order Message
        case 'W':   // Order Replaced Message
        case 'K':   // Cancel Refused Message
        case 'B':   // Orderbook Price Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::lseg::lse::open::v20260727::tradingdayinboundsequencer::ipc::v2026::phase_request_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::phase_request_message));
static_assert(sizeof(::lseg::lse::open::v20260727::tradingdayinboundsequencer::ipc::v2026::imbalance_request_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::imbalance_request_message));
static_assert(sizeof(::lseg::lse::open::v20260727::tradingdayinboundsequencer::ipc::v2026::clock_message) == sizeof(::lseg::lse::matchingengine::ipc::v2026::clock_message));

// Write a framed message to a link, where the link's route carries it; says whether it does.
template <typename Route, typename Link>
inline bool carry(Link& link, const char* data, std::size_t length) {
    if (length > 2 && !Route::carries(data[2])) return false;
    write_blocking(link, data, length);
    return true;
}

}
}
