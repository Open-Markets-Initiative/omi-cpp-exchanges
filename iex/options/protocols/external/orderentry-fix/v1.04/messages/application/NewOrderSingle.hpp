#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/AntiInternalizationQualifiers.hpp"
#include "../../fields/AttributedQuote.hpp"
#include "../../fields/AuctionID.hpp"
#include "../../fields/CancelInsteadOfSlide.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClearingAccount.hpp"
#include "../../fields/ClearingFirm.hpp"
#include "../../fields/CustomerOrFirm.hpp"
#include "../../fields/DisplayInst.hpp"
#include "../../fields/ExecInst.hpp"
#include "../../fields/MaturityDay.hpp"
#include "../../fields/MaturityMonthYear.hpp"
#include "../../fields/OpenClose.hpp"
#include "../../fields/OptionalData.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/PutOrCall.hpp"
#include "../../fields/RoutingFirmID.hpp"
#include "../../fields/SecurityType.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/StrikePrice.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/TargetPartyID.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// NewOrderSingle message, MsgType D
struct NewOrderSingle {

    char msg_type = 'D';

    Account account;
    ClOrdID cl_ord_id;
    ExecInst exec_inst;
    OrderQty order_qty;
    OrdType ord_type;
    Price price;
    Side side;
    Symbol symbol;
    TimeInForce time_in_force;
    TransactTime transact_time;
    OpenClose open_close;
    SecurityType security_type;
    MaturityMonthYear maturity_month_year;
    PutOrCall put_or_call;
    StrikePrice strike_price;
    CustomerOrFirm customer_or_firm;
    MaturityDay maturity_day;
    ClearingFirm clearing_firm;
    ClearingAccount clearing_account;
    OptionalData optional_data;
    TargetPartyID target_party_id;
    AntiInternalizationQualifiers anti_internalization_qualifiers;
    RoutingFirmID routing_firm_id;
    DisplayInst display_inst;
    AuctionID auction_id;
    AttributedQuote attributed_quote;
    CancelInsteadOfSlide cancel_instead_of_slide;
};

#pragma pack(pop)
}
