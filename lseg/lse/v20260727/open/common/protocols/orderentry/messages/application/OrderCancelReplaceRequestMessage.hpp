#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/ClientOrderId.hpp"
#include "../../types/OriginalClientOrderId.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/GroupId.hpp"
#include "../../types/Reserved1.hpp"
#include "../../types/ExpireDateTime.hpp"
#include "../../types/OrderQty.hpp"
#include "../../types/DisplayQty.hpp"
#include "../../types/LimitPrice.hpp"
#include "../../types/Account.hpp"
#include "../../types/SecondReserved1.hpp"
#include "../../types/Side.hpp"
#include "../../types/StopPrice.hpp"
#include "../../types/PassiveOnlyOrder.hpp"
#include "../../types/Offset.hpp"
#include "../../types/Reserved5.hpp"
#include "../../types/MinimumQuantity.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

namespace ntgi_nativetradinggateway = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;

#pragma pack(push, 1)

// Order Cancel Replace Request Message
struct order_cancel_replace_request_message {

    struct fields_type {
        ntgi_nativetradinggateway::client_order_id client_order_id;
        ntgi_nativetradinggateway::original_client_order_id original_client_order_id;
        ntgi_nativetradinggateway::order_id order_id;
        ntgi_nativetradinggateway::instrument_id instrument_id;
        ntgi_nativetradinggateway::group_id group_id;
        ntgi_nativetradinggateway::reserved_1 reserved_1;
        ntgi_nativetradinggateway::expire_date_time expire_date_time;
        ntgi_nativetradinggateway::order_qty order_qty;
        ntgi_nativetradinggateway::display_qty display_qty;
        ntgi_nativetradinggateway::limit_price limit_price;
        ntgi_nativetradinggateway::account account;
        ntgi_nativetradinggateway::second_reserved_1 second_reserved_1;
        ntgi_nativetradinggateway::side side;
        ntgi_nativetradinggateway::stop_price stop_price;
        ntgi_nativetradinggateway::passive_only_order passive_only_order;
        ntgi_nativetradinggateway::offset offset;
        ntgi_nativetradinggateway::reserved_5 reserved_5;
        ntgi_nativetradinggateway::minimum_quantity minimum_quantity;
    };

    ntgi_nativetradinggateway::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggateway::message_header) + sizeof(fields_type) - 3), message_type::enum_type::order_cancel_replace_request_message};

    fields_type fields;

    // parse method
    static order_cancel_replace_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_cancel_replace_request_message*>(buffer);
    }

    // parse method const
    static const order_cancel_replace_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_cancel_replace_request_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_cancel_replace_request_message::fields_type, client_order_id) == 0, "unexpected offset of order_cancel_replace_request_message::fields_type::client_order_id");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, original_client_order_id) == 20, "unexpected offset of order_cancel_replace_request_message::fields_type::original_client_order_id");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, order_id) == 40, "unexpected offset of order_cancel_replace_request_message::fields_type::order_id");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, instrument_id) == 52, "unexpected offset of order_cancel_replace_request_message::fields_type::instrument_id");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, group_id) == 56, "unexpected offset of order_cancel_replace_request_message::fields_type::group_id");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, reserved_1) == 57, "unexpected offset of order_cancel_replace_request_message::fields_type::reserved_1");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, expire_date_time) == 58, "unexpected offset of order_cancel_replace_request_message::fields_type::expire_date_time");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, order_qty) == 62, "unexpected offset of order_cancel_replace_request_message::fields_type::order_qty");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, display_qty) == 66, "unexpected offset of order_cancel_replace_request_message::fields_type::display_qty");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, limit_price) == 70, "unexpected offset of order_cancel_replace_request_message::fields_type::limit_price");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, account) == 78, "unexpected offset of order_cancel_replace_request_message::fields_type::account");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, second_reserved_1) == 88, "unexpected offset of order_cancel_replace_request_message::fields_type::second_reserved_1");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, side) == 89, "unexpected offset of order_cancel_replace_request_message::fields_type::side");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, stop_price) == 90, "unexpected offset of order_cancel_replace_request_message::fields_type::stop_price");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, passive_only_order) == 98, "unexpected offset of order_cancel_replace_request_message::fields_type::passive_only_order");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, offset) == 99, "unexpected offset of order_cancel_replace_request_message::fields_type::offset");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, reserved_5) == 103, "unexpected offset of order_cancel_replace_request_message::fields_type::reserved_5");
static_assert(offsetof(order_cancel_replace_request_message::fields_type, minimum_quantity) == 108, "unexpected offset of order_cancel_replace_request_message::fields_type::minimum_quantity");
static_assert(sizeof(order_cancel_replace_request_message::fields_type) == 112, "unexpected sizeof order_cancel_replace_request_message::fields_type");
static_assert(sizeof(order_cancel_replace_request_message) == sizeof(ntgi_nativetradinggateway::message_header) + 112, "unexpected sizeof order_cancel_replace_request_message");

#pragma pack(pop)
}
