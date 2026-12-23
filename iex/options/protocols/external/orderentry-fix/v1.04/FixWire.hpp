#pragma once

#include <cstddef>
#include <cstdint>
#include <charconv>
#include <cstdio>
#include <cstring>
#include <string_view>
#include "FixTags.hpp"
#include "messages/session/Logon.hpp"
#include "messages/session/Logout.hpp"
#include "messages/session/Heartbeat.hpp"
#include "messages/session/TestRequest.hpp"
#include "messages/session/ResendRequest.hpp"
#include "messages/session/SequenceReset.hpp"
#include "messages/session/SessionReject.hpp"
#include "messages/application/NewOrderSingle.hpp"
#include "messages/application/OrderCancelRequest.hpp"
#include "messages/application/OrderCancelReplaceRequest.hpp"
#include "messages/application/OrderCancelReject.hpp"
#include "messages/application/ExecutionReport.hpp"
#include "messages/application/TradeBustCorrection.hpp"

namespace iexoptions::order_entry {

namespace detail {

inline char* tag(char* p, std::uint32_t t) {
    p = std::to_chars(p, p + 10, t).ptr;
    *p++ = '=';
    return p;
}

// Append a field as tag=value SOH: its type's tag, then its text as its type formats it.
template <typename Field>
inline char* put(char* p, const Field& field) {
    p = tag(p, Field::tag); p = field.format(p); *p++ = '\x01'; return p;
}

// FIX checksum: sum of every byte in [begin, end) modulo 256.
inline std::uint32_t checksum(const char* begin, const char* end) {
    std::uint32_t sum = 0;
    for (const char* p = begin; p != end; ++p) sum += static_cast<unsigned char>(*p);
    return sum % 256u;
}

// Wrap an assembled body ("35=<type>\x01 …fields… \x01") with the 8=BeginString /
// 9=BodyLength standard header and the 10=CheckSum trailer. Returns bytes written.
inline std::size_t frame(std::string_view begin_string, const char* body, std::size_t body_len, char* out) {
    char* p = out;
    std::memcpy(p, "8=", 2); p += 2;
    std::memcpy(p, begin_string.data(), begin_string.size()); p += begin_string.size();
    *p++ = '\x01';
    std::memcpy(p, "9=", 2); p += 2;
    p = std::to_chars(p, p + 20, body_len).ptr;
    *p++ = '\x01';
    std::memcpy(p, body, body_len); p += body_len;
    std::uint32_t cs = checksum(out, p);
    std::memcpy(p, "10=", 3); p += 3;
    p += std::snprintf(p, 5, "%03u", cs);
    *p++ = '\x01';
    return static_cast<std::size_t>(p - out);
}

}
// Encode Logon body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const Logon& m, char* out) {
    char* p = out;
    p = detail::put(p, m.heart_bt_int);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into Logon.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, Logon& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case HeartBtInt::tag: if (!out.heart_bt_int.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode Logout body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const Logout& m, char* out) {
    char* p = out;
    p = detail::put(p, m.text);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into Logout.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, Logout& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case Text::tag: if (!out.text.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode Heartbeat body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const Heartbeat& m, char* out) {
    char* p = out;
    p = detail::put(p, m.test_req_id);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into Heartbeat.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, Heartbeat& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case TestReqID::tag: if (!out.test_req_id.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode TestRequest body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const TestRequest& m, char* out) {
    char* p = out;
    p = detail::put(p, m.test_req_id);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into TestRequest.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, TestRequest& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case TestReqID::tag: if (!out.test_req_id.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode ResendRequest body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const ResendRequest& m, char* out) {
    char* p = out;
    p = detail::put(p, m.begin_seq_no);
    p = detail::put(p, m.end_seq_no);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into ResendRequest.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, ResendRequest& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case BeginSeqNo::tag: if (!out.begin_seq_no.parse(v)) { return false; } break;
            case EndSeqNo::tag: if (!out.end_seq_no.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode SequenceReset body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const SequenceReset& m, char* out) {
    char* p = out;
    p = detail::put(p, m.gap_fill_flag);
    p = detail::put(p, m.new_seq_no);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into SequenceReset.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, SequenceReset& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case GapFillFlag::tag: if (!out.gap_fill_flag.parse(v)) { return false; } break;
            case NewSeqNo::tag: if (!out.new_seq_no.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode SessionReject body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const SessionReject& m, char* out) {
    char* p = out;
    p = detail::put(p, m.ref_seq_num);
    p = detail::put(p, m.text);
    p = detail::put(p, m.session_reject_reason);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into SessionReject.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, SessionReject& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case RefSeqNum::tag: if (!out.ref_seq_num.parse(v)) { return false; } break;
            case Text::tag: if (!out.text.parse(v)) { return false; } break;
            case SessionRejectReason::tag: if (!out.session_reject_reason.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode NewOrderSingle body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const NewOrderSingle& m, char* out) {
    char* p = out;
    p = detail::put(p, m.account);
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.exec_inst);
    p = detail::put(p, m.order_qty);
    p = detail::put(p, m.ord_type);
    p = detail::put(p, m.price);
    p = detail::put(p, m.side);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.time_in_force);
    p = detail::put(p, m.transact_time);
    p = detail::put(p, m.open_close);
    p = detail::put(p, m.security_type);
    p = detail::put(p, m.maturity_month_year);
    p = detail::put(p, m.put_or_call);
    p = detail::put(p, m.strike_price);
    p = detail::put(p, m.customer_or_firm);
    p = detail::put(p, m.maturity_day);
    p = detail::put(p, m.clearing_firm);
    p = detail::put(p, m.clearing_account);
    p = detail::put(p, m.optional_data);
    p = detail::put(p, m.target_party_id);
    p = detail::put(p, m.anti_internalization_qualifiers);
    p = detail::put(p, m.routing_firm_id);
    p = detail::put(p, m.display_inst);
    p = detail::put(p, m.auction_id);
    p = detail::put(p, m.attributed_quote);
    p = detail::put(p, m.cancel_instead_of_slide);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into NewOrderSingle.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, NewOrderSingle& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case Account::tag: if (!out.account.parse(v)) { return false; } break;
            case ClOrdID::tag: if (!out.cl_ord_id.parse(v)) { return false; } break;
            case ExecInst::tag: if (!out.exec_inst.parse(v)) { return false; } break;
            case OrderQty::tag: if (!out.order_qty.parse(v)) { return false; } break;
            case OrdType::tag: if (!out.ord_type.parse(v)) { return false; } break;
            case Price::tag: if (!out.price.parse(v)) { return false; } break;
            case Side::tag: if (!out.side.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case TimeInForce::tag: if (!out.time_in_force.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
            case OpenClose::tag: if (!out.open_close.parse(v)) { return false; } break;
            case SecurityType::tag: if (!out.security_type.parse(v)) { return false; } break;
            case MaturityMonthYear::tag: if (!out.maturity_month_year.parse(v)) { return false; } break;
            case PutOrCall::tag: if (!out.put_or_call.parse(v)) { return false; } break;
            case StrikePrice::tag: if (!out.strike_price.parse(v)) { return false; } break;
            case CustomerOrFirm::tag: if (!out.customer_or_firm.parse(v)) { return false; } break;
            case MaturityDay::tag: if (!out.maturity_day.parse(v)) { return false; } break;
            case ClearingFirm::tag: if (!out.clearing_firm.parse(v)) { return false; } break;
            case ClearingAccount::tag: if (!out.clearing_account.parse(v)) { return false; } break;
            case OptionalData::tag: if (!out.optional_data.parse(v)) { return false; } break;
            case TargetPartyID::tag: if (!out.target_party_id.parse(v)) { return false; } break;
            case AntiInternalizationQualifiers::tag: if (!out.anti_internalization_qualifiers.parse(v)) { return false; } break;
            case RoutingFirmID::tag: if (!out.routing_firm_id.parse(v)) { return false; } break;
            case DisplayInst::tag: if (!out.display_inst.parse(v)) { return false; } break;
            case AuctionID::tag: if (!out.auction_id.parse(v)) { return false; } break;
            case AttributedQuote::tag: if (!out.attributed_quote.parse(v)) { return false; } break;
            case CancelInsteadOfSlide::tag: if (!out.cancel_instead_of_slide.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode OrderCancelRequest body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const OrderCancelRequest& m, char* out) {
    char* p = out;
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.orig_cl_ord_id);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.transact_time);
    p = detail::put(p, m.ack_style);
    p = detail::put(p, m.mpidfilter);
    p = detail::put(p, m.bulk_action);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into OrderCancelRequest.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, OrderCancelRequest& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case ClOrdID::tag: if (!out.cl_ord_id.parse(v)) { return false; } break;
            case OrigClOrdID::tag: if (!out.orig_cl_ord_id.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
            case AckStyle::tag: if (!out.ack_style.parse(v)) { return false; } break;
            case MPIDFilter::tag: if (!out.mpidfilter.parse(v)) { return false; } break;
            case BulkAction::tag: if (!out.bulk_action.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode OrderCancelReplaceRequest body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const OrderCancelReplaceRequest& m, char* out) {
    char* p = out;
    p = detail::put(p, m.account);
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.exec_inst);
    p = detail::put(p, m.order_qty);
    p = detail::put(p, m.ord_type);
    p = detail::put(p, m.orig_cl_ord_id);
    p = detail::put(p, m.price);
    p = detail::put(p, m.side);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.time_in_force);
    p = detail::put(p, m.transact_time);
    p = detail::put(p, m.open_close);
    p = detail::put(p, m.security_type);
    p = detail::put(p, m.maturity_month_year);
    p = detail::put(p, m.put_or_call);
    p = detail::put(p, m.strike_price);
    p = detail::put(p, m.customer_or_firm);
    p = detail::put(p, m.maturity_day);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into OrderCancelReplaceRequest.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, OrderCancelReplaceRequest& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case Account::tag: if (!out.account.parse(v)) { return false; } break;
            case ClOrdID::tag: if (!out.cl_ord_id.parse(v)) { return false; } break;
            case ExecInst::tag: if (!out.exec_inst.parse(v)) { return false; } break;
            case OrderQty::tag: if (!out.order_qty.parse(v)) { return false; } break;
            case OrdType::tag: if (!out.ord_type.parse(v)) { return false; } break;
            case OrigClOrdID::tag: if (!out.orig_cl_ord_id.parse(v)) { return false; } break;
            case Price::tag: if (!out.price.parse(v)) { return false; } break;
            case Side::tag: if (!out.side.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case TimeInForce::tag: if (!out.time_in_force.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
            case OpenClose::tag: if (!out.open_close.parse(v)) { return false; } break;
            case SecurityType::tag: if (!out.security_type.parse(v)) { return false; } break;
            case MaturityMonthYear::tag: if (!out.maturity_month_year.parse(v)) { return false; } break;
            case PutOrCall::tag: if (!out.put_or_call.parse(v)) { return false; } break;
            case StrikePrice::tag: if (!out.strike_price.parse(v)) { return false; } break;
            case CustomerOrFirm::tag: if (!out.customer_or_firm.parse(v)) { return false; } break;
            case MaturityDay::tag: if (!out.maturity_day.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode OrderCancelReject body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const OrderCancelReject& m, char* out) {
    char* p = out;
    p = detail::put(p, m.account);
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.order_id);
    p = detail::put(p, m.ord_status);
    p = detail::put(p, m.orig_cl_ord_id);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.text);
    p = detail::put(p, m.transact_time);
    p = detail::put(p, m.client_id);
    p = detail::put(p, m.cxl_rej_response_to);
    p = detail::put(p, m.nanosecond_sending_time);
    p = detail::put(p, m.nanosecond_transact_time);
    p = detail::put(p, m.ack_style);
    p = detail::put(p, m.mpidfilter);
    p = detail::put(p, m.bulk_action);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into OrderCancelReject.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, OrderCancelReject& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case Account::tag: if (!out.account.parse(v)) { return false; } break;
            case ClOrdID::tag: if (!out.cl_ord_id.parse(v)) { return false; } break;
            case OrderID::tag: if (!out.order_id.parse(v)) { return false; } break;
            case OrdStatus::tag: if (!out.ord_status.parse(v)) { return false; } break;
            case OrigClOrdID::tag: if (!out.orig_cl_ord_id.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case Text::tag: if (!out.text.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
            case ClientID::tag: if (!out.client_id.parse(v)) { return false; } break;
            case CxlRejResponseTo::tag: if (!out.cxl_rej_response_to.parse(v)) { return false; } break;
            case NanosecondSendingTime::tag: if (!out.nanosecond_sending_time.parse(v)) { return false; } break;
            case NanosecondTransactTime::tag: if (!out.nanosecond_transact_time.parse(v)) { return false; } break;
            case AckStyle::tag: if (!out.ack_style.parse(v)) { return false; } break;
            case MPIDFilter::tag: if (!out.mpidfilter.parse(v)) { return false; } break;
            case BulkAction::tag: if (!out.bulk_action.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode ExecutionReport body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const ExecutionReport& m, char* out) {
    char* p = out;
    p = detail::put(p, m.transact_time);
    p = detail::put(p, m.nanosecond_sending_time);
    p = detail::put(p, m.nanosecond_transact_time);
    p = detail::put(p, m.exec_type);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into ExecutionReport.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, ExecutionReport& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
            case NanosecondSendingTime::tag: if (!out.nanosecond_sending_time.parse(v)) { return false; } break;
            case NanosecondTransactTime::tag: if (!out.nanosecond_transact_time.parse(v)) { return false; } break;
            case ExecType::tag: if (!out.exec_type.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode TradeBustCorrection body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const TradeBustCorrection& m, char* out) {
    char* p = out;
    p = detail::put(p, m.account);
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.exec_id);
    p = detail::put(p, m.exec_trans_type);
    p = detail::put(p, m.last_px);
    p = detail::put(p, m.last_qty);
    p = detail::put(p, m.order_id);
    p = detail::put(p, m.orig_time);
    p = detail::put(p, m.side);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.transact_time);
    p = detail::put(p, m.open_close);
    p = detail::put(p, m.client_id);
    p = detail::put(p, m.security_type);
    p = detail::put(p, m.maturity_month_year);
    p = detail::put(p, m.put_or_call);
    p = detail::put(p, m.strike_price);
    p = detail::put(p, m.customer_or_firm);
    p = detail::put(p, m.maturity_day);
    p = detail::put(p, m.contra_broker);
    p = detail::put(p, m.contra_trader);
    p = detail::put(p, m.clearing_firm);
    p = detail::put(p, m.clearing_account);
    p = detail::put(p, m.optional_data);
    p = detail::put(p, m.routing_firm_id);
    p = detail::put(p, m.trade_id);
    p = detail::put(p, m.trade_liquidity_indicator);
    p = detail::put(p, m.fee_code);
    p = detail::put(p, m.nanosecond_sending_time);
    p = detail::put(p, m.nanosecond_transact_time);
    p = detail::put(p, m.contra_customer_or_firm);
    p = detail::put(p, m.contra_clearing_account);
    p = detail::put(p, m.contra_open_close);
    p = detail::put(p, m.occid);
    p = detail::put(p, m.contra_occid);
    p = detail::put(p, m.trade_ref_id);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into TradeBustCorrection.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, TradeBustCorrection& out) {
    std::size_t i = 0;
    while (i < msg.size()) {
        std::uint32_t t = 0;
        auto r = std::from_chars(msg.data() + i, msg.data() + msg.size(), t);
        if (r.ec != std::errc{} || r.ptr == msg.data() + msg.size() || *r.ptr != '=') return false;
        std::size_t vs = static_cast<std::size_t>(r.ptr - msg.data()) + 1;
        std::size_t soh = msg.find('\x01', vs);
        if (soh == std::string_view::npos) return false;
        std::string_view v = msg.substr(vs, soh - vs);
        switch (t) {
            case Account::tag: if (!out.account.parse(v)) { return false; } break;
            case ClOrdID::tag: if (!out.cl_ord_id.parse(v)) { return false; } break;
            case ExecID::tag: if (!out.exec_id.parse(v)) { return false; } break;
            case ExecTransType::tag: if (!out.exec_trans_type.parse(v)) { return false; } break;
            case LastPx::tag: if (!out.last_px.parse(v)) { return false; } break;
            case LastQty::tag: if (!out.last_qty.parse(v)) { return false; } break;
            case OrderID::tag: if (!out.order_id.parse(v)) { return false; } break;
            case OrigTime::tag: if (!out.orig_time.parse(v)) { return false; } break;
            case Side::tag: if (!out.side.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
            case OpenClose::tag: if (!out.open_close.parse(v)) { return false; } break;
            case ClientID::tag: if (!out.client_id.parse(v)) { return false; } break;
            case SecurityType::tag: if (!out.security_type.parse(v)) { return false; } break;
            case MaturityMonthYear::tag: if (!out.maturity_month_year.parse(v)) { return false; } break;
            case PutOrCall::tag: if (!out.put_or_call.parse(v)) { return false; } break;
            case StrikePrice::tag: if (!out.strike_price.parse(v)) { return false; } break;
            case CustomerOrFirm::tag: if (!out.customer_or_firm.parse(v)) { return false; } break;
            case MaturityDay::tag: if (!out.maturity_day.parse(v)) { return false; } break;
            case ContraBroker::tag: if (!out.contra_broker.parse(v)) { return false; } break;
            case ContraTrader::tag: if (!out.contra_trader.parse(v)) { return false; } break;
            case ClearingFirm::tag: if (!out.clearing_firm.parse(v)) { return false; } break;
            case ClearingAccount::tag: if (!out.clearing_account.parse(v)) { return false; } break;
            case OptionalData::tag: if (!out.optional_data.parse(v)) { return false; } break;
            case RoutingFirmID::tag: if (!out.routing_firm_id.parse(v)) { return false; } break;
            case TradeID::tag: if (!out.trade_id.parse(v)) { return false; } break;
            case TradeLiquidityIndicator::tag: if (!out.trade_liquidity_indicator.parse(v)) { return false; } break;
            case FeeCode::tag: if (!out.fee_code.parse(v)) { return false; } break;
            case NanosecondSendingTime::tag: if (!out.nanosecond_sending_time.parse(v)) { return false; } break;
            case NanosecondTransactTime::tag: if (!out.nanosecond_transact_time.parse(v)) { return false; } break;
            case ContraCustomerOrFirm::tag: if (!out.contra_customer_or_firm.parse(v)) { return false; } break;
            case ContraClearingAccount::tag: if (!out.contra_clearing_account.parse(v)) { return false; } break;
            case ContraOpenClose::tag: if (!out.contra_open_close.parse(v)) { return false; } break;
            case OCCID::tag: if (!out.occid.parse(v)) { return false; } break;
            case ContraOCCID::tag: if (!out.contra_occid.parse(v)) { return false; } break;
            case TradeRefID::tag: if (!out.trade_ref_id.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

}
