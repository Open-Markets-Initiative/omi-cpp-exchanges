#pragma once

#include "protocols/marketdata/totalview/messages/application/SystemEventMessage.hpp"
#include "protocols/marketdata/totalview/messages/application/StockDirectoryMessage.hpp"
#include "protocols/marketdata/totalview/messages/application/AddOrderNoMpidAttributionMessage.hpp"
#include "protocols/marketdata/totalview/messages/application/OrderDeleteMessage.hpp"
#include "protocols/marketdata/totalview/messages/application/OrderExecutedMessage.hpp"
#include "protocols/marketdata/totalview/messages/application/OrderReplaceMessage.hpp"
#include "protocols/ipc/structs/PhaseAnnouncedMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include <type_traits>
#include <utility>
#include <chrono>
#include <cstdint>
#include <string_view>
#include <cstdint>
#include <cstdint>
#include <span>

namespace sim {

namespace ipc_ns = nasdaq::nsmequities::basicmatchingengine::ipc::v2026;

// Each instrument's MarketCategory, as its listing states it.
inline std::string_view listing_marketcategory(std::string_view instrument) {
    if (instrument == "ZVZZT") return "G";
    return {};
}

// Each instrument's FinancialStatus, as its listing states it.
inline std::string_view listing_financialstatus(std::string_view instrument) {
    if (instrument == "ZVZZT") return "N";
    return {};
}

// Each instrument's Rules/RoundLot, as its listing states it.
inline std::int64_t listing_rulesroundlot_number(std::string_view instrument) {
    if (instrument == "ZVZZT") return std::int64_t{100};
    return {};
}

// Each instrument's RoundLotsOnly, as its listing states it.
inline std::string_view listing_roundlotsonly(std::string_view instrument) {
    if (instrument == "ZVZZT") return "N";
    return {};
}

// Each instrument's IssueClassification, as its listing states it.
inline std::string_view listing_issueclassification(std::string_view instrument) {
    if (instrument == "ZVZZT") return "W";
    return {};
}

// Each instrument's IssueSubType, as its listing states it.
inline std::string_view listing_issuesubtype(std::string_view instrument) {
    if (instrument == "ZVZZT") return "Z";
    return {};
}

// Each instrument's Authenticity, as its listing states it.
inline std::string_view listing_authenticity(std::string_view instrument) {
    if (instrument == "ZVZZT") return "T";
    return {};
}

// Each instrument's ShortSaleThreshold, as its listing states it.
inline std::string_view listing_shortsalethreshold(std::string_view instrument) {
    if (instrument == "ZVZZT") return "N";
    return {};
}

// Each instrument's IpoFlag, as its listing states it.
inline std::string_view listing_ipoflag(std::string_view instrument) {
    if (instrument == "ZVZZT") return "N";
    return {};
}

// Each instrument's LuldTier, as its listing states it.
inline std::string_view listing_luldtier(std::string_view instrument) {
    if (instrument == "ZVZZT") return "2";
    return {};
}

// Each instrument's EtpFlag, as its listing states it.
inline std::string_view listing_etpflag(std::string_view instrument) {
    if (instrument == "ZVZZT") return "N";
    return {};
}

// Each instrument's EtpLeverage, as its listing states it.
inline std::int64_t listing_etpleverage_number(std::string_view instrument) {
    if (instrument == "ZVZZT") return std::int64_t{0};
    return {};
}

// Each instrument's Inverse, as its listing states it.
inline std::string_view listing_inverse(std::string_view instrument) {
    if (instrument == "ZVZZT") return "N";
    return {};
}

// The number a feed identifies each instrument by, as the venue declares it.
inline std::int64_t locate_of(std::string_view instrument) {
    if (instrument == "ZVZZT") return 13167;
    return {};
}

// One tick of a tick table: the table, its size, and the price (or quantity) it starts at.
struct Tick { std::int64_t table; std::int64_t size; std::int64_t start; };


// The instruments the venue lists, in the order it declares them.
inline constexpr std::string_view listed_instruments[] = { "ZVZZT" };

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// Nanoseconds since the Unix epoch as nanoseconds since midnight in a time zone.
inline std::uint64_t nanoseconds_since_midnight(std::uint64_t unix_nanoseconds, const std::chrono::time_zone* zone) {
    const auto local = zone->to_local(std::chrono::sys_time<std::chrono::nanoseconds>{ std::chrono::nanoseconds{ unix_nanoseconds } });
    return static_cast<std::uint64_t>((local - std::chrono::floor<std::chrono::days>(local)).count());
}

// The America/New_York time zone a timestamp is counted in.
inline const std::chrono::time_zone* new_york() {
    static const auto* zone = std::chrono::locate_zone("America/New_York");
    return zone;
}

// phase_announced_message -> totalview:system_event_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_start_of_messages)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message to_totalview_start_of_messages(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:stock_directory_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_stock_directory)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_directory_message to_totalview_stock_directory(const ipc_ns::phase_announced_message& m, std::string_view instrument) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_directory_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(locate_of(instrument)));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.stock.set(instrument);
    out.fields.market_category.set(static_cast<std::remove_cvref_t<decltype(out.fields.market_category.get().value())>>(listing_marketcategory(instrument).empty() ? ' ' : listing_marketcategory(instrument).front()));
    out.fields.financial_status_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.financial_status_indicator.get().value())>>(listing_financialstatus(instrument).empty() ? ' ' : listing_financialstatus(instrument).front()));
    out.fields.round_lot_size.set(static_cast<std::remove_cvref_t<decltype(out.fields.round_lot_size.get().value())>>(listing_rulesroundlot_number(instrument)));
    out.fields.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(out.fields.round_lots_only.get().value())>>(listing_roundlotsonly(instrument).empty() ? ' ' : listing_roundlotsonly(instrument).front()));
    out.fields.issue_classification.set(static_cast<std::remove_cvref_t<decltype(out.fields.issue_classification.get().value())>>(listing_issueclassification(instrument).empty() ? ' ' : listing_issueclassification(instrument).front()));
    out.fields.issue_sub_type.set(listing_issuesubtype(instrument));
    out.fields.authenticity.set(static_cast<std::remove_cvref_t<decltype(out.fields.authenticity.get().value())>>(listing_authenticity(instrument).empty() ? ' ' : listing_authenticity(instrument).front()));
    out.fields.short_sale_threshold_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.short_sale_threshold_indicator.get().value())>>(listing_shortsalethreshold(instrument).empty() ? ' ' : listing_shortsalethreshold(instrument).front()));
    out.fields.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(out.fields.ipo_flag.get().value())>>(listing_ipoflag(instrument).empty() ? ' ' : listing_ipoflag(instrument).front()));
    out.fields.luld_reference_price_tier.set(static_cast<std::remove_cvref_t<decltype(out.fields.luld_reference_price_tier.get().value())>>(listing_luldtier(instrument).empty() ? ' ' : listing_luldtier(instrument).front()));
    out.fields.etp_flag.set(static_cast<std::remove_cvref_t<decltype(out.fields.etp_flag.get().value())>>(listing_etpflag(instrument).empty() ? ' ' : listing_etpflag(instrument).front()));
    out.fields.etp_leverage_factor.set(static_cast<std::remove_cvref_t<decltype(out.fields.etp_leverage_factor.get().value())>>(listing_etpleverage_number(instrument)));
    out.fields.inverse_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.inverse_indicator.get().value())>>(listing_inverse(instrument).empty() ? ' ' : listing_inverse(instrument).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:system_event_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_start_of_system_hours)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message to_totalview_start_of_system_hours(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>('S'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:system_event_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_start_of_market_hours)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message to_totalview_start_of_market_hours(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>('Q'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// order_rested_message -> totalview:add_order_no_mpid_attribution_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_add_order)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message to_totalview_add_order(const ipc_ns::order_rested_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.side.get().value())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// trade_message -> totalview:order_delete_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_replaced_traded)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_replaced_traded(const ipc_ns::trade_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.replaced_order_id.get().value());
    return out;
}

// trade_message -> totalview:order_executed_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_order_executed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_message to_totalview_order_executed(const ipc_ns::trade_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.resting_order_id.get().value());
    out.fields.executed_shares.set(m.quantity.get().value());
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// order_canceled_message -> totalview:order_delete_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_order_delete)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_delete(const ipc_ns::order_canceled_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> totalview:order_replace_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_order_replace)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message to_totalview_order_replace(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.original_order_reference_number.set(m.order_id.get().value());
    out.fields.new_order_reference_number.set(m.replacement_id.get().value());
    out.fields.shares.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// order_replaced_message -> totalview:order_delete_message  (NsmEquities.Basic.Ipc.Transforms.xml: totalview_order_replaced_away)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_replaced_away(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

}
