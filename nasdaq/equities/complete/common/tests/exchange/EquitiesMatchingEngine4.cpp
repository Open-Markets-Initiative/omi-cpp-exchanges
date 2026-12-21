// The exchange tests of TradeNow, FatFingerProtection, ouch_replace_order, QuoteImprovement, ouch_executed_resting_improving, ouch_rejected_replace_quantity, ouch_rejected_tick, ouch_executed_resting, MidpointPegPostOnly, as Nasdaq.NsmEquities.Equities.MatchingEngine.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// rule TradeNow: HiddenTradeNowOrderTakesTheOrderThatLocksIt
// Says (rule TradeNow): a resting Order that is locked or crossed, as applicable, at its non-displayed price by the posted price of an incoming Displayed Order
BOOST_AUTO_TEST_CASE(VerifyTradeNowHiddenTradeNowOrderTakesTheOrderThatLocksIt) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100, display 'N', trade_now 'Y'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('Y'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100, post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('P'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule FatFingerProtection: BuyTooFarThroughTheOfferIsRefused
// Says (rule FatFingerProtection): evaluating whether the limit price is set too aggressively through the NBBO (percentage-based and dollar-based controls are available)
BOOST_AUTO_TEST_CASE(VerifyFatFingerProtectionBuyTooFarThroughTheOfferIsRefused) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_6_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 12000, quantity 100, protection_percent 1000
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(12000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.protection_percent.set(static_cast<std::remove_cvref_t<decltype(m.protection_percent.get().value())>>(1000));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'F');
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// transform ouch_replace_order: ReplacedOrderTakesItsPlaceBehind
// Says (transform ouch_replace_order): Replacing an order always gives it a new timestamp for its time priority on the book
BOOST_AUTO_TEST_CASE(VerifyOuchReplaceOrderReplacedOrderTakesItsPlaceBehind) {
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
        // Send Enter Order Message as MAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 10000
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Replace Order Message as MAKER1 on Ouch: orig_user_ref_num 1, quantity 100, price 10000, time_in_force '0', display 'Y'
        {
            entry::replace_order_message m{};
            m.fields.orig_user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.orig_user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));
            m.fields.user_ref_num.set(3);   // the client's own reference, its third order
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

        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule QuoteImprovement: OrderBetteringTheBestBidIsToldImprovedOnItsTrade
// Says (rule QuoteImprovement): Displayed, liquidity-adding order improves the NBBO
// Judgement (rule QuoteImprovement): The book's own best shown bid and offer stand in for the NBBO (the user's ruling of 2026-12-12). An order posting where its side shows nothing has no best to better.
BOOST_AUTO_TEST_CASE(VerifyQuoteImprovementOrderBetteringTheBestBidIsToldImprovedOnItsTrade) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 100000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 100100, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'S', price 100100, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100100));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, symbol 'ZVZZT', side 'S', price 100000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(100000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->resting_improved.get().value()), 'Y');
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->resting_improved.get().value()), 'N');
        }
    });
}

// transform ouch_executed_resting_improving: FillOfAnOrderThatBetteredTheBestIsFlaggedImproving
// Says (transform ouch_executed_resting_improving): Displayed, liquidity-adding order improves the NBBO
// Judgement (transform ouch_executed_resting_improving): the book's own best bid and offer standing in for the NBBO (the user's ruling of 2026-12-12)
BOOST_AUTO_TEST_CASE(VerifyOuchExecutedRestingImprovingFillOfAnOrderThatBetteredTheBestIsFlaggedImproving) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100100
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100100));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 100100
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100100));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), '7');
        }
    });
}

// transform ouch_executed_resting_improving: PreMarketFillOfAnOrderThatBetteredTheBestIsFlaggedImproving
// Says (transform ouch_executed_resting_improving): Displayed, liquidity-adding order improves the NBBO in the pre-market
// Judgement (transform ouch_executed_resting_improving): the book's own best bid and offer standing in for the NBBO (the user's ruling of 2026-12-12)
BOOST_AUTO_TEST_CASE(VerifyOuchExecutedRestingImprovingPreMarketFillOfAnOrderThatBetteredTheBestIsFlaggedImproving) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '5'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('5'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100100, time_in_force '5'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100100));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('5'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 100100, time_in_force '5'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100100));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('5'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), '5');
        }
    });
}

// transform ouch_rejected_replace_quantity: ReplaceOfTooManySharesCancelsItsOrder
// Says (transform ouch_rejected_replace_quantity): If the order for the existing Order UserRefNum is live but the details of the replace are invalid (e.g.: new Shares >= 1,000,000), a Cancel Order Message will take the existing order out of the book. The replacement Order UserRefNum will not be consumed, and may be reused in this case
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedReplaceQuantityReplaceOfTooManySharesCancelsItsOrder) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_9_maker1 = maker1_sent.size();
        // Send Replace Order Message as MAKER1 on Ouch: orig_user_ref_num 1, quantity 1000000, price 100000, time_in_force '0', display 'Y'
        {
            entry::replace_order_message m{};
            m.fields.orig_user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.orig_user_ref_num.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(1000000));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, user_ref_num 2
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.user_ref_num.set(static_cast<std::remove_cvref_t<decltype(m.fields.user_ref_num.get().value())>>(2));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 2u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
        }
        // Every Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_canceled_message.size(), 1u);
        {
            const auto* m = entry::canceled_message::parse(reinterpret_cast<std::byte*>(maker1_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.cancel_order_reason.get().value()), 'U');
        }
        // No Rejected Order Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_9_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); }).size(), 0u);
        // No Replaced Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_9_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); }).size(), 0u);
    });
}

// transform ouch_rejected_tick: OrderOffItsIncrementIsRefused
// Judgement (transform ouch_rejected_tick): the code - OUCH 5.0's Appendix C names none for an increment, and 0x001D is the one whose name says the price.
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedTickOrderOffItsIncrementIsRefused) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100050
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100050));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 5005
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(5005));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Rejected Order Message MAKER1 was told on Ouch, in the order said.
        auto maker1_rejected_order_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_rejected_order_message.size(), 1u);
        {
            const auto* m = entry::rejected_order_message::parse(reinterpret_cast<std::byte*>(maker1_rejected_order_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.rejected_order_reason.get().value()), static_cast<std::int64_t>(29LL));
        }
        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.user_ref_num.get().value()), static_cast<std::int64_t>(2LL));
        }
    });
}

// transform ouch_executed_resting: FillInThePreMarketIsFlaggedPreMarket
// Says (transform ouch_executed_resting): "2 Added in the pre-market" for what rested and the book showed, "3 Removed in the pre-market" for what took it
BOOST_AUTO_TEST_CASE(VerifyOuchExecutedRestingFillInThePreMarketIsFlaggedPreMarket) {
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '5'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('5'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '5'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('5'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '5', display 'N'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('5'));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('N'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as TAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000, time_in_force '5'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('5'));
            m.fields.user_ref_num.set(2);   // the client's own reference, its second order
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // unstated: displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // unstated: continuous
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 2u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), '2');
        }
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), '9');
        }
        // Every Order Executed Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_executed_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(taker1_order_executed_message.size(), 2u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), '3');
        }
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_flag.get().value()), '3');
        }
    });
}

// rule MidpointPegPostOnly: MidpointPegPostOnlyPostsBesideAnOrderAtItsPrice
// Says (rule MidpointPegPostOnly): will post to the Nasdaq Book unless it is a buy (sell) Order that is priced higher than (lower than) a sell (buy) Order on the Nasdaq Book, in which case it will execute at the price of the Order on the Nasdaq Book
// Says (rule MidpointPegPostOnly): if there was a Non-Displayed Order (or another Order with a Non-Display Order Attribute) to sell at $11.03, the Midpoint Peg Post-Only Order to buy would post at $11.03
BOOST_AUTO_TEST_CASE(VerifyMidpointPegPostOnlyMidpointPegPostOnlyPostsBesideAnOrderAtItsPrice) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 110000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 110600, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110600));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'S', price 110300, quantity 100, display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110300));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        const std::size_t before_11_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 4, symbol 'ZVZZT', side 'B', price 111000, quantity 100, peg 'M', post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(111000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('P'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 4u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(110300LL));
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_11_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule MidpointPegPostOnly: MidpointPegPostOnlyTakesAnOrderPricedThroughIt
// Says (rule MidpointPegPostOnly): will post to the Nasdaq Book unless it is a buy (sell) Order that is priced higher than (lower than) a sell (buy) Order on the Nasdaq Book, in which case it will execute at the price of the Order on the Nasdaq Book
// Says (rule MidpointPegPostOnly): If there was a Non-Displayed Order (or another Order with a Non-Display Order Attribute) on the Nasdaq Book to sell at $11.02, the incoming Midpoint Peg Post-Only Order to buy would execute against it at $11.02.
BOOST_AUTO_TEST_CASE(VerifyMidpointPegPostOnlyMidpointPegPostOnlyTakesAnOrderPricedThroughIt) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 110000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 110700, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110700));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'S', price 110300, quantity 100, display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110300));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('N'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, symbol 'ZVZZT', side 'B', price 111000, quantity 100, peg 'M', post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(111000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('P'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(110300LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule MidpointPegPostOnly: MidpointPegPostOnlyAtOneDollarOrLessIsRefused
// Says (rule MidpointPegPostOnly): A Midpoint Peg Post-Only Order that would be assigned a price of $1 or less per share will not be accepted
// Written for Engine/MidpointPegPostOnly/AtOrBelow/Dollars 1.00, as the venue declares it.
BOOST_AUTO_TEST_CASE(VerifyMidpointPegPostOnlyMidpointPegPostOnlyAtOneDollarOrLessIsRefused) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 9800, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9800));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10200, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10200));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M', post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('P'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'M');
        }
    });
}

// rule MidpointPegPostOnly: MidpointPegPostOnlyEnteredBeforeTheOpenIsRefused
// Says (rule MidpointPegPostOnly): A Midpoint Peg Post-Only Order entered prior to the beginning of Regular Market Hours will be rejected.
BOOST_AUTO_TEST_CASE(VerifyMidpointPegPostOnlyMidpointPegPostOnlyEnteredBeforeTheOpenIsRefused) {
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
        const std::size_t before_3_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 111000, quantity 100, peg 'M', post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(111000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('P'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'W');
        }
        // No Order Rested Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_3_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
    });
}

// rule MidpointPegPostOnly: MidpointPegPostOnlyEnteredInAHaltIsRefusedHalted
// Says (rule MidpointPegPostOnly): any Midpoint Peg Post-Only Orders entered during a trading halt will be rejected
BOOST_AUTO_TEST_CASE(VerifyMidpointPegPostOnlyMidpointPegPostOnlyEnteredInAHaltIsRefusedHalted) {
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
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_6_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 111000, quantity 100, peg 'M', post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(111000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('P'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'H');
        }
        // No Order Rested Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
    });
}

// rule MidpointPegPostOnly: MidpointPegPostOnlyIsCanceledBackAsAHaltIsDeclared
// Says (rule MidpointPegPostOnly): Midpoint Peg Post-Only Orders will be cancelled by the System when a trading halt is declared
BOOST_AUTO_TEST_CASE(VerifyMidpointPegPostOnlyMidpointPegPostOnlyIsCanceledBackAsAHaltIsDeclared) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 110000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 110600, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(110600));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 111000, quantity 100, peg 'M', post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(111000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.post_only.set(static_cast<std::remove_cvref_t<decltype(m.post_only.get().value())>>('P'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.trade_now.set(static_cast<std::remove_cvref_t<decltype(m.trade_now.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.instruction.set(static_cast<std::remove_cvref_t<decltype(m.instruction.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.discretion_type.set(static_cast<std::remove_cvref_t<decltype(m.discretion_type.get().value())>>('L'));   // unstated: an order asking for nothing more
            m.imbalance_only.set(static_cast<std::remove_cvref_t<decltype(m.imbalance_only.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.late_limit.set(static_cast<std::remove_cvref_t<decltype(m.late_limit.get().value())>>('R'));   // unstated: an order asking for nothing more
            m.extended_close.set(static_cast<std::remove_cvref_t<decltype(m.extended_close.get().value())>>('N'));   // unstated: an order asking for nothing more
            m.extended_life_book.set(static_cast<std::remove_cvref_t<decltype(m.extended_life_book.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 3u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(110300LL));
        }
        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->elimination_reason.get().value()), 'Z');
        }
    });
}

