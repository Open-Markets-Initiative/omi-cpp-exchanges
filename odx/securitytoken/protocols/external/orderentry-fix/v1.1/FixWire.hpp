#pragma once

#include <cstddef>
#include <cstdint>
#include <charconv>
#include <cstdio>
#include <cstring>
#include <string_view>
#include "FixTags.hpp"
#include "messages/session/Logon.hpp"
#include "messages/session/Heartbeat.hpp"
#include "messages/session/TestRequest.hpp"
#include "messages/session/ResendRequest.hpp"
#include "messages/session/Reject.hpp"
#include "messages/session/SequenceReset.hpp"
#include "messages/session/Logout.hpp"
#include "messages/application/NewOrderSingle.hpp"
#include "messages/application/OrderCancelRequest.hpp"
#include "messages/application/OrderCancelReplaceRequest.hpp"
#include "messages/application/OrderCancelReject.hpp"
#include "messages/application/ExecutionReport.hpp"
#include "messages/application/BusinessMessageReject.hpp"
#include "messages/application/TradingSessionStatus.hpp"

namespace odxsecuritytoken::order_entry {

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
    p = detail::put(p, m.encrypt_method);
    p = detail::put(p, m.heart_bt_int);
    p = detail::put(p, m.reset_seq_num_flag);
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
            case EncryptMethod::tag: if (!out.encrypt_method.parse(v)) { return false; } break;
            case HeartBtInt::tag: if (!out.heart_bt_int.parse(v)) { return false; } break;
            case ResetSeqNumFlag::tag: if (!out.reset_seq_num_flag.parse(v)) { return false; } break;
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

// Encode Reject body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const Reject& m, char* out) {
    char* p = out;
    p = detail::put(p, m.ref_seq_num);
    p = detail::put(p, m.text);
    p = detail::put(p, m.ref_tag_id);
    p = detail::put(p, m.ref_msg_type);
    p = detail::put(p, m.session_reject_reason);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into Reject.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, Reject& out) {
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
            case RefTagID::tag: if (!out.ref_tag_id.parse(v)) { return false; } break;
            case RefMsgType::tag: if (!out.ref_msg_type.parse(v)) { return false; } break;
            case SessionRejectReason::tag: if (!out.session_reject_reason.parse(v)) { return false; } break;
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
    p = detail::put(p, m.new_seq_no);
    p = detail::put(p, m.gap_fill_flag);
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
            case NewSeqNo::tag: if (!out.new_seq_no.parse(v)) { return false; } break;
            case GapFillFlag::tag: if (!out.gap_fill_flag.parse(v)) { return false; } break;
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

// Encode NewOrderSingle body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const NewOrderSingle& m, char* out) {
    char* p = out;
    p = detail::put(p, m.account);
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.handl_inst);
    p = detail::put(p, m.idsource);
    p = detail::put(p, m.order_qty);
    p = detail::put(p, m.ord_type);
    p = detail::put(p, m.price);
    p = detail::put(p, m.rule80_a);
    p = detail::put(p, m.security_id);
    p = detail::put(p, m.side);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.time_in_force);
    p = detail::put(p, m.transact_time);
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
            case HandlInst::tag: if (!out.handl_inst.parse(v)) { return false; } break;
            case IDSource::tag: if (!out.idsource.parse(v)) { return false; } break;
            case OrderQty::tag: if (!out.order_qty.parse(v)) { return false; } break;
            case OrdType::tag: if (!out.ord_type.parse(v)) { return false; } break;
            case Price::tag: if (!out.price.parse(v)) { return false; } break;
            case Rule80A::tag: if (!out.rule80_a.parse(v)) { return false; } break;
            case SecurityID::tag: if (!out.security_id.parse(v)) { return false; } break;
            case Side::tag: if (!out.side.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case TimeInForce::tag: if (!out.time_in_force.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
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
    p = detail::put(p, m.order_qty);
    p = detail::put(p, m.orig_cl_ord_id);
    p = detail::put(p, m.side);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.transact_time);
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
            case OrderQty::tag: if (!out.order_qty.parse(v)) { return false; } break;
            case OrigClOrdID::tag: if (!out.orig_cl_ord_id.parse(v)) { return false; } break;
            case Side::tag: if (!out.side.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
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
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.handl_inst);
    p = detail::put(p, m.order_qty);
    p = detail::put(p, m.ord_type);
    p = detail::put(p, m.orig_cl_ord_id);
    p = detail::put(p, m.price);
    p = detail::put(p, m.rule80_a);
    p = detail::put(p, m.side);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.time_in_force);
    p = detail::put(p, m.transact_time);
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
            case ClOrdID::tag: if (!out.cl_ord_id.parse(v)) { return false; } break;
            case HandlInst::tag: if (!out.handl_inst.parse(v)) { return false; } break;
            case OrderQty::tag: if (!out.order_qty.parse(v)) { return false; } break;
            case OrdType::tag: if (!out.ord_type.parse(v)) { return false; } break;
            case OrigClOrdID::tag: if (!out.orig_cl_ord_id.parse(v)) { return false; } break;
            case Price::tag: if (!out.price.parse(v)) { return false; } break;
            case Rule80A::tag: if (!out.rule80_a.parse(v)) { return false; } break;
            case Side::tag: if (!out.side.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case TimeInForce::tag: if (!out.time_in_force.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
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
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.order_id);
    p = detail::put(p, m.ord_status);
    p = detail::put(p, m.orig_cl_ord_id);
    p = detail::put(p, m.text);
    p = detail::put(p, m.cxl_rej_reason);
    p = detail::put(p, m.cxl_rej_response_to);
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
            case ClOrdID::tag: if (!out.cl_ord_id.parse(v)) { return false; } break;
            case OrderID::tag: if (!out.order_id.parse(v)) { return false; } break;
            case OrdStatus::tag: if (!out.ord_status.parse(v)) { return false; } break;
            case OrigClOrdID::tag: if (!out.orig_cl_ord_id.parse(v)) { return false; } break;
            case Text::tag: if (!out.text.parse(v)) { return false; } break;
            case CxlRejReason::tag: if (!out.cxl_rej_reason.parse(v)) { return false; } break;
            case CxlRejResponseTo::tag: if (!out.cxl_rej_response_to.parse(v)) { return false; } break;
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
    p = detail::put(p, m.account);
    p = detail::put(p, m.avg_px);
    p = detail::put(p, m.cl_ord_id);
    p = detail::put(p, m.cum_qty);
    p = detail::put(p, m.exec_id);
    p = detail::put(p, m.exec_trans_type);
    p = detail::put(p, m.last_px);
    p = detail::put(p, m.last_shares);
    p = detail::put(p, m.order_id);
    p = detail::put(p, m.order_qty);
    p = detail::put(p, m.ord_status);
    p = detail::put(p, m.ord_type);
    p = detail::put(p, m.orig_cl_ord_id);
    p = detail::put(p, m.price);
    p = detail::put(p, m.rule80_a);
    p = detail::put(p, m.side);
    p = detail::put(p, m.symbol);
    p = detail::put(p, m.text);
    p = detail::put(p, m.time_in_force);
    p = detail::put(p, m.transact_time);
    p = detail::put(p, m.ord_rej_reason);
    p = detail::put(p, m.exec_type);
    p = detail::put(p, m.leaves_qty);
    p = detail::put(p, m.exec_restatement_reason);
    p = detail::put(p, m.contra_broker);
    p = detail::put(p, m.trd_match_id);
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
            case Account::tag: if (!out.account.parse(v)) { return false; } break;
            case AvgPx::tag: if (!out.avg_px.parse(v)) { return false; } break;
            case ClOrdID::tag: if (!out.cl_ord_id.parse(v)) { return false; } break;
            case CumQty::tag: if (!out.cum_qty.parse(v)) { return false; } break;
            case ExecID::tag: if (!out.exec_id.parse(v)) { return false; } break;
            case ExecTransType::tag: if (!out.exec_trans_type.parse(v)) { return false; } break;
            case LastPx::tag: if (!out.last_px.parse(v)) { return false; } break;
            case LastShares::tag: if (!out.last_shares.parse(v)) { return false; } break;
            case OrderID::tag: if (!out.order_id.parse(v)) { return false; } break;
            case OrderQty::tag: if (!out.order_qty.parse(v)) { return false; } break;
            case OrdStatus::tag: if (!out.ord_status.parse(v)) { return false; } break;
            case OrdType::tag: if (!out.ord_type.parse(v)) { return false; } break;
            case OrigClOrdID::tag: if (!out.orig_cl_ord_id.parse(v)) { return false; } break;
            case Price::tag: if (!out.price.parse(v)) { return false; } break;
            case Rule80A::tag: if (!out.rule80_a.parse(v)) { return false; } break;
            case Side::tag: if (!out.side.parse(v)) { return false; } break;
            case Symbol::tag: if (!out.symbol.parse(v)) { return false; } break;
            case Text::tag: if (!out.text.parse(v)) { return false; } break;
            case TimeInForce::tag: if (!out.time_in_force.parse(v)) { return false; } break;
            case TransactTime::tag: if (!out.transact_time.parse(v)) { return false; } break;
            case OrdRejReason::tag: if (!out.ord_rej_reason.parse(v)) { return false; } break;
            case ExecType::tag: if (!out.exec_type.parse(v)) { return false; } break;
            case LeavesQty::tag: if (!out.leaves_qty.parse(v)) { return false; } break;
            case ExecRestatementReason::tag: if (!out.exec_restatement_reason.parse(v)) { return false; } break;
            case ContraBroker::tag: if (!out.contra_broker.parse(v)) { return false; } break;
            case TrdMatchID::tag: if (!out.trd_match_id.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode BusinessMessageReject body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const BusinessMessageReject& m, char* out) {
    char* p = out;
    p = detail::put(p, m.ref_seq_num);
    p = detail::put(p, m.text);
    p = detail::put(p, m.ref_msg_type);
    p = detail::put(p, m.business_reject_reason);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into BusinessMessageReject.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, BusinessMessageReject& out) {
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
            case RefMsgType::tag: if (!out.ref_msg_type.parse(v)) { return false; } break;
            case BusinessRejectReason::tag: if (!out.business_reject_reason.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

// Encode TradingSessionStatus body as tag=value (SOH-delimited).
// Returns bytes written.
inline std::size_t encode(const TradingSessionStatus& m, char* out) {
    char* p = out;
    p = detail::put(p, m.trading_session_id);
    p = detail::put(p, m.trad_ses_mode);
    p = detail::put(p, m.trad_ses_status);
    return static_cast<std::size_t>(p - out);
}

// Decode a tag=value body into TradingSessionStatus.
// Returns false on a malformed field.
inline bool decode(std::string_view msg, TradingSessionStatus& out) {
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
            case TradingSessionID::tag: if (!out.trading_session_id.parse(v)) { return false; } break;
            case TradSesMode::tag: if (!out.trad_ses_mode.parse(v)) { return false; } break;
            case TradSesStatus::tag: if (!out.trad_ses_status.parse(v)) { return false; } break;
            default: break;
        }
        i = soh + 1;
    }
    return true;
}

}
