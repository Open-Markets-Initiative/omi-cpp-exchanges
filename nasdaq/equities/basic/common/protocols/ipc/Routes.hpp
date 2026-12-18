#pragma once

// What each route of Nasdaq Stock Market Basic carries: the messages its own Ipc defines, and no others.
// A component frames what it says once, in the Ipc whose types the routes share, and writes it
// to each link through that link's route.

#include "protocols/ipc/structs/NewOrderMessage.hpp"
#include "protocols/ipc/structs/CancelOrderMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderRefusedMessage.hpp"
#include "protocols/ipc/structs/PhaseAnnouncedMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/OrderAcceptedMessage.hpp"
#include "protocols/ipc/structs/ReplaceOrderMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include "internal/basicinboundsequencermatchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/basicinboundsequencermatchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/basicinboundsequencermatchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/basicmatchingengineouchgateway-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/basicmatchingengineouchgateway-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/basicmatchingengineouchgateway-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/basicmatchingengineouchgateway-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/basicmatchingengineouchgateway-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/basicmatchingengineouchgateway-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/basicmatchingenginetotalviewfeed-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/basicmatchingenginetotalviewfeed-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/basicmatchingenginetotalviewfeed-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/basicmatchingenginetotalviewfeed-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/basicouchgatewayinboundsequencer-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/basicouchgatewayinboundsequencer-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/basicouchgatewayinboundsequencer-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "run/Components.hpp"

#include <cstddef>

namespace sim {
namespace routes {

// Nasdaq.NsmEquities.BasicInboundSequencerMatchingEngine.Ipc.v2026
struct basic_inbound_sequencer_matching_engine {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'R':   // Order Rested Message
        case 'X':   // Order Canceled Message
        case 'T':   // Trade Message
        case 'J':   // Order Refused Message
        case 'S':   // Phase Announced Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'W':   // Order Replaced Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::basicinboundsequencermatchingengine::ipc::v2026::new_order_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::new_order_message));
static_assert(sizeof(::nasdaq::nsmequities::basicinboundsequencermatchingengine::ipc::v2026::cancel_order_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::cancel_order_message));
static_assert(sizeof(::nasdaq::nsmequities::basicinboundsequencermatchingengine::ipc::v2026::replace_order_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::replace_order_message));

// Nasdaq.NsmEquities.BasicMatchingEngineOuchGateway.Ipc.v2026
struct basic_matching_engine_ouch_gateway {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'R':   // Order Rested Message
        case 'S':   // Phase Announced Message
        case 'M':   // Replace Order Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingengineouchgateway::ipc::v2026::order_canceled_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingengineouchgateway::ipc::v2026::trade_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingengineouchgateway::ipc::v2026::order_refused_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::order_refused_message));
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingengineouchgateway::ipc::v2026::order_eliminated_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingengineouchgateway::ipc::v2026::order_accepted_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::order_accepted_message));
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingengineouchgateway::ipc::v2026::order_replaced_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::order_replaced_message));

// Nasdaq.NsmEquities.BasicMatchingEngineTotalViewFeed.Ipc.v2026
struct basic_matching_engine_total_view_feed {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'J':   // Order Refused Message
        case 'S':   // Phase Announced Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'M':   // Replace Order Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingenginetotalviewfeed::ipc::v2026::order_rested_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::order_rested_message));
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingenginetotalviewfeed::ipc::v2026::order_canceled_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingenginetotalviewfeed::ipc::v2026::trade_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::nasdaq::nsmequities::basicmatchingenginetotalviewfeed::ipc::v2026::order_replaced_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::order_replaced_message));

// Nasdaq.NsmEquities.BasicOuchGatewayInboundSequencer.Ipc.v2026
struct basic_ouch_gateway_inbound_sequencer {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'R':   // Order Rested Message
        case 'X':   // Order Canceled Message
        case 'T':   // Trade Message
        case 'J':   // Order Refused Message
        case 'S':   // Phase Announced Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'W':   // Order Replaced Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::basicouchgatewayinboundsequencer::ipc::v2026::new_order_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::new_order_message));
static_assert(sizeof(::nasdaq::nsmequities::basicouchgatewayinboundsequencer::ipc::v2026::cancel_order_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::cancel_order_message));
static_assert(sizeof(::nasdaq::nsmequities::basicouchgatewayinboundsequencer::ipc::v2026::replace_order_message) == sizeof(::nasdaq::nsmequities::basicmatchingengine::ipc::v2026::replace_order_message));

// Write a framed message to a link, where the link's route carries it; says whether it does.
template <typename Route, typename Link>
inline bool carry(Link& link, const char* data, std::size_t length) {
    if (length > 2 && !Route::carries(data[2])) return false;
    write_blocking(link, data, length);
    return true;
}

}
}
