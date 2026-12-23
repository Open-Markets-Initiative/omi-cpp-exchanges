#pragma once

#include <cstdint>

namespace iexoptions::order_entry {

struct FixTag {
    static constexpr uint32_t Account                       =     1;

    static constexpr uint32_t BeginSeqNo                    =     7;

    static constexpr uint32_t ClOrdID                       =    11;

    static constexpr uint32_t CumQty                        =    14;

    static constexpr uint32_t EndSeqNo                      =    16;

    static constexpr uint32_t ExecID                        =    17;

    static constexpr uint32_t ExecInst                      =    18;

    static constexpr uint32_t ExecTransType                 =    20;

    static constexpr uint32_t LastMkt                       =    30;

    static constexpr uint32_t LastPx                        =    31;

    static constexpr uint32_t LastQty                       =    32;

    static constexpr uint32_t NewSeqNo                      =    36;

    static constexpr uint32_t OrderID                       =    37;

    static constexpr uint32_t OrderQty                      =    38;

    static constexpr uint32_t OrdStatus                     =    39;

    static constexpr uint32_t OrdType                       =    40;

    static constexpr uint32_t OrigClOrdID                   =    41;

    static constexpr uint32_t OrigTime                      =    42;

    static constexpr uint32_t Price                         =    44;

    static constexpr uint32_t RefSeqNum                     =    45;

    static constexpr uint32_t Side                          =    54;

    static constexpr uint32_t Symbol                        =    55;

    static constexpr uint32_t Text                          =    58;

    static constexpr uint32_t TimeInForce                   =    59;

    static constexpr uint32_t TransactTime                  =    60;

    static constexpr uint32_t OpenClose                     =    77;

    static constexpr uint32_t HeartBtInt                    =   108;

    static constexpr uint32_t ClientID                      =   109;

    static constexpr uint32_t TestReqID                     =   112;

    static constexpr uint32_t GapFillFlag                   =   123;

    static constexpr uint32_t ExecType                      =   150;

    static constexpr uint32_t LeavesQty                     =   151;

    static constexpr uint32_t SecurityType                  =   167;

    static constexpr uint32_t MaturityMonthYear             =   200;

    static constexpr uint32_t PutOrCall                     =   201;

    static constexpr uint32_t StrikePrice                   =   202;

    static constexpr uint32_t CustomerOrFirm                =   204;

    static constexpr uint32_t MaturityDay                   =   205;

    static constexpr uint32_t ContraTrader                  =   337;

    static constexpr uint32_t SessionRejectReason           =   373;

    static constexpr uint32_t ContraBroker                  =   375;

    static constexpr uint32_t ExecRestatementReason         =   378;

    static constexpr uint32_t CxlRejResponseTo              =   434;

    static constexpr uint32_t ClearingFirm                  =   439;

    static constexpr uint32_t ClearingAccount               =   440;

    static constexpr uint32_t OptionalData                  =   526;

    static constexpr uint32_t TargetPartyID                 =  1462;

    static constexpr uint32_t AntiInternalizationQualifiers =  7928;

    static constexpr uint32_t RoutingFirmID                 =  7933;

    static constexpr uint32_t DisplayInst                   =  9140;

    static constexpr uint32_t AuctionID                     =  9385;

    static constexpr uint32_t TradeID                       =  9483;

    static constexpr uint32_t EffectiveLimitPrice           =  9690;

    static constexpr uint32_t DisplayPrice                  =  9691;

    static constexpr uint32_t TradeLiquidityIndicator       =  9730;

    static constexpr uint32_t FeeCode                       =  9882;

    static constexpr uint32_t AttributedQuote               = 20001;

    static constexpr uint32_t CancelInsteadOfSlide          = 20003;

    static constexpr uint32_t NanosecondSendingTime         = 20009;

    static constexpr uint32_t NanosecondTransactTime        = 20010;

    static constexpr uint32_t ContraCustomerOrFirm          = 20016;

    static constexpr uint32_t ContraClearingAccount         = 20017;

    static constexpr uint32_t ContraOpenClose               = 20018;

    static constexpr uint32_t AckStyle                      = 20100;

    static constexpr uint32_t MPIDFilter                    = 20101;

    static constexpr uint32_t BulkAction                    = 20102;

    static constexpr uint32_t CancelCount                   = 20103;

    static constexpr uint32_t OCCID                         = 20110;

    static constexpr uint32_t ContraOCCID                   = 20111;

    static constexpr uint32_t TradeRefID                    = 20112;
};

}
