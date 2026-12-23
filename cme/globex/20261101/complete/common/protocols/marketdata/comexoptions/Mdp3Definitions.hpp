#pragma once

#include <cstdint>
#include "external/mdp3-sbe/v1.13/messages/application/MdInstrumentDefinitionOption.hpp"
#include "PacketPublisher.hpp"

namespace sim::comexoptions {

namespace mdp3 = ::cme::mdp3::v13;

// Cme Globex's instrument definitions for one channel: each instrument it carries, defined as Cme
// defines it, published through the channel's packet publisher as one event.
template <typename Publisher>
class Mdp3Definitions {
public:
    explicit Mdp3Definitions(Publisher& publisher) : publisher_(publisher) {}

    // Every instrument the channel carries, defined: once, with the book.
    void publish() {
        define_42812432({}, false);
        define_42153518({}, false);
        publisher_.flush();
    }

    // One round of the definition loop: every instrument, each saying how many the loop holds.
    void replay() {
        publisher_.restart();   // each round begins at MsgSeqNum 1, as Cme's Instrument Recovery says a client starts there
        define_42812432(2u, true);
        define_42153518(2u, true);
        publisher_.flush();
    }

    // The channel's startup: every instrument defined on its incremental feed before any book of it, continuing its
    // sequence - futures, then options, then spreads - one to a packet, as one event its last definition ends.
    void startup() {
        define_42812432({}, false);
        publisher_.flush();
        define_42153518({}, false, true);
        publisher_.flush();
    }

private:
    // SOZ6 C7325, as Cme defines it.
    void define_42812432(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_option out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536691000955000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(361));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(76));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(17));
        out.fields.security_exchange.set("XCEC");
        out.fields.security_group.set("SO");
        out.fields.asset.set("SO");
        out.fields.symbol.set("SOZ6 C7325");
        out.fields.security_id.set(static_cast<std::int32_t>(42812432));
        out.fields.security_type.set("OOF");
        out.fields.cfi_code.set("OCAXPS");
        out.fields.put_or_call.set(mdp3::put_or_call::enum_type::call);
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.strike_price.set(static_cast<typename mdp3::strike_price::result_type>(7325000000000));
        out.fields.strike_currency.set("USD");
        out.fields.min_cab_price.set(static_cast<typename mdp3::min_cab_price::result_type>(1000000000));
        out.fields.match_algorithm.set('F');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(999));
        out.fields.min_price_increment_optional_ex.set(static_cast<typename mdp3::min_price_increment_optional_ex::result_type>(1000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(5000000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(1000000));
        out.fields.unit_of_measure.set("TRYOZ");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(5000000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(43000000000));
        out.fields.settl_price_type.set(3);
        out.fields.open_interest_qty.set(static_cast<typename mdp3::open_interest_qty::result_type>(16));
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(1000000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(1087849195523011922));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1640989800000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1795544700000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(3)).md_feed_type("GBI").market_depth(static_cast<std::int8_t>(1)).end_feed_types().start_inst_attrib().inst_attrib_value(794631).end_inst_attrib().start_lot_type_rules().end_lot_type_rules().start_option_underlyings().underlying_security_id(static_cast<std::int32_t>(701)).underlying_symbol("SIZ6").end_option_underlyings().start_option_related_instruments().end_option_related_instruments();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // OGZ6 C3785, as Cme defines it.
    void define_42153518(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_option out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536684000155000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(361));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(76));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(17));
        out.fields.security_exchange.set("XCEC");
        out.fields.security_group.set("OG");
        out.fields.asset.set("OG");
        out.fields.symbol.set("OGZ6 C3785");
        out.fields.security_id.set(static_cast<std::int32_t>(42153518));
        out.fields.security_type.set("OOF");
        out.fields.cfi_code.set("OCAXPS");
        out.fields.put_or_call.set(mdp3::put_or_call::enum_type::call);
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.strike_price.set(static_cast<typename mdp3::strike_price::result_type>(3785000000000));
        out.fields.strike_currency.set("USD");
        out.fields.min_cab_price.set(static_cast<typename mdp3::min_cab_price::result_type>(10000000000));
        out.fields.match_algorithm.set('K');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(999));
        out.fields.min_price_increment_optional_ex.set(static_cast<typename mdp3::min_price_increment_optional_ex::result_type>(10000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(10000000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(10000000));
        out.fields.unit_of_measure.set("TRYOZ");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(100000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(16770000000000));
        out.fields.settl_price_type.set(3);
        out.fields.cleared_volume.set(static_cast<typename mdp3::cleared_volume::result_type>(1));
        out.fields.open_interest_qty.set(static_cast<typename mdp3::open_interest_qty::result_type>(6));
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(10000000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(921396500458988163));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1609453800000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1795545000000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(3)).end_feed_types().start_inst_attrib().inst_attrib_value(270343).end_inst_attrib().start_lot_type_rules().end_lot_type_rules().start_option_underlyings().underlying_security_id(static_cast<std::int32_t>(41271)).underlying_symbol("GCZ6").end_option_underlyings().start_option_related_instruments().end_option_related_instruments();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    Publisher& publisher_;
};

}
