#pragma once

// What each route of Nasdaq Stock Market Production carries: the messages its own Ipc defines, and no others.
// A component frames what it says once, in the Ipc whose types the routes share, and writes it
// to each link through that link's route.

#include "protocols/ipc/structs/HeartbeatMessage.hpp"
#include "protocols/ipc/structs/NewOrderMessage.hpp"
#include "protocols/ipc/structs/CancelOrderMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderRefusedMessage.hpp"
#include "protocols/ipc/structs/PhaseAnnouncedMessage.hpp"
#include "protocols/ipc/structs/PhaseRequestMessage.hpp"
#include "protocols/ipc/structs/CrossCompletedMessage.hpp"
#include "protocols/ipc/structs/ImbalanceRequestMessage.hpp"
#include "protocols/ipc/structs/ImbalanceIndicatedMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/OrderAcceptedMessage.hpp"
#include "protocols/ipc/structs/ReplaceOrderMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include "protocols/ipc/structs/ReduceOrderMessage.hpp"
#include "protocols/ipc/structs/OrderReducedMessage.hpp"
#include "protocols/ipc/structs/CancelPendingMessage.hpp"
#include "protocols/ipc/structs/ReduceRefusedMessage.hpp"
#include "protocols/ipc/structs/ClockMessage.hpp"
#include "protocols/ipc/structs/BookRequestMessage.hpp"
#include "protocols/ipc/structs/BookOrderMessage.hpp"
#include "protocols/ipc/structs/BookEndMessage.hpp"
#include "protocols/ipc/structs/BreakTradeMessage.hpp"
#include "protocols/ipc/structs/TradeBrokenMessage.hpp"
#include "protocols/ipc/structs/PriceTestMessage.hpp"
#include "protocols/ipc/structs/InstrumentMessage.hpp"
#include "protocols/ipc/structs/EngineBreakTradeMessage.hpp"
#include "protocols/ipc/structs/AdjustScheduleMessage.hpp"
#include "protocols/ipc/structs/WithdrawOrdersMessage.hpp"
#include "protocols/ipc/structs/SwitchOverMessage.hpp"
#include "protocols/ipc/structs/MakeChangeMessage.hpp"
#include "protocols/ipc/structs/ExchangeStateAskedMessage.hpp"
#include "protocols/ipc/structs/ExchangeStateStartMessage.hpp"
#include "protocols/ipc/structs/ExchangeStateRestrictionMessage.hpp"
#include "protocols/ipc/structs/ExchangeStateEndMessage.hpp"
#include "internal/completeexchangestateinboundsequencer-ipc/v2026/structs/ExchangeStateStartMessage.hpp"
#include "internal/completeexchangestateinboundsequencer-ipc/v2026/structs/ExchangeStateRestrictionMessage.hpp"
#include "internal/completeexchangestateinboundsequencer-ipc/v2026/structs/ExchangeStateEndMessage.hpp"
#include "internal/completeinboundsequencerexchangestate-ipc/v2026/structs/ExchangeStateAskedMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/PhaseRequestMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/ImbalanceRequestMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/ReduceOrderMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/ClockMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/BookRequestMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/BreakTradeMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/InstrumentMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/EngineBreakTradeMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/AdjustScheduleMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/WithdrawOrdersMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/MakeChangeMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/ExchangeStateStartMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/ExchangeStateRestrictionMessage.hpp"
#include "internal/completeinboundsequencermatchingengine-ipc/v2026/structs/ExchangeStateEndMessage.hpp"
#include "internal/completeinstrumentsstoreinboundsequencer-ipc/v2026/structs/InstrumentMessage.hpp"
#include "internal/completemarketoperationsinboundsequencer-ipc/v2026/structs/BreakTradeMessage.hpp"
#include "internal/completemarketoperationsinboundsequencer-ipc/v2026/structs/AdjustScheduleMessage.hpp"
#include "internal/completemarketoperationsinboundsequencer-ipc/v2026/structs/WithdrawOrdersMessage.hpp"
#include "internal/completemarketoperationsinboundsequencer-ipc/v2026/structs/MakeChangeMessage.hpp"
#include "internal/completemarketoperationsoutboundsequencer-ipc/v2026/structs/BreakTradeMessage.hpp"
#include "internal/completemarketoperationsoutboundsequencer-ipc/v2026/structs/AdjustScheduleMessage.hpp"
#include "internal/completemarketoperationsoutboundsequencer-ipc/v2026/structs/WithdrawOrdersMessage.hpp"
#include "internal/completemarketoperationsoutboundsequencer-ipc/v2026/structs/SwitchOverMessage.hpp"
#include "internal/completemarketoperationsoutboundsequencer-ipc/v2026/structs/MakeChangeMessage.hpp"
#include "internal/completematchingengineexchangestate-ipc/v2026/structs/ExchangeStateStartMessage.hpp"
#include "internal/completematchingengineexchangestate-ipc/v2026/structs/ExchangeStateRestrictionMessage.hpp"
#include "internal/completematchingengineexchangestate-ipc/v2026/structs/ExchangeStateEndMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/CancelPendingMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/ReduceRefusedMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/completematchingengineouchgateway-ipc/v2026/structs/InstrumentMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/CancelPendingMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/ReduceRefusedMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/BookOrderMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/BookEndMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/PriceTestMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/InstrumentMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/ExchangeStateStartMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/ExchangeStateRestrictionMessage.hpp"
#include "internal/completematchingengineoutboundsequencer-ipc/v2026/structs/ExchangeStateEndMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/PriceTestMessage.hpp"
#include "internal/completematchingenginetotalviewfeed-ipc/v2026/structs/InstrumentMessage.hpp"
#include "internal/completeouchgatewayinboundsequencer-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/completeouchgatewayinboundsequencer-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/completeouchgatewayinboundsequencer-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/completeouchgatewayinboundsequencer-ipc/v2026/structs/ReduceOrderMessage.hpp"
#include "internal/completeoutboundsequencerexchangestate-ipc/v2026/structs/ExchangeStateStartMessage.hpp"
#include "internal/completeoutboundsequencerexchangestate-ipc/v2026/structs/ExchangeStateRestrictionMessage.hpp"
#include "internal/completeoutboundsequencerexchangestate-ipc/v2026/structs/ExchangeStateEndMessage.hpp"
#include "internal/completeoutboundsequencerinboundsequencer-ipc/v2026/structs/EngineBreakTradeMessage.hpp"
#include "internal/completeoutboundsequencerinboundsequencer-ipc/v2026/structs/AdjustScheduleMessage.hpp"
#include "internal/completeoutboundsequencerinboundsequencer-ipc/v2026/structs/WithdrawOrdersMessage.hpp"
#include "internal/completeoutboundsequencerinboundsequencer-ipc/v2026/structs/MakeChangeMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/CancelPendingMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/ReduceRefusedMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/completeoutboundsequencerouchgateway-ipc/v2026/structs/InstrumentMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/PriceTestMessage.hpp"
#include "internal/completeoutboundsequencertotalviewfeed-ipc/v2026/structs/InstrumentMessage.hpp"
#include "run/Components.hpp"

#include <cstddef>

namespace sim {
namespace routes {

// Nasdaq.NsmEquities.CompleteExchangeStateInboundSequencer.Ipc.v2026
struct complete_exchange_state_inbound_sequencer {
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
        case 'D':   // Reduce Order Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'i':   // Instrument Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeexchangestateinboundsequencer::ipc::v2026::exchange_state_start_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_start_message));
static_assert(sizeof(::nasdaq::nsmequities::completeexchangestateinboundsequencer::ipc::v2026::exchange_state_restriction_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_restriction_message));
static_assert(sizeof(::nasdaq::nsmequities::completeexchangestateinboundsequencer::ipc::v2026::exchange_state_end_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_end_message));

// Nasdaq.NsmEquities.CompleteInboundSequencerExchangeState.Ipc.v2026
struct complete_inbound_sequencer_exchange_state {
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
        case 'D':   // Reduce Order Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'i':   // Instrument Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencerexchangestate::ipc::v2026::exchange_state_asked_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_asked_message));

// Nasdaq.NsmEquities.CompleteInboundSequencerMatchingEngine.Ipc.v2026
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
        case 'W':   // Order Replaced Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'w':   // Switch Over Message
        case 'q':   // Exchange State Asked Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::new_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::new_order_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::cancel_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::cancel_order_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::phase_request_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::phase_request_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::imbalance_request_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::imbalance_request_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::replace_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::replace_order_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::reduce_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::reduce_order_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::clock_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::clock_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::book_request_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::book_request_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::break_trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::break_trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::instrument_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::instrument_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::engine_break_trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::engine_break_trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::adjust_schedule_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::adjust_schedule_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::withdraw_orders_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::withdraw_orders_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::make_change_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::make_change_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::exchange_state_start_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_start_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::exchange_state_restriction_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_restriction_message));
static_assert(sizeof(::nasdaq::nsmequities::completeinboundsequencermatchingengine::ipc::v2026::exchange_state_end_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_end_message));

// Nasdaq.NsmEquities.CompleteInstrumentsStoreInboundSequencer.Ipc.v2026
struct complete_instruments_store_inbound_sequencer {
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
        case 'D':   // Reduce Order Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeinstrumentsstoreinboundsequencer::ipc::v2026::instrument_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::instrument_message));

// Nasdaq.NsmEquities.CompleteMarketOperationsInboundSequencer.Ipc.v2026
struct complete_market_operations_inbound_sequencer {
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
        case 'D':   // Reduce Order Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'i':   // Instrument Message
        case 'e':   // Engine Break Trade Message
        case 'w':   // Switch Over Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsinboundsequencer::ipc::v2026::break_trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::break_trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsinboundsequencer::ipc::v2026::adjust_schedule_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::adjust_schedule_message));
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsinboundsequencer::ipc::v2026::withdraw_orders_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::withdraw_orders_message));
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsinboundsequencer::ipc::v2026::make_change_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::make_change_message));

// Nasdaq.NsmEquities.CompleteMarketOperationsOutboundSequencer.Ipc.v2026
struct complete_market_operations_outbound_sequencer {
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
        case 'D':   // Reduce Order Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'i':   // Instrument Message
        case 'e':   // Engine Break Trade Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026::break_trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::break_trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026::adjust_schedule_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::adjust_schedule_message));
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026::withdraw_orders_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::withdraw_orders_message));
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026::switch_over_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::switch_over_message));
static_assert(sizeof(::nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026::make_change_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::make_change_message));

// Nasdaq.NsmEquities.CompleteMatchingEngineExchangeState.Ipc.v2026
struct complete_matching_engine_exchange_state {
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
        case 'D':   // Reduce Order Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'i':   // Instrument Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineexchangestate::ipc::v2026::exchange_state_start_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_start_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineexchangestate::ipc::v2026::exchange_state_restriction_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_restriction_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineexchangestate::ipc::v2026::exchange_state_end_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_end_message));

// Nasdaq.NsmEquities.CompleteMatchingEngineOuchGateway.Ipc.v2026
struct complete_matching_engine_ouch_gateway {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'M':   // Replace Order Message
        case 'D':   // Reduce Order Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'r':   // Price Test Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::order_rested_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_rested_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::order_canceled_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::order_refused_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_refused_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::phase_announced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::phase_announced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::order_eliminated_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::order_accepted_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_accepted_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::order_replaced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_replaced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::order_reduced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_reduced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::cancel_pending_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::cancel_pending_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::reduce_refused_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::reduce_refused_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::trade_broken_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_broken_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineouchgateway::ipc::v2026::instrument_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::instrument_message));

// Nasdaq.NsmEquities.CompleteMatchingEngineOutboundSequencer.Ipc.v2026
struct complete_matching_engine_outbound_sequencer {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'P':   // Phase Request Message
        case 'Q':   // Imbalance Request Message
        case 'M':   // Replace Order Message
        case 'D':   // Reduce Order Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'k':   // Break Trade Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::order_rested_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_rested_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::order_canceled_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::order_refused_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_refused_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::phase_announced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::phase_announced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::cross_completed_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::cross_completed_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::imbalance_indicated_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::imbalance_indicated_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::order_eliminated_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::order_accepted_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_accepted_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::order_replaced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_replaced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::order_reduced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_reduced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::cancel_pending_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::cancel_pending_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::reduce_refused_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::reduce_refused_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::book_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::book_order_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::book_end_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::book_end_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::trade_broken_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_broken_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::price_test_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::price_test_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::instrument_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::instrument_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::exchange_state_start_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_start_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::exchange_state_restriction_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_restriction_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026::exchange_state_end_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_end_message));

// Nasdaq.NsmEquities.CompleteMatchingEngineTotalViewFeed.Ipc.v2026
struct complete_matching_engine_total_view_feed {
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
        case 'D':   // Reduce Order Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::order_rested_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_rested_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::order_canceled_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::phase_announced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::phase_announced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::cross_completed_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::cross_completed_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::imbalance_indicated_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::imbalance_indicated_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::order_eliminated_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::order_replaced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_replaced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::order_reduced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_reduced_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::trade_broken_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_broken_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::price_test_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::price_test_message));
static_assert(sizeof(::nasdaq::nsmequities::completematchingenginetotalviewfeed::ipc::v2026::instrument_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::instrument_message));

// Nasdaq.NsmEquities.CompleteOuchGatewayInboundSequencer.Ipc.v2026
struct complete_ouch_gateway_inbound_sequencer {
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
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'i':   // Instrument Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeouchgatewayinboundsequencer::ipc::v2026::new_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::new_order_message));
static_assert(sizeof(::nasdaq::nsmequities::completeouchgatewayinboundsequencer::ipc::v2026::cancel_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::cancel_order_message));
static_assert(sizeof(::nasdaq::nsmequities::completeouchgatewayinboundsequencer::ipc::v2026::replace_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::replace_order_message));
static_assert(sizeof(::nasdaq::nsmequities::completeouchgatewayinboundsequencer::ipc::v2026::reduce_order_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::reduce_order_message));

// Nasdaq.NsmEquities.CompleteOutboundSequencerExchangeState.Ipc.v2026
struct complete_outbound_sequencer_exchange_state {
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
        case 'D':   // Reduce Order Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'i':   // Instrument Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerexchangestate::ipc::v2026::exchange_state_start_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_start_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerexchangestate::ipc::v2026::exchange_state_restriction_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_restriction_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerexchangestate::ipc::v2026::exchange_state_end_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::exchange_state_end_message));

// Nasdaq.NsmEquities.CompleteOutboundSequencerInboundSequencer.Ipc.v2026
struct complete_outbound_sequencer_inbound_sequencer {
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
        case 'D':   // Reduce Order Message
        case 'Y':   // Order Reduced Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'b':   // Trade Broken Message
        case 'r':   // Price Test Message
        case 'i':   // Instrument Message
        case 'w':   // Switch Over Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerinboundsequencer::ipc::v2026::engine_break_trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::engine_break_trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerinboundsequencer::ipc::v2026::adjust_schedule_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::adjust_schedule_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerinboundsequencer::ipc::v2026::withdraw_orders_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::withdraw_orders_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerinboundsequencer::ipc::v2026::make_change_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::make_change_message));

// Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026
struct complete_outbound_sequencer_ouch_gateway {
    static constexpr bool carries(char type) noexcept {
        switch (type) {
        case 'H':   // Heartbeat Message
        case 'N':   // New Order Message
        case 'C':   // Cancel Order Message
        case 'P':   // Phase Request Message
        case 'U':   // Cross Completed Message
        case 'Q':   // Imbalance Request Message
        case 'I':   // Imbalance Indicated Message
        case 'M':   // Replace Order Message
        case 'D':   // Reduce Order Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'r':   // Price Test Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::order_rested_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_rested_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::order_canceled_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::order_refused_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_refused_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::phase_announced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::phase_announced_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::order_eliminated_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::order_accepted_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_accepted_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::order_replaced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_replaced_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::order_reduced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_reduced_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::cancel_pending_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::cancel_pending_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::reduce_refused_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::reduce_refused_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::trade_broken_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_broken_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencerouchgateway::ipc::v2026::instrument_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::instrument_message));

// Nasdaq.NsmEquities.CompleteOutboundSequencerTotalViewFeed.Ipc.v2026
struct complete_outbound_sequencer_total_view_feed {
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
        case 'D':   // Reduce Order Message
        case 'G':   // Cancel Pending Message
        case 'Z':   // Reduce Refused Message
        case 'L':   // Clock Message
        case 'O':   // Book Request Message
        case 'F':   // Book Order Message
        case 'V':   // Book End Message
        case 'k':   // Break Trade Message
        case 'e':   // Engine Break Trade Message
        case 's':   // Adjust Schedule Message
        case 'c':   // Withdraw Orders Message
        case 'w':   // Switch Over Message
        case 'h':   // Make Change Message
        case 'q':   // Exchange State Asked Message
        case 'd':   // Exchange State Start Message
        case '5':   // Exchange State Restriction Message
        case 'l':   // Exchange State End Message
            return false;
        default:
            return true;
        }
    }
};
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::order_rested_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_rested_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::order_canceled_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_canceled_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::trade_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::phase_announced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::phase_announced_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::cross_completed_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::cross_completed_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::imbalance_indicated_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::imbalance_indicated_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::order_eliminated_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_eliminated_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::order_replaced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_replaced_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::order_reduced_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::order_reduced_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::trade_broken_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::trade_broken_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::price_test_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::price_test_message));
static_assert(sizeof(::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026::instrument_message) == sizeof(::nasdaq::nsmequities::completematchingengine::ipc::v2026::instrument_message));

// Write a framed message to a link, where the link's route carries it; says whether it does.
template <typename Route, typename Link>
inline bool carry(Link& link, const char* data, std::size_t length) {
    if (length > 2 && !Route::carries(data[2])) return false;
    write_blocking(link, data, length);
    return true;
}

}
}
