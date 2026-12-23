#pragma once

#include <cstdint>
#include "external/mdp3-sbe/v1.13/messages/application/MdInstrumentDefinitionSpread.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/MdInstrumentDefinitionFuture.hpp"
#include "PacketPublisher.hpp"

namespace sim::fxfutures {

namespace mdp3 = ::cme::mdp3::v13;

// Cme Globex's instrument definitions for one channel: each instrument it carries, defined as Cme
// defines it, published through the channel's packet publisher as one event.
template <typename Publisher>
class Mdp3Definitions {
public:
    explicit Mdp3Definitions(Publisher& publisher) : publisher_(publisher) {}

    // Every instrument the channel carries, defined: once, with the book.
    void publish() {
        define_37056({}, false);
        define_255498({}, false);
        define_42009092({}, false);
        publisher_.flush();
    }

    // One round of the definition loop: every instrument, each saying how many the loop holds.
    void replay() {
        publisher_.restart();   // each round begins at MsgSeqNum 1, as Cme's Instrument Recovery says a client starts there
        define_37056(3u, true);
        define_255498(3u, true);
        define_42009092(3u, true);
        publisher_.flush();
    }

    // The channel's startup: every instrument defined on its incremental feed before any book of it, continuing its
    // sequence - futures, then options, then spreads - one to a packet, as one event its last definition ends.
    void startup() {
        define_255498({}, false);
        publisher_.flush();
        define_42009092({}, false);
        publisher_.flush();
        define_37056({}, false, true);
        publisher_.flush();
    }

private:
    // 6SH7-6SZ6, as Cme defines it.
    void define_37056(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_spread out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536978000137000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(314));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(88));
        out.fields.underlying_product_optional.set(static_cast<typename mdp3::underlying_product_optional::result_type>(4));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("6S");
        out.fields.asset.set("6S");
        out.fields.symbol.set("6SH7-6SZ6");
        out.fields.security_id.set(static_cast<std::int32_t>(37056));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FMCXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.security_sub_type.set("SD");
        out.fields.user_defined_instrument.set('N');
        out.fields.match_algorithm.set('C');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(9999));
        out.fields.min_price_increment_optional_ex.set(static_cast<typename mdp3::min_price_increment_optional_ex::result_type>(500000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(100000));
        out.fields.unit_of_measure.set("CHF");
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(136000000000));
        out.fields.settl_price_type.set(3);
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(10000000000));
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(251914224655777907));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1647293400000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1797261360000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(10)).end_feed_types().start_inst_attrib().inst_attrib_value(271375).end_inst_attrib().start_lot_type_rules().end_lot_type_rules().start_legs().leg_security_id(static_cast<std::int32_t>(9898)).leg_side(mdp3::leg_side::enum_type::buy_side).leg_ratio_qty(static_cast<std::int8_t>(1)).leg_option_delta({}).leg_security_id(static_cast<std::int32_t>(4977)).leg_side(mdp3::leg_side::enum_type::sell_side).leg_ratio_qty(static_cast<std::int8_t>(1)).leg_option_delta({}).end_legs();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // 6LZ6, as Cme defines it.
    void define_255498(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_future out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536977000887000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(314));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(88));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(4));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("6L");
        out.fields.asset.set("6L");
        out.fields.symbol.set("6LZ6");
        out.fields.security_id.set(static_cast<std::int32_t>(255498));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FFCXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.match_algorithm.set('F');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(5000));
        out.fields.min_price_increment_ex.set(static_cast<std::int64_t>(500000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(100000));
        out.fields.unit_of_measure.set("BRL");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(100000000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(1822000000000));
        out.fields.settl_price_type.set(3);
        out.fields.open_interest_qty.set(static_cast<typename mdp3::open_interest_qty::result_type>(118221));
        out.fields.cleared_volume.set(static_cast<typename mdp3::cleared_volume::result_type>(65449));
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(500000000));
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(30000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(5000000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(342856483024287));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1638311400000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1796051700000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(10)).end_feed_types().start_inst_attrib().inst_attrib_value(270351).end_inst_attrib().start_lot_type_rules().end_lot_type_rules();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // ZYSIZ6, as Cme defines it.
    void define_42009092(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_future out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536977000737000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(314));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(88));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(4));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("01");
        out.fields.asset.set("ZYSI");
        out.fields.symbol.set("ZYSIZ6");
        out.fields.security_id.set(static_cast<std::int32_t>(42009092));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FFCXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.match_algorithm.set('K');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(2500));
        out.fields.min_price_increment_ex.set(static_cast<std::int64_t>(1000000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(10000000));
        out.fields.unit_of_measure.set("INR");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(5000000000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(10443000000000));
        out.fields.settl_price_type.set(3);
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(1000000000));
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(60000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(5000000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(255585912119627983));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1735338600000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1798525800000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(10)).end_feed_types().start_inst_attrib().inst_attrib_value(270415).end_inst_attrib().start_lot_type_rules().end_lot_type_rules();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    Publisher& publisher_;
};

}
