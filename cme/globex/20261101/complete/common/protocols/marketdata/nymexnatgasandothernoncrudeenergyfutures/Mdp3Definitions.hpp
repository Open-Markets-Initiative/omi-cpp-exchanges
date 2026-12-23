#pragma once

#include <cstdint>
#include "external/mdp3-sbe/v1.13/messages/application/MdInstrumentDefinitionFuture.hpp"
#include "PacketPublisher.hpp"

namespace sim::nymexnatgasandothernoncrudeenergyfutures {

namespace mdp3 = ::cme::mdp3::v13;

// Cme Globex's instrument definitions for one channel: each instrument it carries, defined as Cme
// defines it, published through the channel's packet publisher as one event.
template <typename Publisher>
class Mdp3Definitions {
public:
    explicit Mdp3Definitions(Publisher& publisher) : publisher_(publisher) {}

    // Every instrument the channel carries, defined: once, with the book.
    void publish() {
        define_42141409({}, false);
        define_16141({}, false);
        publisher_.flush();
    }

    // One round of the definition loop: every instrument, each saying how many the loop holds.
    void replay() {
        publisher_.restart();   // each round begins at MsgSeqNum 1, as Cme's Instrument Recovery says a client starts there
        define_42141409(2u, true);
        define_16141(2u, true);
        publisher_.flush();
    }

    // The channel's startup: every instrument defined on its incremental feed before any book of it, continuing its
    // sequence - futures, then options, then spreads - one to a packet, as one event its last definition ends.
    void startup() {
        define_42141409({}, false);
        publisher_.flush();
        define_16141({}, false, true);
        publisher_.flush();
    }

private:
    // HZ5Z601, as Cme defines it.
    void define_42141409(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_future out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536753000800000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(386));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(78));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(16));
        out.fields.security_exchange.set("XNYM");
        out.fields.security_group.set("PW");
        out.fields.asset.set("HZ5");
        out.fields.symbol.set("HZ5Z601");
        out.fields.security_id.set(static_cast<std::int32_t>(42141409));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FCMXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.maturity_month_year.day.set(static_cast<typename mdp3::day::result_type>(1));
        out.fields.currency.set("USD");
        out.fields.match_algorithm.set('F');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(999));
        out.fields.min_price_increment_ex.set(static_cast<std::int64_t>(1000000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(10000000));
        out.fields.unit_of_measure.set("MWH");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(80000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(3101000000000));
        out.fields.settl_price_type.set(3);
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(200000000000));
        out.fields.original_contract_size.set(static_cast<typename mdp3::original_contract_size::result_type>(80));
        out.fields.contract_multiplier_unit.set(static_cast<typename mdp3::contract_multiplier_unit::result_type>(1));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(800000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(907117886698232005));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1787952600000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1796067000000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(10)).end_feed_types().start_inst_attrib().inst_attrib_value(402511).end_inst_attrib().start_lot_type_rules().end_lot_type_rules();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // NNEZ26, as Cme defines it.
    void define_16141(typename mdp3::tot_num_reports_optional::result_type reports, bool replayed, bool ends = false) {
        mdp3::md_instrument_definition_future out{};
        out.fields.match_event_indicator.set(0);
        out.fields.tot_num_reports_optional.set(reports);
        out.fields.security_update_action.set(mdp3::security_update_action::enum_type::add);
        out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536752000950000));
        if (replayed) { out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading); }
        out.fields.appl_id.set(static_cast<std::int16_t>(386));
        out.fields.market_segment_id.set(static_cast<std::uint8_t>(78));
        out.fields.underlying_product.set(static_cast<std::uint8_t>(16));
        out.fields.security_exchange.set("XNYM");
        out.fields.security_group.set("NG");
        out.fields.asset.set("NNE");
        out.fields.symbol.set("NNEZ26");
        out.fields.security_id.set(static_cast<std::int32_t>(16141));
        out.fields.security_type.set("FUT");
        out.fields.cfi_code.set("FCMXSX");
        out.fields.maturity_month_year.year.set(static_cast<typename mdp3::year::result_type>(2026));
        out.fields.maturity_month_year.month.set(static_cast<typename mdp3::month::result_type>(12));
        out.fields.currency.set("USD");
        out.fields.match_algorithm.set('K');
        out.fields.min_trade_vol.set(static_cast<std::uint32_t>(1));
        out.fields.max_trade_vol.set(static_cast<std::uint32_t>(999));
        out.fields.min_price_increment_ex.set(static_cast<std::int64_t>(1000000000));
        out.fields.display_factor.set(static_cast<std::int64_t>(1000000));
        out.fields.unit_of_measure.set("MMBTU");
        out.fields.unit_of_measure_qty.set(static_cast<typename mdp3::unit_of_measure_qty::result_type>(2500000000000));
        out.fields.trading_reference_price.set(static_cast<typename mdp3::trading_reference_price::result_type>(2898000000000));
        out.fields.settl_price_type.set(3);
        out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(1000000000));
        out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(100000000000));
        out.fields.min_price_increment_amount.set(static_cast<typename mdp3::min_price_increment_amount::result_type>(2500000000));
        out.fields.user_defined_instrument.set('N');
        out.fields.trading_reference_date.set(static_cast<typename mdp3::trading_reference_date::result_type>(20756));
        out.fields.instrument_guid.set(static_cast<typename mdp3::instrument_guid::result_type>(315157753989360014));
        if (ends) { out.fields.match_event_indicator.set_end_of_event(true); }
        const auto frame = mdp3::start_group_write(out).start_events().event_type(mdp3::event_type::enum_type::activation).event_time(static_cast<std::uint64_t>(1485556200000000000)).event_type(mdp3::event_type::enum_type::last_eligible_trade_date).event_time(static_cast<std::uint64_t>(1795635000000000000)).end_events().start_feed_types().md_feed_type("GBX").market_depth(static_cast<std::int8_t>(10)).md_feed_type("GBI").market_depth(static_cast<std::int8_t>(2)).end_feed_types().start_inst_attrib().inst_attrib_value(794627).end_inst_attrib().start_lot_type_rules().end_lot_type_rules();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    Publisher& publisher_;
};

}
