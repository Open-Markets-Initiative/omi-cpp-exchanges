#pragma once

// What each route of Nse Futures and Options Production carries: the messages its own Ipc defines, and no others.
// A component frames what it says once, in the Ipc whose types the routes share, and writes it
// to each link through that link's route.

#include "internal/matchingengine-ipc/v2026.session/structs/HeartbeatMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/PhaseRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/ImbalanceRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/BreakTradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/TradeBrokenMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderTriggeredMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderPublishedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/WithdrawOrdersMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/MarketStateRequestMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/MarketStateDecisionMessage.hpp"
#include "internal/complete-inboundsequencermatchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/complete-inboundsequencermatchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/complete-inboundsequencermatchingengine-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/complete-inboundsequencermatchingengine-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/complete-inboundsequencermatchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/complete-inboundsequencermatchingengine-ipc/v2026/structs/BreakTradeMessage.hpp"
#include "internal/complete-inboundsequencermatchingengine-ipc/v2026/structs/WithdrawOrdersMessage.hpp"
#include "internal/complete-inboundsequencermatchingengine-ipc/v2026/structs/MarketStateDecisionMessage.hpp"
#include "internal/complete-marketoperationsinboundsequencer-ipc/v2026/structs/BreakTradeMessage.hpp"
#include "internal/complete-marketoperationsinboundsequencer-ipc/v2026/structs/WithdrawOrdersMessage.hpp"
#include "internal/complete-marketoperationstradingday-ipc/v2026/structs/MarketStateRequestMessage.hpp"
#include "internal/complete-matchingenginemtbtfeed-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/complete-matchingenginemtbtfeed-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/complete-matchingenginemtbtfeed-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/complete-matchingenginemtbtfeed-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/complete-matchingenginemtbtfeed-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/complete-matchingenginemtbtfeed-ipc/v2026/structs/OrderPublishedMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/complete-matchingenginennfdirectgateway-ipc/v2026/structs/OrderTriggeredMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/complete-matchingenginennfgateway-ipc/v2026/structs/OrderTriggeredMessage.hpp"
#include "internal/complete-nnfdirectgatewayinboundsequencer-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/complete-nnfdirectgatewayinboundsequencer-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/complete-nnfdirectgatewayinboundsequencer-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/complete-nnfgatewayinboundsequencer-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/complete-nnfgatewayinboundsequencer-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/complete-nnfgatewayinboundsequencer-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/complete-tradingdayinboundsequencer-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/complete-tradingdayinboundsequencer-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/complete-tradingdayinboundsequencer-ipc/v2026/structs/MarketStateDecisionMessage.hpp"
#include "internal/complete-tradingdaymarketoperations-ipc/v2026/structs/MarketStateDecisionMessage.hpp"
#include "run/Components.hpp"

#include <cstddef>

namespace sim {
namespace routes {

// NseIndia.NseFo.Complete.v20260907.InboundSequencerMatchingEngine.Ipc.v2026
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
        case 'b':   // Trade Broken Message
        case 'g':   // Order Triggered Message
        case 'u':   // Order Published Message
        case '1':   // Market State Request Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026::new_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::new_order_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026::cancel_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::cancel_order_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026::phase_request_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::phase_request_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026::imbalance_request_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::imbalance_request_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026::replace_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::replace_order_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026::break_trade_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::break_trade_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026::withdraw_orders_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::withdraw_orders_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026::market_state_decision_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::market_state_decision_message));

// NseIndia.NseFo.Complete.v20260907.MarketOperationsInboundSequencer.Ipc.v2026
struct market_operations_inbound_sequencer {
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
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'M':   // Replace Order Message
        case 'W':   // Order Replaced Message
        case 'K':   // Cancel Refused Message
        case 'b':   // Trade Broken Message
        case 'g':   // Order Triggered Message
        case 'u':   // Order Published Message
        case '1':   // Market State Request Message
        case '2':   // Market State Decision Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::marketoperationsinboundsequencer::ipc::v2026::break_trade_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::break_trade_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::marketoperationsinboundsequencer::ipc::v2026::withdraw_orders_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::withdraw_orders_message));

// NseIndia.NseFo.Complete.v20260907.MarketOperationsTradingDay.Ipc.v2026
struct market_operations_trading_day {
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
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'M':   // Replace Order Message
        case 'W':   // Order Replaced Message
        case 'K':   // Cancel Refused Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'g':   // Order Triggered Message
        case 'u':   // Order Published Message
        case 'w':   // Withdraw Orders Message
        case '2':   // Market State Decision Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::marketoperationstradingday::ipc::v2026::market_state_request_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::market_state_request_message));

// NseIndia.NseFo.Complete.v20260907.MatchingEngineMtbtFeed.Ipc.v2026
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
        case 'k':   // Break Trade Message
        case 'g':   // Order Triggered Message
        case 'w':   // Withdraw Orders Message
        case '1':   // Market State Request Message
        case '2':   // Market State Decision Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginemtbtfeed::ipc::v2026::order_canceled_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_canceled_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginemtbtfeed::ipc::v2026::trade_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::trade_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginemtbtfeed::ipc::v2026::order_eliminated_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_eliminated_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginemtbtfeed::ipc::v2026::order_replaced_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_replaced_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginemtbtfeed::ipc::v2026::trade_broken_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::trade_broken_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginemtbtfeed::ipc::v2026::order_published_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_published_message));

// NseIndia.NseFo.Complete.v20260907.MatchingEngineNnfDirectGateway.Ipc.v2026
struct matching_engine_nnf_direct_gateway {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'R':   // Order Rested Message
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'M':   // Replace Order Message
        case 'k':   // Break Trade Message
        case 'u':   // Order Published Message
        case 'w':   // Withdraw Orders Message
        case '1':   // Market State Request Message
        case '2':   // Market State Decision Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::order_canceled_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_canceled_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::trade_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::trade_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::order_refused_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_refused_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::phase_announced_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::phase_announced_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::order_eliminated_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_eliminated_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::order_accepted_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_accepted_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::order_replaced_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_replaced_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::cancel_refused_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::cancel_refused_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::trade_broken_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::trade_broken_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026::order_triggered_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_triggered_message));

// NseIndia.NseFo.Complete.v20260907.MatchingEngineNnfGateway.Ipc.v2026
struct matching_engine_nnf_gateway {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'R':   // Order Rested Message
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'M':   // Replace Order Message
        case 'k':   // Break Trade Message
        case 'u':   // Order Published Message
        case 'w':   // Withdraw Orders Message
        case '1':   // Market State Request Message
        case '2':   // Market State Decision Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::order_canceled_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_canceled_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::trade_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::trade_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::order_refused_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_refused_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::phase_announced_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::phase_announced_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::order_eliminated_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_eliminated_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::order_accepted_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_accepted_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::order_replaced_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_replaced_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::cancel_refused_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::cancel_refused_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::trade_broken_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::trade_broken_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026::order_triggered_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::order_triggered_message));

// NseIndia.NseFo.Complete.v20260907.NnfDirectGatewayInboundSequencer.Ipc.v2026
struct nnf_direct_gateway_inbound_sequencer {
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
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'g':   // Order Triggered Message
        case 'u':   // Order Published Message
        case 'w':   // Withdraw Orders Message
        case '1':   // Market State Request Message
        case '2':   // Market State Decision Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::nnfdirectgatewayinboundsequencer::ipc::v2026::new_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::new_order_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::nnfdirectgatewayinboundsequencer::ipc::v2026::cancel_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::cancel_order_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::nnfdirectgatewayinboundsequencer::ipc::v2026::replace_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::replace_order_message));

// NseIndia.NseFo.Complete.v20260907.NnfGatewayInboundSequencer.Ipc.v2026
struct nnf_gateway_inbound_sequencer {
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
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'g':   // Order Triggered Message
        case 'u':   // Order Published Message
        case 'w':   // Withdraw Orders Message
        case '1':   // Market State Request Message
        case '2':   // Market State Decision Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::nnfgatewayinboundsequencer::ipc::v2026::new_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::new_order_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::nnfgatewayinboundsequencer::ipc::v2026::cancel_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::cancel_order_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::nnfgatewayinboundsequencer::ipc::v2026::replace_order_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::replace_order_message));

// NseIndia.NseFo.Complete.v20260907.TradingDayInboundSequencer.Ipc.v2026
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
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'g':   // Order Triggered Message
        case 'u':   // Order Published Message
        case 'w':   // Withdraw Orders Message
        case '1':   // Market State Request Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::tradingdayinboundsequencer::ipc::v2026::phase_request_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::phase_request_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::tradingdayinboundsequencer::ipc::v2026::imbalance_request_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::imbalance_request_message));
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::tradingdayinboundsequencer::ipc::v2026::market_state_decision_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::market_state_decision_message));

// NseIndia.NseFo.Complete.v20260907.TradingDayMarketOperations.Ipc.v2026
struct trading_day_market_operations {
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
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'E':   // Order Eliminated Message
        case 'A':   // Order Accepted Message
        case 'M':   // Replace Order Message
        case 'W':   // Order Replaced Message
        case 'K':   // Cancel Refused Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'g':   // Order Triggered Message
        case 'u':   // Order Published Message
        case 'w':   // Withdraw Orders Message
        case '1':   // Market State Request Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nseindia::nsefo::complete::v20260907::tradingdaymarketoperations::ipc::v2026::market_state_decision_message) == sizeof(::nseindia::nsefo::matchingengine::ipc::v2026_session::market_state_decision_message));

// Write a framed message to a link, where the link's route carries it; says whether it does.
template <typename Route, typename Link>
inline bool carry(Link& link, const char* data, std::size_t length) {
    if (length > 2 && !Route::carries(data[2])) return false;
    write_blocking(link, data, length);
    return true;
}

}
}
