#pragma once

#include "protocols/marketdata/gtp/messages/application/SystemEventMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/InstrumentDirectoryMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/InstrumentStatusMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/AddOrderIncrementalMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/OrderDeleteMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/OrderModifyMessage.hpp"
#include "protocols/marketdata/gtp/messages/application/TradeMessage.hpp"
#include "protocols/ipc/structs/PhaseAnnouncedMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "../marketdata/gtp/book/Book.hpp"
#include <type_traits>
#include <utility>
#include <string_view>
#include <cstdint>
#include <span>

namespace sim {

namespace ipc_ns = lseg::lse::basicmatchingengine::ipc::v2026;

// Each instrument's Isin, as its listing states it.
inline std::string_view listing_isin(std::int32_t instrument) {
    if (instrument == 1) return "GB00BTK05J60";
    return {};
}

// Each instrument's Segment, as its listing states it.
inline std::string_view listing_segment(std::int32_t instrument) {
    if (instrument == 1) return "SET1";
    return {};
}

// Each instrument's Currency, as its listing states it.
inline std::string_view listing_currency(std::int32_t instrument) {
    if (instrument == 1) return "GBX";
    return {};
}

// One tick of a tick table: the table, its size, and the price (or quantity) it starts at.
struct Tick { std::int64_t table; std::int64_t size; std::int64_t start; };


// The instruments the venue lists, in the order it declares them.
inline constexpr std::int32_t listed_instruments[] = { 1 };

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// phase_announced_message -> gtp:system_event_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_start_of_day)
inline lseg::lse::level2incremental::gtp::v27_3::system_event_message to_gtp_start_of_day(const ipc_ns::phase_announced_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::system_event_message out{};
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>('O'));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    return out;
}

// phase_announced_message -> gtp:instrument_directory_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_instrument_directory)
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

// phase_announced_message -> gtp:instrument_status_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_regular_trading)
inline lseg::lse::level2incremental::gtp::v27_3::instrument_status_message to_gtp_regular_trading(const ipc_ns::phase_announced_message& m, std::int32_t instrument) {
    lseg::lse::level2incremental::gtp::v27_3::instrument_status_message out{};
    out.fields.instrument.set(static_cast<std::remove_cvref_t<decltype(out.fields.instrument.get().value())>>(instrument));
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('T'));
    out.fields.session_change_reason.set(static_cast<value_of<decltype(out.fields.session_change_reason)>>(0));
    out.fields.order_book_type.set(static_cast<value_of<decltype(out.fields.order_book_type)>>(3));
    out.fields.timestamp.set(m.timestamp.get().value());
    return out;
}

// order_rested_message -> gtp:add_order_incremental_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_add_order)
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

// order_canceled_message -> gtp:order_delete_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_order_delete)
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

// order_eliminated_message -> gtp:order_delete_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_order_expired)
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

// order_replaced_message -> gtp:order_modify_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_amended_kept)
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

// order_replaced_message -> gtp:order_modify_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_amended_lost)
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

// order_replaced_message -> gtp:order_delete_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_amended_traded)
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

// trade_message -> gtp:trade_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_trade)
inline lseg::lse::level2incremental::gtp::v27_3::trade_message to_gtp_trade(const ipc_ns::trade_message& m) {
    lseg::lse::level2incremental::gtp::v27_3::trade_message out{};
    out.fields.source_venue.set(static_cast<value_of<decltype(out.fields.source_venue)>>(1));
    out.fields.venue_of_execution.set(static_cast<value_of<decltype(out.fields.venue_of_execution)>>(21));
    out.fields.trade_type.set(static_cast<value_of<decltype(out.fields.trade_type)>>(0));
    out.fields.hidden_execution_indicator.set(static_cast<value_of<decltype(out.fields.hidden_execution_indicator)>>(1));
    out.fields.timestamp.set(m.timestamp.get().value());
    out.fields.transaction_time.set(m.timestamp.get().value());
    out.fields.executed_size.set(static_cast<value_of<decltype(out.fields.executed_size)>>((static_cast<std::uint64_t>(m.quantity.get().value()) * 100000000ULL)));
    out.fields.instrument.set(static_cast<value_of<decltype(out.fields.instrument)>>(m.instrument_id.get().value()));
    out.fields.price.set(m.price.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    return out;
}

// trade_message -> gtp:order_delete_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_executed_whole)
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

// trade_message -> gtp:order_modify_message  (Lse.Basic.v20260727.Ipc.Transforms.xml: gtp_executed_part)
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

}
