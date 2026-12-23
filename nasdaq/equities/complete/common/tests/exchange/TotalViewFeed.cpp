// The exchange tests of Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed.Exchange.Verification, run on the venue Fixture.cpp builds.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// transform totalview_cross_trade: EmptyOpeningCrossIsPrintedWithNoShares
// Says (transform totalview_cross_trade): sent with no shares when nothing crossed
BOOST_AUTO_TEST_CASE(VerifyTotalviewCrossTradeEmptyOpeningCrossIsPrintedWithNoShares) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& ouch_deflt1, [[maybe_unused]] auto& ouch_deflt2, [[maybe_unused]] auto& gatewayfixmaker, [[maybe_unused]] auto& gatewayfixtaker) {
        // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Instrument Message on Ipc: symbol 'ZWZZT', locate 13169, reference 10000, round_lot 100, round_lots_only 'N', market_category 'S', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 0, luld_tier ' ', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZWZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13169));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('S'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(' '));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Instrument Message on Ipc: symbol 'ZXZZT', locate 13172, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 10000, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 0, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZXZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13172));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(10000));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(0));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Cross Trade Message TotalView published, in the order said.
        auto totalview_cross_trade_message = said(heard.totalview, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::cross_trade_message); });
        BOOST_REQUIRE_EQUAL(totalview_cross_trade_message.size(), 3u);
        {
            const auto* m = totalview_ns::cross_trade_message::parse(reinterpret_cast<std::byte*>(totalview_cross_trade_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.stock.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cross_shares.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cross_type.get().value()), 'O');
        }
        {
            const auto* m = totalview_ns::cross_trade_message::parse(reinterpret_cast<std::byte*>(totalview_cross_trade_message[1].data()));
            BOOST_CHECK_EQUAL(m->fields.stock.get_trimmed().value(), std::string_view("ZWZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cross_shares.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cross_type.get().value()), 'O');
        }
        {
            const auto* m = totalview_ns::cross_trade_message::parse(reinterpret_cast<std::byte*>(totalview_cross_trade_message[2].data()));
            BOOST_CHECK_EQUAL(m->fields.stock.get_trimmed().value(), std::string_view("ZXZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cross_shares.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cross_type.get().value()), 'O');
        }
    });
}

// transform totalview_system_event: EventsOfTheDayAreSystemEventsNamingNoStock
// Says (transform totalview_system_event): An event is a System Event, market wide, so it names no stock and locate 0
BOOST_AUTO_TEST_CASE(VerifyTotalviewSystemEventEventsOfTheDayAreSystemEventsNamingNoStock) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& ouch_deflt1, [[maybe_unused]] auto& ouch_deflt2, [[maybe_unused]] auto& gatewayfixmaker, [[maybe_unused]] auto& gatewayfixtaker) {
        // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Instrument Message on Ipc: symbol 'ZWZZT', locate 13169, reference 10000, round_lot 100, round_lots_only 'N', market_category 'S', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 0, luld_tier ' ', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZWZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13169));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('S'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(' '));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Instrument Message on Ipc: symbol 'ZXZZT', locate 13172, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 10000, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 0, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZXZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13172));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(10000));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(0));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every System Event Message TotalView published, in the order said.
        auto totalview_system_event_message = said(heard.totalview, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::system_event_message); });
        BOOST_REQUIRE_EQUAL(totalview_system_event_message.size(), 3u);
        {
            const auto* m = totalview_ns::system_event_message::parse(reinterpret_cast<std::byte*>(totalview_system_event_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.event_code.get().value()), 'O');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.stock_locate.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = totalview_ns::system_event_message::parse(reinterpret_cast<std::byte*>(totalview_system_event_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.event_code.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.stock_locate.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = totalview_ns::system_event_message::parse(reinterpret_cast<std::byte*>(totalview_system_event_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.event_code.get().value()), 'Q');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.stock_locate.get().value()), static_cast<std::int64_t>(0LL));
        }
    });
}

// transform totalview_crossed_aggressor: EachOrderOfACrossFillIsToldItsOwnMatchNumber
// Says (transform totalview_crossed_aggressor): The Nasdaq generated day-unique Match Number of this execution
// Says (transform ouch_executed_aggressor): Assigned by the exchange to identify the trade. Both the buy and the sell executions participating in the trade will share the same match number.
// Judgement (transform ouch_executed_aggressor): in a cross each order is an execution of its own, numbered apart on the feed, and each owner is told its own order's number
BOOST_AUTO_TEST_CASE(VerifyTotalviewCrossedAggressorEachOrderOfACrossFillIsToldItsOwnMatchNumber) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& ouch_deflt1, [[maybe_unused]] auto& ouch_deflt2, [[maybe_unused]] auto& gatewayfixmaker, [[maybe_unused]] auto& gatewayfixtaker) {
        // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Instrument Message on Ipc: symbol 'ZWZZT', locate 13169, reference 10000, round_lot 100, round_lots_only 'N', market_category 'S', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 0, luld_tier ' ', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZWZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13169));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('S'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(' '));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Instrument Message on Ipc: symbol 'ZXZZT', locate 13172, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 10000, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 0, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZXZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13172));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(10000));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(0));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 10000
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 10000
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Order Executed With Price Message TotalView published, in the order said.
        auto totalview_order_executed_with_price_message = said(heard.totalview, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::order_executed_with_price_message); });
        BOOST_REQUIRE_EQUAL(totalview_order_executed_with_price_message.size(), 2u);
        {
            const auto* m = totalview_ns::order_executed_with_price_message::parse(reinterpret_cast<std::byte*>(totalview_order_executed_with_price_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_shares.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.match_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.printable.get().value()), 'N');
        }
        {
            const auto* m = totalview_ns::order_executed_with_price_message::parse(reinterpret_cast<std::byte*>(totalview_order_executed_with_price_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_shares.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.match_number.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.printable.get().value()), 'N');
        }
        // Every Cross Trade Message TotalView published, in the order said.
        auto totalview_cross_trade_message = said(heard.totalview, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::cross_trade_message); });
        BOOST_REQUIRE_EQUAL(totalview_cross_trade_message.size(), 3u);
        {
            const auto* m = totalview_ns::cross_trade_message::parse(reinterpret_cast<std::byte*>(totalview_cross_trade_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.stock.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cross_shares.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.match_number.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cross_type.get().value()), 'O');
        }
        {
            const auto* m = totalview_ns::cross_trade_message::parse(reinterpret_cast<std::byte*>(totalview_cross_trade_message[1].data()));
            BOOST_CHECK_EQUAL(m->fields.stock.get_trimmed().value(), std::string_view("ZWZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cross_shares.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.match_number.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cross_type.get().value()), 'O');
        }
        {
            const auto* m = totalview_ns::cross_trade_message::parse(reinterpret_cast<std::byte*>(totalview_cross_trade_message[2].data()));
            BOOST_CHECK_EQUAL(m->fields.stock.get_trimmed().value(), std::string_view("ZXZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.cross_shares.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.match_number.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cross_type.get().value()), 'O');
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.match_number.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_executed_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(taker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.match_number.get().value()), static_cast<std::int64_t>(2LL));
        }
    });
}

// transform totalview_order_replaced_added_attributed: ReplacementShownAttributableIsAddedWithItsAttribution
// Judgement (transform totalview_order_replaced_added_attributed): an attributable replacement is added as an Add Order with MPID Attribution, its Firm the one the order replaced was entered with
BOOST_AUTO_TEST_CASE(VerifyTotalviewOrderReplacedAddedAttributedReplacementShownAttributableIsAddedWithItsAttribution) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& ouch_deflt1, [[maybe_unused]] auto& ouch_deflt2, [[maybe_unused]] auto& gatewayfixmaker, [[maybe_unused]] auto& gatewayfixtaker) {
        // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Instrument Message on Ipc: symbol 'ZWZZT', locate 13169, reference 10000, round_lot 100, round_lots_only 'N', market_category 'S', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 0, luld_tier ' ', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZWZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13169));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('S'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>(' '));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Instrument Message on Ipc: symbol 'ZXZZT', locate 13172, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'N', reg_sho '0', ipo_flag 'N', ipo_price 10000, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 0, listed 3
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZXZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13172));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('N'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('0'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(10000));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(0));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(3));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 10000, display 'N'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('N'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Replace Order Message as MAKER1 on Ouch: orig_user_ref_num 1, quantity 200, price 10000, time_in_force '0', display 'A'
        {
            entry::replace_order_message m{};
            m.fields.orig_user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.orig_user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(200));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('A'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Replaced Message MAKER1 was told on Ouch, in the order said.
        auto maker1_replaced_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); });
        BOOST_REQUIRE_EQUAL(maker1_replaced_message.size(), 1u);
        {
            const auto* m = entry::replaced_message::parse(reinterpret_cast<std::byte*>(maker1_replaced_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.orig_user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Add Order With Mpid Attribution Message TotalView published, in the order said.
        auto totalview_add_order_with_mpid_attribution_message = said(heard.totalview, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::add_order_with_mpid_attribution_message); });
        BOOST_REQUIRE_EQUAL(totalview_add_order_with_mpid_attribution_message.size(), 1u);
        {
            const auto* m = totalview_ns::add_order_with_mpid_attribution_message::parse(reinterpret_cast<std::byte*>(totalview_add_order_with_mpid_attribution_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.shares.get().value()), static_cast<std::int64_t>(200LL));
            BOOST_CHECK(m->fields.attribution.get().has_value());
        }
    });
}

// transform totalview_operational_halt: OperationalHaltIsToldAsAnOperationalHalt
// Says (transform totalview_operational_halt): is an Operational Halt Message, its Market Code Nasdaq's
BOOST_AUTO_TEST_CASE(VerifyTotalviewOperationalHaltOperationalHaltIsToldAsAnOperationalHalt) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1, [[maybe_unused]] auto& ouch_riskst, [[maybe_unused]] auto& ouch_deflt1, [[maybe_unused]] auto& ouch_deflt2, [[maybe_unused]] auto& gatewayfixmaker, [[maybe_unused]] auto& gatewayfixtaker) {
        // Send Instrument Message on Ipc: symbol 'ZVZZT', locate 13167, reference 10000, round_lot 100, round_lots_only 'N', market_category 'G', financial_status 'N', issue_classification 'W', issue_sub_type 'Z', authenticity 'T', short_sale_threshold 'N', short_sale_restricted 'Y', reg_sho '2', ipo_flag 'N', ipo_price 0, luld_tier '2', luld_reference 10000, luld_upper 10500, luld_lower 9500, etp_flag 'N', etp_leverage 0, inverse 'N', market_maker 'SIMM', primary_market_maker 'Y', market_maker_mode 'N', market_participant_state 'A', mwcb_level_1 716842000000, mwcb_level_2 670594000000, mwcb_level_3 616638000000, average_daily_volume 200000, listed 1
        {
            sim::ipc_ns::instrument_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.locate.set(static_cast<std::remove_cvref_t<decltype(m.locate.get().value())>>(13167));
            m.reference.set(static_cast<std::remove_cvref_t<decltype(m.reference.get().value())>>(10000));
            m.round_lot.set(static_cast<std::remove_cvref_t<decltype(m.round_lot.get().value())>>(100));
            m.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(m.round_lots_only.get().value())>>('N'));
            m.market_category.set(static_cast<std::remove_cvref_t<decltype(m.market_category.get().value())>>('G'));
            m.financial_status.set(static_cast<std::remove_cvref_t<decltype(m.financial_status.get().value())>>('N'));
            m.issue_classification.set(static_cast<std::remove_cvref_t<decltype(m.issue_classification.get().value())>>('W'));
            m.issue_sub_type.set(static_cast<std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>>("Z"));
            m.authenticity.set(static_cast<std::remove_cvref_t<decltype(m.authenticity.get().value())>>('T'));
            m.short_sale_threshold.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>>('N'));
            m.short_sale_restricted.set(static_cast<std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>>('Y'));
            m.reg_sho.set(static_cast<std::remove_cvref_t<decltype(m.reg_sho.get().value())>>('2'));
            m.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(m.ipo_flag.get().value())>>('N'));
            m.ipo_price.set(static_cast<std::remove_cvref_t<decltype(m.ipo_price.get().value())>>(0));
            m.luld_tier.set(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get().value())>>('2'));
            m.luld_reference.set(static_cast<std::remove_cvref_t<decltype(m.luld_reference.get().value())>>(10000));
            m.luld_upper.set(static_cast<std::remove_cvref_t<decltype(m.luld_upper.get().value())>>(10500));
            m.luld_lower.set(static_cast<std::remove_cvref_t<decltype(m.luld_lower.get().value())>>(9500));
            m.etp_flag.set(static_cast<std::remove_cvref_t<decltype(m.etp_flag.get().value())>>('N'));
            m.etp_leverage.set(static_cast<std::remove_cvref_t<decltype(m.etp_leverage.get().value())>>(0));
            m.inverse.set(static_cast<std::remove_cvref_t<decltype(m.inverse.get().value())>>('N'));
            m.market_maker.set(std::string_view{"SIMM"});
            m.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>>('Y'));
            m.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>>('N'));
            m.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(m.market_participant_state.get().value())>>('A'));
            m.mwcb_level_1.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>>(716842000000));
            m.mwcb_level_2.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>>(670594000000));
            m.mwcb_level_3.set(static_cast<std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>>(616638000000));
            m.average_daily_volume.set(static_cast<std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>>(200000));
            m.listed.set(static_cast<std::remove_cvref_t<decltype(m.listed.get().value())>>(1));
            send(sim::IpcType::Instrument, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'I'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('I'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'H', reason 'OPER'
        {
            sim::ipc_ns::phase_request_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            m.reason.set(static_cast<std::remove_cvref_t<decltype(m.reason.get().value())>>("OPER"));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'R', reason 'OPER'
        {
            sim::ipc_ns::phase_request_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
            m.reason.set(static_cast<std::remove_cvref_t<decltype(m.reason.get().value())>>("OPER"));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Operational Halt Message TotalView published, in the order said.
        auto totalview_operational_halt_message = said(heard.totalview, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::operational_halt_message); });
        BOOST_REQUIRE_EQUAL(totalview_operational_halt_message.size(), 2u);
        {
            const auto* m = totalview_ns::operational_halt_message::parse(reinterpret_cast<std::byte*>(totalview_operational_halt_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.stock.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.operational_halt_action.get().value()), 'H');
        }
        {
            const auto* m = totalview_ns::operational_halt_message::parse(reinterpret_cast<std::byte*>(totalview_operational_halt_message[1].data()));
            BOOST_CHECK_EQUAL(m->fields.stock.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.operational_halt_action.get().value()), 'T');
        }
    });
}

