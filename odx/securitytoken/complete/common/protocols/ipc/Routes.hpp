#pragma once

// What each route of Odx Security Token Complete carries: the messages its own Ipc defines, and no others.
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
#include "internal/matchingengine-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/completefixgatewayinboundsequencer-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/completefixgatewayinboundsequencer-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/completematchingenginefixgateway-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/completematchingenginefixgateway-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/completematchingenginefixgateway-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/completematchingenginefixgateway-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/completematchingenginefixgateway-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/completematchingenginefixgateway-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/completematchingengineitchfeed-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/completematchingengineitchfeed-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/completematchingengineitchfeed-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/completematchingengineitchfeed-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/completematchingengineitchfeed-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/completematchingengineitchfeed-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/completematchingengineitchfeed-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/completetradingdayinboundsequencer-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/completetradingdayinboundsequencer-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "run/Components.hpp"

#include <cstddef>

namespace sim {
namespace routes {

// Odx.OdxSecurityToken.CompleteFixGatewayInboundSequencer.Ipc.v2026
struct complete_fix_gateway_inbound_sequencer {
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
        case 'K':   // Cancel Refused Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::odx::odxsecuritytoken::completefixgatewayinboundsequencer::ipc::v2026::new_order_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::new_order_message));
static_assert(sizeof(::odx::odxsecuritytoken::completefixgatewayinboundsequencer::ipc::v2026::cancel_order_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::cancel_order_message));

// Odx.OdxSecurityToken.CompleteInboundSequencerMatchingEngine.Ipc.v2026
struct complete_inbound_sequencer_matching_engine {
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
        case 'K':   // Cancel Refused Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::odx::odxsecuritytoken::completeinboundsequencermatchingengine::ipc::v2026::new_order_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::new_order_message));
static_assert(sizeof(::odx::odxsecuritytoken::completeinboundsequencermatchingengine::ipc::v2026::cancel_order_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::cancel_order_message));
static_assert(sizeof(::odx::odxsecuritytoken::completeinboundsequencermatchingengine::ipc::v2026::phase_request_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::phase_request_message));
static_assert(sizeof(::odx::odxsecuritytoken::completeinboundsequencermatchingengine::ipc::v2026::imbalance_request_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::imbalance_request_message));

// Odx.OdxSecurityToken.CompleteMatchingEngineFixGateway.Ipc.v2026
struct complete_matching_engine_fix_gateway {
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
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::odx::odxsecuritytoken::completematchingenginefixgateway::ipc::v2026::order_canceled_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingenginefixgateway::ipc::v2026::trade_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingenginefixgateway::ipc::v2026::order_refused_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::order_refused_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingenginefixgateway::ipc::v2026::order_eliminated_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingenginefixgateway::ipc::v2026::order_accepted_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::order_accepted_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingenginefixgateway::ipc::v2026::cancel_refused_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::cancel_refused_message));

// Odx.OdxSecurityToken.CompleteMatchingEngineItchFeed.Ipc.v2026
struct complete_matching_engine_itch_feed {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'J':   // Order Refused Message
        case 'P':   // Phase Request Message
        case 'Q':   // Imbalance Request Message
        case 'A':   // Order Accepted Message
        case 'K':   // Cancel Refused Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026::order_rested_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::order_rested_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026::order_canceled_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026::trade_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026::phase_announced_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::phase_announced_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026::cross_completed_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::cross_completed_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026::imbalance_indicated_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::imbalance_indicated_message));
static_assert(sizeof(::odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026::order_eliminated_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::order_eliminated_message));

// Odx.OdxSecurityToken.CompleteTradingDayInboundSequencer.Ipc.v2026
struct complete_trading_day_inbound_sequencer {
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
        case 'K':   // Cancel Refused Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::odx::odxsecuritytoken::completetradingdayinboundsequencer::ipc::v2026::phase_request_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::phase_request_message));
static_assert(sizeof(::odx::odxsecuritytoken::completetradingdayinboundsequencer::ipc::v2026::imbalance_request_message) == sizeof(::odx::odxsecuritytoken::matchingengine::ipc::v2026::imbalance_request_message));

// Write a framed message to a link, where the link's route carries it; says whether it does.
template <typename Route, typename Link>
inline bool carry(Link& link, const char* data, std::size_t length) {
    if (length > 2 && !Route::carries(data[2])) return false;
    write_blocking(link, data, length);
    return true;
}

}
}
