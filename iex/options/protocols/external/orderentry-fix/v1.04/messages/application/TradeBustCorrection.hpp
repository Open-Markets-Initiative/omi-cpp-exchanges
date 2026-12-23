#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClearingAccount.hpp"
#include "../../fields/ClearingFirm.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/ContraBroker.hpp"
#include "../../fields/ContraClearingAccount.hpp"
#include "../../fields/ContraCustomerOrFirm.hpp"
#include "../../fields/ContraOCCID.hpp"
#include "../../fields/ContraOpenClose.hpp"
#include "../../fields/ContraTrader.hpp"
#include "../../fields/CustomerOrFirm.hpp"
#include "../../fields/ExecID.hpp"
#include "../../fields/ExecTransType.hpp"
#include "../../fields/FeeCode.hpp"
#include "../../fields/LastPx.hpp"
#include "../../fields/LastQty.hpp"
#include "../../fields/MaturityDay.hpp"
#include "../../fields/MaturityMonthYear.hpp"
#include "../../fields/NanosecondSendingTime.hpp"
#include "../../fields/NanosecondTransactTime.hpp"
#include "../../fields/OCCID.hpp"
#include "../../fields/OpenClose.hpp"
#include "../../fields/OptionalData.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrigTime.hpp"
#include "../../fields/PutOrCall.hpp"
#include "../../fields/RoutingFirmID.hpp"
#include "../../fields/SecurityType.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/StrikePrice.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/TradeID.hpp"
#include "../../fields/TradeLiquidityIndicator.hpp"
#include "../../fields/TradeRefID.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// TradeBustCorrection message, MsgType UCC
struct TradeBustCorrection {

    char msg_type[3] = {'U','C','C'};

    Account account;
    ClOrdID cl_ord_id;
    ExecID exec_id;
    ExecTransType exec_trans_type;
    LastPx last_px;
    LastQty last_qty;
    OrderID order_id;
    OrigTime orig_time;
    Side side;
    Symbol symbol;
    TransactTime transact_time;
    OpenClose open_close;
    ClientID client_id;
    SecurityType security_type;
    MaturityMonthYear maturity_month_year;
    PutOrCall put_or_call;
    StrikePrice strike_price;
    CustomerOrFirm customer_or_firm;
    MaturityDay maturity_day;
    ContraBroker contra_broker;
    ContraTrader contra_trader;
    ClearingFirm clearing_firm;
    ClearingAccount clearing_account;
    OptionalData optional_data;
    RoutingFirmID routing_firm_id;
    TradeID trade_id;
    TradeLiquidityIndicator trade_liquidity_indicator;
    FeeCode fee_code;
    NanosecondSendingTime nanosecond_sending_time;
    NanosecondTransactTime nanosecond_transact_time;
    ContraCustomerOrFirm contra_customer_or_firm;
    ContraClearingAccount contra_clearing_account;
    ContraOpenClose contra_open_close;
    OCCID occid;
    ContraOCCID contra_occid;
    TradeRefID trade_ref_id;
};

#pragma pack(pop)
}
