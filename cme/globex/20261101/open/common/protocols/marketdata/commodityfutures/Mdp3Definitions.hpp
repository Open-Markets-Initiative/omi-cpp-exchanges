#pragma once

#include <cstdint>
#include "external/mdp3-sbe/v1.13/messages/application/MdInstrumentDefinitionFuture.hpp"
#include "PacketPublisher.hpp"

namespace sim::commodityfutures {

namespace mdp3 = ::cme::mdp3::v13;

// Cme Globex's instrument definitions for one channel: each instrument it carries, defined as Cme
// defines it, published through the channel's packet publisher as one event.
template <typename Publisher>
class Mdp3Definitions {
public:
    explicit Mdp3Definitions(Publisher& publisher) : publisher_(publisher) {}

    // Every instrument the channel carries, defined: once, with the book.
    void publish() {
        define_705041({}, false);
        define_42211895({}, false);
        define_42006429({}, false);
        publisher_.flush();
    }

    // One round of the definition loop: every instrument, each saying how many the loop holds.
    void replay() {
        publisher_.restart();   // each round begins at MsgSeqNum 1, as Cme's Instrument Recovery says a client starts there
        define_705041(3u, true);
        define_42211895(3u, true);
        define_42006429(3u, true);
        publisher_.flush();
    }

    // The channel's startup: every instrument defined on its incremental feed before any book of it, continuing its
    // sequence - futures, then options, then spreads - one to a packet, as one event its last definition ends.
    void startup() {
        define_705041({}, false);
        publisher_.flush();
        define_42211895({}, false);
        publisher_.flush();
        define_42006429({}, false, true);
        publisher_.flush();
    }

private:
    // CPVZ6, as Cme defines it.
    void define_705041(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_future out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536541000297000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(316));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(70));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(2));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("UC");
        out.fields.asset.set("CPV");
        out.fields.symbol.set("CPVZ6");
        out.fields.security_id.set(static_cast<std::int32_t>(705041));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FCAXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.match_algorithm.set('F');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(999));
        out.fields.min_price_increment_ex.set(static_cast<std::int64_t>(25000000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(10000000));
        out.fields.unit_of_measure.set("MTONS");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(25000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(117550000000000));
        out.fields.settl_price_type.set(3);
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(0));
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(1500000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(6250000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(1027833912263323512));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1639607400000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1797362400000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(10)).end_feed_types().start_inst_attrib().inst_attrib_value(270415).end_inst_attrib().start_lot_type_rules().end_lot_type_rules();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // CBZ6, as Cme defines it.
    void define_42211895(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_future out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536541000297000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(316));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(70));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(2));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("CB");
        out.fields.asset.set("CB");
        out.fields.symbol.set("CBZ6");
        out.fields.security_id.set(static_cast<std::int32_t>(42211895));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FCAXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.match_algorithm.set('K');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(100));
        out.fields.min_price_increment_ex.set(static_cast<std::int64_t>(25000000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(1000000));
        out.fields.unit_of_measure.set("LBS");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(20000000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(141000000000000));
        out.fields.settl_price_type.set(3);
        out.fields.open_interest_qty.set(static_cast<typename mdp3::open_interest_qty::result_type>(2679));
        out.fields.cleared_volume.set(static_cast<typename mdp3::cleared_volume::result_type>(37));
        out.fields.high_limit_price.set(static_cast<typename mdp3::high_limit_price::result_type>(156000000000000));
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(126000000000000));
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(4000000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(5000000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(335138688068025204));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1735684200000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1798567800000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(5)).md_feed_type("GBI").market_depth(static_cast<std::int8_t>(2)).end_feed_types().start_inst_attrib().inst_attrib_value(794703).end_inst_attrib().start_lot_type_rules().end_lot_type_rules();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // G4J7, as Cme defines it.
    void define_42006429(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_future out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536540000947000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(316));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(70));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(2));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("HW");
        out.fields.asset.set("G4");
        out.fields.symbol.set("G4J7");
        out.fields.security_id.set(static_cast<std::int32_t>(42006429));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FCAXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2027));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(4));
        out.fields.currency.set("EUR");
        out.fields.match_algorithm.set('T');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(9999));
        out.fields.min_price_increment_ex.set(static_cast<std::int64_t>(1000000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(1000000000));
        out.fields.unit_of_measure.set("IPNT");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(20000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(310000000000));
        out.fields.settl_price_type.set(3);
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(0));
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(25000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(20000000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(1032964769210650391));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1715117400000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1809698400000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(5)).end_feed_types().start_inst_attrib().inst_attrib_value(286735).end_inst_attrib().start_lot_type_rules().end_lot_type_rules();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    Publisher& publisher_;
};

}
