#pragma once

#include <cstdint>
#include "external/mdp3-sbe/v1.13/messages/application/MdInstrumentDefinitionFuture.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/MdInstrumentDefinitionSpread.hpp"
#include "PacketPublisher.hpp"

namespace sim::rates {

namespace mdp3 = ::cme::mdp3::v13;

// Cme Globex's instrument definitions for one channel: each instrument it carries, defined as Cme
// defines it, published through the channel's packet publisher as one event.
template <typename Publisher>
class Mdp3Definitions {
public:
    explicit Mdp3Definitions(Publisher& publisher) : publisher_(publisher) {}

    // Every instrument the channel carries, defined: once, with the book.
    void publish() {
        define_254052({}, false);
        define_29807({}, false);
        publisher_.flush();
    }

    // One round of the definition loop: every instrument, each saying how many the loop holds.
    void replay() {
        publisher_.restart();   // each round begins at MsgSeqNum 1, as Cme's Instrument Recovery says a client starts there
        define_254052(2u, true);
        define_29807(2u, true);
        publisher_.flush();
    }

    // The channel's startup: every instrument defined on its incremental feed before any book of it, continuing its
    // sequence - futures, then options, then spreads - one to a packet, as one event its last definition ends.
    void startup() {
        define_254052({}, false);
        publisher_.flush();
        define_29807({}, false, true);
        publisher_.flush();
    }

private:
    // SR3Z6, as Cme defines it.
    void define_254052(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_future out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536629000665000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(312));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(82));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(14));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("SS");
        out.fields.asset.set("SR3");
        out.fields.symbol.set("SR3Z6");
        out.fields.security_id.set(static_cast<std::int32_t>(254052));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FFDXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.match_algorithm.set('A');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(50000));
        out.fields.min_price_increment_ex.set(static_cast<std::int64_t>(500000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(10000000));
        out.fields.unit_of_measure.set("USD");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(2500000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(9587000000000));
        out.fields.settl_price_type.set(3);
        out.fields.open_interest_qty.set(static_cast<typename mdp3::open_interest_qty::result_type>(1665661));
        out.fields.cleared_volume.set(static_cast<typename mdp3::cleared_volume::result_type>(680594));
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(250000000));
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(10000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(12500000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(1145138426012140198));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1569619800000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1805230800000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(5)).md_feed_type("GBI").market_depth(static_cast<std::int8_t>(2)).end_feed_types().start_inst_attrib().inst_attrib_value(794639).end_inst_attrib().start_lot_type_rules().end_lot_type_rules();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // SR3:AB 01Y Z6, as Cme defines it.
    void define_29807(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_spread out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536630000265000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(312));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(82));
        out.fields.underlying_product_optional.set(static_cast<typename mdp3::underlying_product_optional::result_type>(14));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("SS");
        out.fields.asset.set("SR3");
        out.fields.symbol.set("SR3:AB 01Y Z6");
        out.fields.security_id.set(static_cast<std::int32_t>(29807));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FMDXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.security_sub_type.set("AB");
        out.fields.user_defined_instrument.set('N');
        out.fields.match_algorithm.set('T');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(30000));
        out.fields.min_price_increment_optional_ex.set(static_cast<typename mdp3::min_price_increment_optional_ex::result_type>(250000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(10000000));
        out.fields.unit_of_measure.set("CTRCT");
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(9565000000000));
        out.fields.settl_price_type.set(3);
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(10000000000));
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(628182367628765533));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1569619800000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1805230800000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(5)).md_feed_type("GBI").market_depth(static_cast<std::int8_t>(2)).end_feed_types().start_inst_attrib().inst_attrib_value(795671).end_inst_attrib().start_lot_type_rules().end_lot_type_rules().start_legs().leg_security_id(static_cast<std::int32_t>(254052)).leg_side(mdp3::leg_side::enum_type::buy_side).leg_ratio_qty(static_cast<std::int8_t>(1)).leg_option_delta({}).leg_security_id(static_cast<std::int32_t>(254041)).leg_side(mdp3::leg_side::enum_type::buy_side).leg_ratio_qty(static_cast<std::int8_t>(1)).leg_option_delta({}).leg_security_id(static_cast<std::int32_t>(254039)).leg_side(mdp3::leg_side::enum_type::buy_side).leg_ratio_qty(static_cast<std::int8_t>(1)).leg_option_delta({}).leg_security_id(static_cast<std::int32_t>(254043)).leg_side(mdp3::leg_side::enum_type::buy_side).leg_ratio_qty(static_cast<std::int8_t>(1)).leg_option_delta({}).end_legs();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    Publisher& publisher_;
};

}
