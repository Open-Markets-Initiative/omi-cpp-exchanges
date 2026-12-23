#pragma once

#include <cstdint>
#include "external/mdp3-sbe/v1.13/messages/application/MdInstrumentDefinitionOption.hpp"
#include "PacketPublisher.hpp"

namespace sim::rateoptions {

namespace mdp3 = ::cme::mdp3::v13;

// Cme Globex's instrument definitions for one channel: each instrument it carries, defined as Cme
// defines it, published through the channel's packet publisher as one event.
template <typename Publisher>
class Mdp3Definitions {
public:
    explicit Mdp3Definitions(Publisher& publisher) : publisher_(publisher) {}

    // Every instrument the channel carries, defined: once, with the book.
    void publish() {
        define_543860({}, false);
        publisher_.flush();
    }

    // One round of the definition loop: every instrument, each saying how many the loop holds.
    void replay() {
        publisher_.restart();   // each round begins at MsgSeqNum 1, as Cme's Instrument Recovery says a client starts there
        define_543860(1u, true);
        publisher_.flush();
    }

    // The channel's startup: every instrument defined on its incremental feed before any book of it, continuing its
    // sequence - futures, then options, then spreads - one to a packet, as one event its last definition ends.
    void startup() {
        define_543860({}, false, true);
        publisher_.flush();
    }

private:
    // SR3Z6 C9600, as Cme defines it.
    void define_543860(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_option out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536378000023000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(313));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(50));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(14));
        out.fields.security_exchange.set("XCME");
        out.fields.security_group.set("JE");
        out.fields.asset.set("SR3");
        out.fields.symbol.set("SR3Z6 C9600");
        out.fields.security_id.set(static_cast<std::int32_t>(543860));
        out.fields.security_type.set("OOF");
        out.fields.cfi_code.set("OCAFPS");
        out.fields.put_or_call.set(mdp3::put_or_call::enum_type::call);
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.strike_price.set(static_cast<typename mdp3::strike_price::result_type>(9600000000000));
        out.fields.strike_currency.set("USD");
        out.fields.min_cab_price.set(static_cast<typename mdp3::min_cab_price::result_type>(250000000));
        out.fields.match_algorithm.set('Q');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(99999));
        out.fields.min_price_increment_optional_ex.set(static_cast<typename mdp3::min_price_increment_optional_ex::result_type>(250000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(6250000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(1000000000));
        out.fields.unit_of_measure.set("IPNT");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(2500000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(4500000000));
        out.fields.settl_price_type.set(3);
        out.fields.cleared_volume.set(static_cast<typename mdp3::cleared_volume::result_type>(29809));
        out.fields.open_interest_qty.set(static_cast<typename mdp3::open_interest_qty::result_type>(290345));
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(250000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(62237319735881607));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1671229800000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1797026400000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(3)).end_feed_types().start_inst_attrib().inst_attrib_value(270599).end_inst_attrib().start_lot_type_rules().end_lot_type_rules().start_option_underlyings().underlying_security_id(static_cast<std::int32_t>(254052)).underlying_symbol("SR3Z6").end_option_underlyings().start_option_related_instruments().end_option_related_instruments();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    Publisher& publisher_;
};

}
