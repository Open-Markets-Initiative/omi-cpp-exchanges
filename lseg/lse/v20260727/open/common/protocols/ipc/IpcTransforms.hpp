#pragma once

#include "protocols/marketdata/gtp/messages/application/SystemEventMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/InstrumentDirectoryMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/InstrumentStatusMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/AddOrderIncrementalMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/OrderDeleteMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/OrderModifyMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/TradeMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/StatisticsUpdateMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderbookPriceMessage.hpp"
#include "../marketdata/gtp/book/Book.hpp"
#include <type_traits>
#include <utility>
#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>
#include <cstdint>
#include <span>

namespace sim {

namespace ipc_ns = lseg::lse::matchingengine::ipc::v2026;

// Each instrument's Isin, as its listing states it.
inline std::string_view listing_isin(std::int32_t instrument) {
    if (instrument == 1) return "GB00BTK05J60";
    if (instrument == 4) return "GB00BTQGS779";
    if (instrument == 5) return "JE00BF5FX167";
    return {};
}

// Each instrument's Segment, as its listing states it.
inline std::string_view listing_segment(std::int32_t instrument) {
    if (instrument == 1) return "SET1";
    if (instrument == 4) return "SET1";
    if (instrument == 5) return "STMM";
    return {};
}

// Each instrument's Currency, as its listing states it.
inline std::string_view listing_currency(std::int32_t instrument) {
    if (instrument == 1) return "GBX";
    if (instrument == 4) return "EUR";
    if (instrument == 5) return "GBX";
    return {};
}

// One tick of a tick table: the table, its size, and the price (or quantity) it starts at.
struct Tick { std::int64_t table; std::int64_t size; std::int64_t start; };


// The instruments the venue lists, in the order it declares them.
inline constexpr std::int32_t listed_instruments[] = { 1, 4, 5 };

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// Nanoseconds since the Unix epoch as nanoseconds since midnight in a time zone.
inline std::uint64_t nanoseconds_since_midnight(std::uint64_t unix_nanoseconds, const std::chrono::time_zone* zone) {
    const auto local = zone->to_local(std::chrono::sys_time<std::chrono::nanoseconds>{ std::chrono::nanoseconds{ unix_nanoseconds } });
    return static_cast<std::uint64_t>((local - std::chrono::floor<std::chrono::days>(local)).count());
}

// Nanoseconds since midnight as text: the hours, minutes and seconds of a 24-hour clock, HHMMSS.
inline std::string time_of_day(std::uint64_t nanoseconds) {
    const std::uint64_t seconds = nanoseconds / 1000000000ULL;
    std::string text;
    for (const std::uint64_t part : { seconds / 3600, seconds / 60 % 60, seconds % 60 }) {
        text += static_cast<char>('0' + part / 10);
        text += static_cast<char>('0' + part % 10);
    }
    return text;
}

// The Europe/London time zone a timestamp is counted in.
inline const std::chrono::time_zone* london() {
    static const auto* zone = std::chrono::locate_zone("Europe/London");
    return zone;
}

// phase_announced_message -> gtp:system_event_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_start_of_day)
inline lseg::lse::level2incremental::gtp::v27_3::system_event_message to_gtp_start_of_day(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::system_event_message out{};
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>('O'));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    return out;
}

// phase_announced_message -> gtp:instrument_directory_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_instrument_directory)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_directory_message to_gtp_instrument_directory(const ipc_ns::phase_announced_message& m, std::int32_t instrument) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_directory_message out{};
    out.fields.instrument.set(static_cast<std::remove_cvref_t<decltype(out.fields.instrument.get().value())>>(instrument));
    out.fields.isin.set(listing_isin(instrument));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.segment.set(listing_segment(instrument));
    out.fields.currency.set(listing_currency(instrument));
    out.fields.timestamp.set(m.timestamp.get().value());
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_opening_call)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_opening_call(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('a'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_regular_trading)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_regular_trading(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('T'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_closing_call)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_closing_call(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('d'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_aesp_call)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_aesp_call(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('e'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(5));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_opening_extended)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_opening_extended(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('a'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(4));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.new_end_time.set(time_of_day(nanoseconds_since_midnight(m.phase_end.get().value(), london())));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_closing_extended)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_closing_extended(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('d'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(4));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.new_end_time.set(time_of_day(nanoseconds_since_midnight(m.phase_end.get().value(), london())));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_opening_extended_for_market_orders)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_opening_extended_for_market_orders(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('a'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(3));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.new_end_time.set(time_of_day(nanoseconds_since_midnight(m.phase_end.get().value(), london())));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_closing_extended_for_market_orders)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_closing_extended_for_market_orders(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('d'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(3));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.new_end_time.set(time_of_day(nanoseconds_since_midnight(m.phase_end.get().value(), london())));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_closing_crossing)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_closing_crossing(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('u'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_post_close)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_post_close(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('b'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    return out;
}

// phase_announced_message -> gtp:instrument_status_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_post_close_ended)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_post_close_ended(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('x'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    return out;
}

// phase_announced_message -> gtp:system_event_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_end_of_day)
inline lseg::lse::level2incremental::gtp::v27_3::system_event_message to_gtp_end_of_day(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::system_event_message out{};
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>('C'));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    return out;
}

// order_rested_message -> gtp:add_order_incremental_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_add_order)
inline lseg::lse::level2incremental::gtp::v27_3::add_order_incremental_message to_gtp_add_order(const ipc_ns::order_rested_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::add_order_incremental_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(0));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    if (const auto stated = m.side.get()) {
        out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>((*stated))));
    }
    else {
        out.fields.side.set(std::nullopt);
    }
    out.fields.size.set(static_cast<value_of<decltype(out.fields.size)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.price.set(m.price.get().value());
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// order_rested_message -> gtp:add_order_incremental_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_add_market_order)
inline lseg::lse::level2incremental::gtp::v27_3::add_order_incremental_message to_gtp_add_market_order(const ipc_ns::order_rested_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::add_order_incremental_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(0));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    if (const auto stated = m.side.get()) {
        out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>((*stated))));
    }
    else {
        out.fields.side.set(std::nullopt);
    }
    out.fields.size.set(static_cast<value_of<decltype(out.fields.size)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// order_canceled_message -> gtp:order_delete_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_order_delete)
inline lseg::lse::level2incremental::gtp::v27_3::order_delete_message to_gtp_order_delete(const ipc_ns::order_canceled_message& m, const sim::gtp::book::OrderDeleteReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_delete_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// order_eliminated_message -> gtp:order_delete_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_order_expired)
inline lseg::lse::level2incremental::gtp::v27_3::order_delete_message to_gtp_order_expired(const ipc_ns::order_eliminated_message& m, const sim::gtp::book::OrderDeleteReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_delete_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// order_replaced_message -> gtp:order_modify_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_amended_kept)
inline lseg::lse::level2incremental::gtp::v27_3::order_modify_message to_gtp_amended_kept(const ipc_ns::order_replaced_message& m, const sim::gtp::book::OrderModifyReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_modify_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_modify_flags.set(static_cast<value_of<decltype(out.fields.order_modify_flags)>>(1));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.new_quantity.set(static_cast<value_of<decltype(out.fields.new_quantity)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.new_price.set(m.price.get().value());
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// order_replaced_message -> gtp:order_modify_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_market_order_amended_kept)
inline lseg::lse::level2incremental::gtp::v27_3::order_modify_message to_gtp_market_order_amended_kept(const ipc_ns::order_replaced_message& m, const sim::gtp::book::OrderModifyReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_modify_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_modify_flags.set(static_cast<value_of<decltype(out.fields.order_modify_flags)>>(1));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.new_price.set(static_cast<value_of<decltype(out.fields.new_price)>>(0));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.new_quantity.set(static_cast<value_of<decltype(out.fields.new_quantity)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// order_replaced_message -> gtp:order_modify_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_amended_lost)
inline lseg::lse::level2incremental::gtp::v27_3::order_modify_message to_gtp_amended_lost(const ipc_ns::order_replaced_message& m, const sim::gtp::book::OrderModifyReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_modify_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_modify_flags.set(static_cast<value_of<decltype(out.fields.order_modify_flags)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.new_quantity.set(static_cast<value_of<decltype(out.fields.new_quantity)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.new_price.set(m.price.get().value());
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// order_replaced_message -> gtp:order_modify_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_market_order_amended_lost)
inline lseg::lse::level2incremental::gtp::v27_3::order_modify_message to_gtp_market_order_amended_lost(const ipc_ns::order_replaced_message& m, const sim::gtp::book::OrderModifyReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_modify_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_modify_flags.set(static_cast<value_of<decltype(out.fields.order_modify_flags)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.new_price.set(static_cast<value_of<decltype(out.fields.new_price)>>(0));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.new_quantity.set(static_cast<value_of<decltype(out.fields.new_quantity)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// order_replaced_message -> gtp:order_delete_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_amended_traded)
inline lseg::lse::level2incremental::gtp::v27_3::order_delete_message to_gtp_amended_traded(const ipc_ns::order_replaced_message& m, const sim::gtp::book::OrderDeleteReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_delete_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// trade_message -> gtp:trade_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_trade)
inline lseg::lse::level2incremental::gtp::v27_3::trade_message to_gtp_trade(const ipc_ns::trade_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::trade_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.venue_of_execution.set(static_cast<value_of<decltype(out.fields.venue_of_execution)>>(21));
    out.fields.trade_type.set(static_cast<value_of<decltype(out.fields.trade_type)>>(0));
    out.fields.hidden_execution_indicator.set(static_cast<value_of<decltype(out.fields.hidden_execution_indicator)>>(1));
    out.fields.trade_qualifier.set(static_cast<value_of<decltype(out.fields.trade_qualifier)>>(' '));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.transaction_time.set(m.timestamp.get().value());
    out.fields.executed_size.set(static_cast<value_of<decltype(out.fields.executed_size)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.price.set(m.price.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    return out;
}

// trade_message -> gtp:trade_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_closing_price_trade)
inline lseg::lse::level2incremental::gtp::v27_3::trade_message to_gtp_closing_price_trade(const ipc_ns::trade_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::trade_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.venue_of_execution.set(static_cast<value_of<decltype(out.fields.venue_of_execution)>>(21));
    out.fields.trade_type.set(static_cast<value_of<decltype(out.fields.trade_type)>>(0));
    out.fields.hidden_execution_indicator.set(static_cast<value_of<decltype(out.fields.hidden_execution_indicator)>>(1));
    out.fields.trade_qualifier.set(static_cast<value_of<decltype(out.fields.trade_qualifier)>>('C'));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.transaction_time.set(m.timestamp.get().value());
    out.fields.executed_size.set(static_cast<value_of<decltype(out.fields.executed_size)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.price.set(m.price.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    return out;
}

// cross_completed_message -> gtp:trade_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_auction_trade)
inline lseg::lse::level2incremental::gtp::v27_3::trade_message to_gtp_auction_trade(const ipc_ns::cross_completed_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::trade_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.venue_of_execution.set(static_cast<value_of<decltype(out.fields.venue_of_execution)>>(21));
    out.fields.trade_type.set(static_cast<value_of<decltype(out.fields.trade_type)>>(1));
    out.fields.hidden_execution_indicator.set(static_cast<value_of<decltype(out.fields.hidden_execution_indicator)>>(0));
    out.fields.trade_qualifier.set(static_cast<value_of<decltype(out.fields.trade_qualifier)>>(' '));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.transaction_time.set(m.timestamp.get().value());
    out.fields.executed_size.set(static_cast<value_of<decltype(out.fields.executed_size)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.price.set(m.price.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    out.fields.auction_type.set(static_cast<value_of<decltype(out.fields.auction_type)>>([](char value) { switch (value) { case 'O': return 'O'; case 'C': return 'C'; case 'A': return 'A'; default: return value; } }(static_cast<char>(m.cross.get().value()))));
    return out;
}

// trade_message -> gtp:order_delete_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_executed_whole)
inline lseg::lse::level2incremental::gtp::v27_3::order_delete_message to_gtp_executed_whole(const ipc_ns::trade_message& m, const sim::gtp::book::OrderExecuteReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_delete_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.resting_order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// trade_message -> gtp:order_modify_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_executed_part)
inline lseg::lse::level2incremental::gtp::v27_3::order_modify_message to_gtp_executed_part(const ipc_ns::trade_message& m, const sim::gtp::book::OrderExecuteReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_modify_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.new_quantity.set(static_cast<value_of<decltype(out.fields.new_quantity)>>((static_cast<std::uint64_t>(booked.order_remaining) * 100000000ULL)));
    out.fields.new_price.set(static_cast<value_of<decltype(out.fields.new_price)>>(booked.order_price));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_modify_flags.set(static_cast<value_of<decltype(out.fields.order_modify_flags)>>(1));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.resting_order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// trade_message -> gtp:order_delete_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_crossed_whole)
inline lseg::lse::level2incremental::gtp::v27_3::order_delete_message to_gtp_crossed_whole(const ipc_ns::trade_message& m, const sim::gtp::book::OrderExecuteReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_delete_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.aggressor_order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// trade_message -> gtp:order_modify_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_crossed_part)
inline lseg::lse::level2incremental::gtp::v27_3::order_modify_message to_gtp_crossed_part(const ipc_ns::trade_message& m, const sim::gtp::book::OrderExecuteReport& booked) {
    lseg::lse::level2incremental::gtp::v27_3::order_modify_message out{};
    out.fields.side.set(booked.order_side == sim::gtp::book::Side::Bid ? static_cast<value_of<decltype(out.fields.side)>>('B') : static_cast<value_of<decltype(out.fields.side)>>('S'));
    out.fields.new_quantity.set(static_cast<value_of<decltype(out.fields.new_quantity)>>((static_cast<std::uint64_t>(booked.order_remaining) * 100000000ULL)));
    out.fields.new_price.set(static_cast<value_of<decltype(out.fields.new_price)>>(booked.order_price));
    out.fields.previous_price.set(static_cast<value_of<decltype(out.fields.previous_price)>>(booked.order_price));
    out.fields.previous_quantity.set(static_cast<value_of<decltype(out.fields.previous_quantity)>>((static_cast<std::uint64_t>(booked.order_qty) * 100000000ULL)));
    out.fields.order_modify_flags.set(static_cast<value_of<decltype(out.fields.order_modify_flags)>>(1));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.order_id.set(m.aggressor_order_id.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.transaction_time.set(m.timestamp.get().value());
    return out;
}

// imbalance_indicated_message -> gtp:statistics_update_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_indicative)
inline lseg::lse::level2incremental::gtp::v27_3::statistics_update_message to_gtp_indicative(const ipc_ns::imbalance_indicated_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::statistics_update_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.statistic_type.set(static_cast<value_of<decltype(out.fields.statistic_type)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.statistic_price.set(m.price.get().value());
    out.fields.statistic_size.set(static_cast<value_of<decltype(out.fields.statistic_size)>>((static_cast<std::int64_t>(m.paired_quantity.get().value()) * 100000000LL)));
    out.fields.auction_type.set(static_cast<value_of<decltype(out.fields.auction_type)>>(static_cast<char>(m.cross.get().value())));
    out.fields.imbalance_quantity.set(static_cast<value_of<decltype(out.fields.imbalance_quantity)>>((static_cast<std::int64_t>(m.imbalance_quantity.get().value()) * 100000000LL)));
    out.fields.auction_info.set(static_cast<value_of<decltype(out.fields.auction_info)>>(static_cast<char>(m.imbalance_direction.get().value())));
    return out;
}

// imbalance_indicated_message -> gtp:statistics_update_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_indicative_none)
inline lseg::lse::level2incremental::gtp::v27_3::statistics_update_message to_gtp_indicative_none(const ipc_ns::imbalance_indicated_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::statistics_update_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.statistic_type.set(static_cast<value_of<decltype(out.fields.statistic_type)>>(1));
    out.fields.statistic_price.set(static_cast<value_of<decltype(out.fields.statistic_price)>>(0));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.statistic_size.set(static_cast<value_of<decltype(out.fields.statistic_size)>>((static_cast<std::int64_t>(m.paired_quantity.get().value()) * 100000000LL)));
    out.fields.auction_type.set(static_cast<value_of<decltype(out.fields.auction_type)>>(static_cast<char>(m.cross.get().value())));
    out.fields.imbalance_quantity.set(static_cast<value_of<decltype(out.fields.imbalance_quantity)>>((static_cast<std::int64_t>(m.imbalance_quantity.get().value()) * 100000000LL)));
    out.fields.auction_info.set(static_cast<value_of<decltype(out.fields.auction_info)>>(static_cast<char>(m.imbalance_direction.get().value())));
    return out;
}

// orderbook_price_message -> gtp:statistics_update_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_opening_price)
inline lseg::lse::level2incremental::gtp::v27_3::statistics_update_message to_gtp_opening_price(const ipc_ns::orderbook_price_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::statistics_update_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.statistic_type.set(static_cast<value_of<decltype(out.fields.statistic_type)>>(2));
    out.fields.statistic_size.set(static_cast<value_of<decltype(out.fields.statistic_size)>>(0));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.statistic_price.set(m.price.get().value());
    out.fields.opening_closing_price_indicator.set(static_cast<value_of<decltype(out.fields.opening_closing_price_indicator)>>(static_cast<char>(m.price_source.get().value())));
    return out;
}

// orderbook_price_message -> gtp:statistics_update_message  (Lse.Open.v20260727.Ipc.Transforms.xml: gtp_closing_price)
inline lseg::lse::level2incremental::gtp::v27_3::statistics_update_message to_gtp_closing_price(const ipc_ns::orderbook_price_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::statistics_update_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.statistic_type.set(static_cast<value_of<decltype(out.fields.statistic_type)>>(3));
    out.fields.statistic_size.set(static_cast<value_of<decltype(out.fields.statistic_size)>>(0));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.statistic_price.set(m.price.get().value());
    out.fields.opening_closing_price_indicator.set(static_cast<value_of<decltype(out.fields.opening_closing_price_indicator)>>(static_cast<char>(m.price_source.get().value())));
    return out;
}

}
