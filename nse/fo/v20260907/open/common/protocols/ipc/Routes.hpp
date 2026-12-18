#pragma once

// What each route of Nse Futures and Options carries: the messages its own Ipc defines, and no others.
// A component frames what it says once, in the Ipc whose types the routes share, and writes it
// to each link through that link's route.

#include "internal/matchingengine-ipc/v2026.open/structs/HeartbeatMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/PhaseRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/ImbalanceRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/OrderTriggeredMessage.hpp"
#include "internal/matchingengine-ipc/v2026.open/structs/OrderPublishedMessage.hpp"
#include "internal/open-matchingenginemtbtfeed-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/open-matchingenginemtbtfeed-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/open-matchingenginemtbtfeed-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/open-matchingenginemtbtfeed-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/open-matchingenginemtbtfeed-ipc/v2026/structs/OrderPublishedMessage.hpp"
#include "internal/open-matchingenginennfgateway-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/open-matchingenginennfgateway-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/open-matchingenginennfgateway-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/open-matchingenginennfgateway-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/open-matchingenginennfgateway-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/open-matchingenginennfgateway-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/open-matchingenginennfgateway-ipc/v2026/structs/OrderTriggeredMessage.hpp"
#include "internal/open-nnfgatewaymatchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/open-nnfgatewaymatchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/open-nnfgatewaymatchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "run/Components.hpp"

#include <cstddef>

namespace sim {
namespace routes {

// NseIndia.NseFo.Open.v20260907.MatchingEngineMtbtFeed.Ipc.v2026
struct matching_engine_mtbt_feed {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'R':   // Order Rested Message
        case 'J':   // Order Refused Message
        case 'S':   // Phase Announced Message
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'A':   // Order Accepted Message
        case 'M':   // Replace Order Message
        case 'K':   // Cancel Refused Message
        case 'g':   // Order Triggered Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginemtbtfeed::ipc::v2026::order_canceled_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_canceled_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginemtbtfeed::ipc::v2026::trade_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::trade_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginemtbtfeed::ipc::v2026::order_eliminated_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_eliminated_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginemtbtfeed::ipc::v2026::order_replaced_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_replaced_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginemtbtfeed::ipc::v2026::order_published_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_published_message));

// NseIndia.NseFo.Open.v20260907.MatchingEngineNnfGateway.Ipc.v2026
struct matching_engine_nnf_gateway {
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
        case 'K':   // Cancel Refused Message
        case 'u':   // Order Published Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026::order_canceled_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_canceled_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026::trade_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::trade_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026::order_refused_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_refused_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026::order_eliminated_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_eliminated_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026::order_accepted_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_accepted_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026::order_replaced_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_replaced_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026::order_triggered_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::order_triggered_message));

// NseIndia.NseFo.Open.v20260907.NnfGatewayMatchingEngine.Ipc.v2026
struct nnf_gateway_matching_engine {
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
        case 'g':   // Order Triggered Message
        case 'u':   // Order Published Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::open::v20260907::nnfgatewaymatchingengine::ipc::v2026::new_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::new_order_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::nnfgatewaymatchingengine::ipc::v2026::cancel_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::cancel_order_message));
static_assert(sizeof(::nseindia::nsefo::open::v20260907::nnfgatewaymatchingengine::ipc::v2026::replace_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_open::replace_order_message));

// Write a framed message to a link, where the link's route carries it; says whether it does.
template <typename Route, typename Link>
inline bool carry(Link& link, const char* data, std::size_t length) {
    if (length > 2 && !Route::carries(data[2])) return false;
    write_blocking(link, data, length);
    return true;
}

}
}
