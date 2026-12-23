#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/ClientOrderId.hpp"
#include "../../types/TraderId.hpp"
#include "../../types/Account.hpp"
#include "../../types/ClearingAccount.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/MiFidFlags.hpp"
#include "../../types/PartyRoleQualifiers.hpp"
#include "../../types/OrderType.hpp"
#include "../../types/Tif.hpp"
#include "../../types/ExpireDateTime.hpp"
#include "../../types/Side.hpp"
#include "../../types/OrderQty.hpp"
#include "../../types/DisplayQty.hpp"
#include "../../types/LimitPrice.hpp"
#include "../../types/Capacity.hpp"
#include "../../types/AutoCancel.hpp"
#include "../../types/NewOrderOrderSubType.hpp"
#include "../../types/Anonymity.hpp"
#include "../../types/StopPrice.hpp"
#include "../../types/PassiveOnlyOrder.hpp"
#include "../../types/ClientId.hpp"
#include "../../types/InvestmentDecisionMaker.hpp"
#include "../../types/GroupId.hpp"
#include "../../types/MinimumQuantity.hpp"
#include "../../types/ExecutingTrader.hpp"
#include "../../types/Offset.hpp"
#include "../../types/NewOrderPeggedExecInst.hpp"
#include "../../types/OwnerType.hpp"
#include "../../types/Reserved14.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

namespace ntgi_nativetradinggateway = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;

#pragma pack(push, 1)

// New Order Message
struct new_order_message {

    struct fields_type {
        ntgi_nativetradinggateway::client_order_id client_order_id;
        ntgi_nativetradinggateway::trader_id trader_id;
        ntgi_nativetradinggateway::account account;
        ntgi_nativetradinggateway::clearing_account clearing_account;
        ntgi_nativetradinggateway::instrument_id instrument_id;
        ntgi_nativetradinggateway::mi_fid_flags mi_fid_flags;
        ntgi_nativetradinggateway::party_role_qualifiers party_role_qualifiers;
        ntgi_nativetradinggateway::order_type order_type;
        ntgi_nativetradinggateway::tif tif;
        ntgi_nativetradinggateway::expire_date_time expire_date_time;
        ntgi_nativetradinggateway::side side;
        ntgi_nativetradinggateway::order_qty order_qty;
        ntgi_nativetradinggateway::display_qty display_qty;
        ntgi_nativetradinggateway::limit_price limit_price;
        ntgi_nativetradinggateway::capacity capacity;
        ntgi_nativetradinggateway::auto_cancel auto_cancel;
        ntgi_nativetradinggateway::new_order_order_sub_type new_order_order_sub_type;
        ntgi_nativetradinggateway::anonymity anonymity;
        ntgi_nativetradinggateway::stop_price stop_price;
        ntgi_nativetradinggateway::passive_only_order passive_only_order;
        ntgi_nativetradinggateway::client_id client_id;
        ntgi_nativetradinggateway::investment_decision_maker investment_decision_maker;
        ntgi_nativetradinggateway::group_id group_id;
        ntgi_nativetradinggateway::minimum_quantity minimum_quantity;
        ntgi_nativetradinggateway::executing_trader executing_trader;
        ntgi_nativetradinggateway::offset offset;
        ntgi_nativetradinggateway::new_order_pegged_exec_inst new_order_pegged_exec_inst;
        ntgi_nativetradinggateway::owner_type owner_type;
        ntgi_nativetradinggateway::reserved_14 reserved_14;
    };

    ntgi_nativetradinggateway::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggateway::message_header) + sizeof(fields_type) - 3), message_type::enum_type::new_order_message};

    fields_type fields;

    // parse method
    static new_order_message* parse(std::byte* buffer) {
        return reinterpret_cast<new_order_message*>(buffer);
    }

    // parse method const
    static const new_order_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const new_order_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(new_order_message::fields_type, client_order_id) == 0, "unexpected offset of new_order_message::fields_type::client_order_id");
static_assert(offsetof(new_order_message::fields_type, trader_id) == 20, "unexpected offset of new_order_message::fields_type::trader_id");
static_assert(offsetof(new_order_message::fields_type, account) == 31, "unexpected offset of new_order_message::fields_type::account");
static_assert(offsetof(new_order_message::fields_type, clearing_account) == 41, "unexpected offset of new_order_message::fields_type::clearing_account");
static_assert(offsetof(new_order_message::fields_type, instrument_id) == 42, "unexpected offset of new_order_message::fields_type::instrument_id");
static_assert(offsetof(new_order_message::fields_type, mi_fid_flags) == 46, "unexpected offset of new_order_message::fields_type::mi_fid_flags");
static_assert(offsetof(new_order_message::fields_type, party_role_qualifiers) == 47, "unexpected offset of new_order_message::fields_type::party_role_qualifiers");
static_assert(offsetof(new_order_message::fields_type, order_type) == 48, "unexpected offset of new_order_message::fields_type::order_type");
static_assert(offsetof(new_order_message::fields_type, tif) == 49, "unexpected offset of new_order_message::fields_type::tif");
static_assert(offsetof(new_order_message::fields_type, expire_date_time) == 50, "unexpected offset of new_order_message::fields_type::expire_date_time");
static_assert(offsetof(new_order_message::fields_type, side) == 54, "unexpected offset of new_order_message::fields_type::side");
static_assert(offsetof(new_order_message::fields_type, order_qty) == 55, "unexpected offset of new_order_message::fields_type::order_qty");
static_assert(offsetof(new_order_message::fields_type, display_qty) == 59, "unexpected offset of new_order_message::fields_type::display_qty");
static_assert(offsetof(new_order_message::fields_type, limit_price) == 63, "unexpected offset of new_order_message::fields_type::limit_price");
static_assert(offsetof(new_order_message::fields_type, capacity) == 71, "unexpected offset of new_order_message::fields_type::capacity");
static_assert(offsetof(new_order_message::fields_type, auto_cancel) == 72, "unexpected offset of new_order_message::fields_type::auto_cancel");
static_assert(offsetof(new_order_message::fields_type, new_order_order_sub_type) == 73, "unexpected offset of new_order_message::fields_type::new_order_order_sub_type");
static_assert(offsetof(new_order_message::fields_type, anonymity) == 74, "unexpected offset of new_order_message::fields_type::anonymity");
static_assert(offsetof(new_order_message::fields_type, stop_price) == 75, "unexpected offset of new_order_message::fields_type::stop_price");
static_assert(offsetof(new_order_message::fields_type, passive_only_order) == 83, "unexpected offset of new_order_message::fields_type::passive_only_order");
static_assert(offsetof(new_order_message::fields_type, client_id) == 84, "unexpected offset of new_order_message::fields_type::client_id");
static_assert(offsetof(new_order_message::fields_type, investment_decision_maker) == 88, "unexpected offset of new_order_message::fields_type::investment_decision_maker");
static_assert(offsetof(new_order_message::fields_type, group_id) == 92, "unexpected offset of new_order_message::fields_type::group_id");
static_assert(offsetof(new_order_message::fields_type, minimum_quantity) == 93, "unexpected offset of new_order_message::fields_type::minimum_quantity");
static_assert(offsetof(new_order_message::fields_type, executing_trader) == 97, "unexpected offset of new_order_message::fields_type::executing_trader");
static_assert(offsetof(new_order_message::fields_type, offset) == 101, "unexpected offset of new_order_message::fields_type::offset");
static_assert(offsetof(new_order_message::fields_type, new_order_pegged_exec_inst) == 105, "unexpected offset of new_order_message::fields_type::new_order_pegged_exec_inst");
static_assert(offsetof(new_order_message::fields_type, owner_type) == 106, "unexpected offset of new_order_message::fields_type::owner_type");
static_assert(offsetof(new_order_message::fields_type, reserved_14) == 107, "unexpected offset of new_order_message::fields_type::reserved_14");
static_assert(sizeof(new_order_message::fields_type) == 121, "unexpected sizeof new_order_message::fields_type");
static_assert(sizeof(new_order_message) == sizeof(ntgi_nativetradinggateway::message_header) + 121, "unexpected sizeof new_order_message");

#pragma pack(pop)
}
