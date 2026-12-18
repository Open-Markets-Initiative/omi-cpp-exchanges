#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/AntiInternalizationQualifiersAIQID.hpp"
#include "../../fields/CancelInsteadOfSlide.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/CxlPxBack.hpp"
#include "../../fields/DisplayInst.hpp"
#include "../../fields/DisplayRange.hpp"
#include "../../fields/ExecInst.hpp"
#include "../../fields/ExpireTime.hpp"
#include "../../fields/ExtendedExecInst.hpp"
#include "../../fields/HandlInst.hpp"
#include "../../fields/InvestorID.hpp"
#include "../../fields/LocateReqd.hpp"
#include "../../fields/MaxFloor.hpp"
#include "../../fields/MinQty.hpp"
#include "../../fields/MinQtyInstruction.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderCapacity.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/PegDifference.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/RestateOnEntry.hpp"
#include "../../fields/RoutingInst.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/SigVersion.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/SymbolSfx.hpp"
#include "../../fields/Text.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// NewOrderSingle message, MsgType D
struct NewOrderSingle {

    char msg_type = 'D';

    ClOrdID cl_ord_id;
    ExecInst exec_inst;
    HandlInst handl_inst;
    OrderQty order_qty;
    OrdType ord_type;
    Price price;
    OrderCapacity order_capacity;
    Side side;
    Symbol symbol;
    TimeInForce time_in_force;
    TransactTime transact_time;
    Account account;
    Text text;
    SymbolSfx symbol_sfx;
    MinQty min_qty;
    MaxFloor max_floor;
    LocateReqd locate_reqd;
    ExpireTime expire_time;
    PegDifference peg_difference;
    AntiInternalizationQualifiersAIQID anti_internalization_qualifiers_aiqid;
    DisplayRange display_range;
    InvestorID investor_id;
    DisplayInst display_inst;
    RoutingInst routing_inst;
    ExtendedExecInst extended_exec_inst;
    MinQtyInstruction min_qty_instruction;
    CancelInsteadOfSlide cancel_instead_of_slide;
    CxlPxBack cxl_px_back;
    RestateOnEntry restate_on_entry;
    SigVersion sig_version;
};

#pragma pack(pop)
}
