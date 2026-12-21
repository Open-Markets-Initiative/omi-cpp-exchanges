// The exchange tests of Hidden, EntryPriority, PostOnly, MinimumQuantity, Pegged, CrossOnly, as Nasdaq.NsmEquities.Equities.MatchingEngine.Exchange.Verification publishes them: each run
// on the venue the fixture (Fixture.cpp) builds, the one file compiling it.
#include <boost/test/unit_test.hpp>

#include "Fixture.hpp"

// rule Hidden: HiddenFillIsPrintedWithNoReference
BOOST_AUTO_TEST_CASE(VerifyHiddenHiddenFillIsPrintedWithNoReference) {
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
        const std::size_t before_7_totalview = heard.totalview.size();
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

        // Send Enter Order Message as MAKER1 on Ouch: side 'S', quantity 100, symbol 'ZVZZT', price 100000, display 'N'
        {
            entry::enter_order_message m{};
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(100000));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('N'));
            m.fields.user_ref_num.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // unstated: session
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

        // Send Enter Order Message as TAKER1 on Ouch: side 'B', quantity 100, symbol 'ZVZZT', price 100000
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
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Non Cross Trade Message TotalView published, in the order said.
        auto totalview_non_cross_trade_message = said(heard.totalview, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::non_cross_trade_message); });
        BOOST_REQUIRE_EQUAL(totalview_non_cross_trade_message.size(), 1u);
        {
            const auto* m = totalview_ns::non_cross_trade_message::parse(reinterpret_cast<std::byte*>(totalview_non_cross_trade_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_reference_number.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.shares.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(100000LL));
        }
        // No Add Order No Mpid Attribution Message TotalView published from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.totalview, before_7_totalview, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::add_order_no_mpid_attribution_message); }).size(), 0u);
        // Recorded over TotalView.20260820: every non_cross_trade_message holds order_reference_number 0, buy_sell_indicator 'B', 6615759 of them.
        std::printf("not measured: TotalView.20260820, non_cross_trade_message - nothing reads a capture yet\n");
    });
}

// rule Hidden: ShownOrderIsTakenBeforeAnEarlierHiddenOneAtItsPrice
// Says (rule Hidden): Equally priced Orders with a Display Attribute will be ranked in time priority
// Says (rule Hidden): Orders with a Non-Display Attribute, including the Non-Displayed portion of an Order with Reserve Size, will be ranked in time priority
BOOST_AUTO_TEST_CASE(VerifyHiddenShownOrderIsTakenBeforeAnEarlierHiddenOneAtItsPrice) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10000, quantity 100, display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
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
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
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

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->resting_display.get().value()), 'Y');
        }
    });
}

// rule Hidden: BetterPricedHiddenOrderIsTakenFirst
// Says (rule Hidden): Better priced Orders will be presented for execution first
BOOST_AUTO_TEST_CASE(VerifyHiddenBetterPricedHiddenOrderIsTakenFirst) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10100, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10100));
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100, display 'N'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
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
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10100, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10100));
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
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->resting_display.get().value()), 'N');
        }
    });
}

// rule EntryPriority: EquallyPricedShownOrdersTradeInTimeOrder
// Says (rule EntryPriority): Equally priced Orders with a Display Attribute will be ranked in time priority
BOOST_AUTO_TEST_CASE(VerifyEntryPriorityEquallyPricedShownOrdersTradeInTimeOrder) {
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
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
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10000, quantity 150
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(150));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(50LL));
        }
    });
}

// rule EntryPriority: PreMarketOrdersTradeInTheOrderOfTheirEntry
BOOST_AUTO_TEST_CASE(VerifyEntryPriorityPreMarketOrdersTradeInTheOrderOfTheirEntry) {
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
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
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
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

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule PostOnly: PostOnlyThatWouldLockIsPostedAnIncrementInside
// Says (rule PostOnly): would lock or cross a displayed Order at its displayed price on the Nasdaq Book, the Post Only Order may either be adjusted or be cancelled back to the Participant
BOOST_AUTO_TEST_CASE(VerifyPostOnlyPostOnlyThatWouldLockIsPostedAnIncrementInside) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10500, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10500, quantity 100, post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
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

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10500LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10400LL));
        }
        // No Trade Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_6_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; }).size(), 0u);
    });
}

// rule PostOnly: PostOnlyImprovedByACentOrMoreExecutes
// Says (rule PostOnly): it is priced at $1.00 or more and the value of price improvement associated with executing against an Order on the Nasdaq Book (as measured against the original limit price of the Order) equals or exceeds $0.01 per share
BOOST_AUTO_TEST_CASE(VerifyPostOnlyPostOnlyImprovedByACentOrMoreExecutes) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'S', price 10500, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10700, quantity 100, post_only 'P'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10700));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10500LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule MinimumQuantity: MinimumIsMetAcrossSeveralOrders
// Judgement (rule MinimumQuantity): Of the rule's two ways of meeting the minimum on entry - against several orders, or against each of one or more - OUCH names none, and the first is taken.
BOOST_AUTO_TEST_CASE(VerifyMinimumQuantityMinimumIsMetAcrossSeveralOrders) {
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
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
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10000, quantity 200, min_qty 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.min_qty.set(static_cast<std::remove_cvref_t<decltype(m.min_qty.get().value())>>(200));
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule Pegged: MidpointPegRestsAtTheBookMidpoint
// Judgement (rule Pegged): Nasdaq prices a peg from the national best bid and offer; the simulator has no other market, and its own best shown bid and offer stand in.
BOOST_AUTO_TEST_CASE(VerifyPeggedMidpointPegRestsAtTheBookMidpoint) {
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
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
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
        // Send New Order Message on Ipc: order_id 4, symbol 'ZVZZT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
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
            BOOST_CHECK(m->order_id.get().has_value());
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule Pegged: MidpointPegWithNoMidpointIsRejected
// Says (rule Pegged): for Orders with Midpoint Pegging entered through CORE FIX, OUCH or FLITE, if the Inside Bid and Inside Offer are crossed or if there is no Inside Bid and/or Inside Offer, the Order will not be accepted
BOOST_AUTO_TEST_CASE(VerifyPeggedMidpointPegWithNoMidpointIsRejected) {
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
        const std::size_t before_5_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'Q');
        }
        // No Order Rested Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_5_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; }).size(), 0u);
    });
}

// rule Pegged: MidpointPegThatLosesItsMidpointWaitsForTheNext
// Judgement (rule Pegged): An order entered through OUCH that loses its price after it rests waits out of the book for the next: the rule cancels one given no permissible pegging price "within one second after the Order was removed" only for "An Order entered through RASH or FIX with Pegging" (Rule 4703(d)).
BOOST_AUTO_TEST_CASE(VerifyPeggedMidpointPegThatLosesItsMidpointWaitsForTheNext) {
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
        // Send New Order Message on Ipc: order_id 3, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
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
        // Send Cancel Order Message on Ipc: order_id 2, symbol 'ZVZZT'
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            send(sim::IpcType::CancelOrder, m);
        }
        // Send New Order Message on Ipc: order_id 4, symbol 'ZVZZT', side 'S', price 10100, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10100));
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
        const std::size_t before_16_ipc = heard.ipc.size();
        // Send New Order Message on Ipc: order_id 5, symbol 'ZVZZT', side 'S', price 9950, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(9950));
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

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 5u);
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
            BOOST_CHECK(m->order_id.get().has_value());
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
        }
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[4].data()) + 3);
            BOOST_CHECK(m->order_id.get().has_value());
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(9950LL));
        }
        // Every Order Canceled Message the engine said, in the order said.
        auto ipc_order_canceled_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderCanceled; });
        BOOST_REQUIRE_EQUAL(ipc_order_canceled_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_canceled_message::parse(reinterpret_cast<std::byte*>(ipc_order_canceled_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(9950LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // No Order Eliminated Message the engine said from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(heard.ipc, before_16_ipc, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; }).size(), 0u);
    });
}

// rule Pegged: PegEnteredPostMarketIsRefusedPeggingNotAllowed
// Says (rule Pegged): Pegging is available only during Regular Market Hours
BOOST_AUTO_TEST_CASE(VerifyPeggedPegEnteredPostMarketIsRefusedPeggingNotAllowed) {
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
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'X'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'F'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('F'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10500, quantity 100, peg 'M'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10500));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.peg.set(static_cast<std::remove_cvref_t<decltype(m.peg.get().value())>>('M'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('N'));   // unstated: an order asking for nothing more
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
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'W');
        }
    });
}

// rule CrossOnly: OnOpenOrderLeftAfterTheCrossIsCanceled
// Says (rule CrossOnly): any unexecuted portion of this order will automatically be canceled immediately after the cross completes
BOOST_AUTO_TEST_CASE(VerifyCrossOnlyOnOpenOrderLeftAfterTheCrossIsCanceled) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 200, cross_type 'O'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('O'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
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

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'O');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// rule CrossOnly: ClosingCrossMatchesItsOwnOrders
BOOST_AUTO_TEST_CASE(VerifyCrossOnlyClosingCrossMatchesItsOwnOrders) {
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
        // Send New Order Message on Ipc: order_id 1, symbol 'ZVZZT', side 'B', price 10000, quantity 100, cross_type 'C'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('C'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'S', price 10000, quantity 100, cross_type 'C'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.cross_type.get().value())>>('C'));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('0'));   // unstated: an order asking for nothing more
            m.display.set(static_cast<std::remove_cvref_t<decltype(m.display.get().value())>>('Y'));   // unstated: an order asking for nothing more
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
        // Send Phase Request Message on Ipc: phase_change 'L'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('L'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'X'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('X'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'F'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('F'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'C');
        }
    });
}

// rule CrossOnly: IocCollectedInAHaltIsCanceledAfterTheHaltCross
// Says (rule CrossOnly): any unexecuted portion of this order will automatically be canceled immediately after the cross completes
// Does (rule CrossOnly): waits aside until that cross collects, joins it, and what is left of it once the cross completes is canceled
BOOST_AUTO_TEST_CASE(VerifyCrossOnlyIocCollectedInAHaltIsCanceledAfterTheHaltCross) {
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
        // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'H', reason 'O1'
        {
            sim::ipc_ns::phase_request_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            m.reason.set(static_cast<std::remove_cvref_t<decltype(m.reason.get().value())>>("O1"));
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
        // Send New Order Message on Ipc: order_id 2, symbol 'ZVZZT', side 'B', price 10000, quantity 200, time_in_force '3'
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.symbol.set(std::string_view{"ZVZZT"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>('3'));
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
        // Send Phase Request Message on Ipc: symbol 'ZVZZT', phase_change 'R'
        {
            sim::ipc_ns::phase_request_message m{};
            m.symbol.set(std::string_view{"ZVZZT"});
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Phase Announced Message the engine said, in the order said.
        auto ipc_phase_announced_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::PhaseAnnounced; });
        BOOST_REQUIRE_EQUAL(ipc_phase_announced_message.size(), 11u);
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[0].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[1].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'S');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[2].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZWZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[3].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZWZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'S');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[4].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZXZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'O');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[5].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZXZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'S');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[6].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[7].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZWZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[8].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZXZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'Q');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[9].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'H');
        }
        {
            const auto* m = sim::ipc_ns::phase_announced_message::parse(reinterpret_cast<std::byte*>(ipc_phase_announced_message[10].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->announcement.get().value()), 'T');
        }
        // Every Cross Completed Message the engine said, in the order said.
        auto ipc_cross_completed_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::CrossCompleted; });
        BOOST_REQUIRE_EQUAL(ipc_cross_completed_message.size(), 4u);
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[0].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[1].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZWZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[2].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZXZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = sim::ipc_ns::cross_completed_message::parse(reinterpret_cast<std::byte*>(ipc_cross_completed_message[3].data()) + 3);
            BOOST_REQUIRE(m->symbol.get().has_value());
            BOOST_CHECK_EQUAL(m->symbol.get_trimmed().value(), std::string_view("ZVZZT"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_REQUIRE(m->price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->auction.get().value()), 'I');
        }
        // Every Order Eliminated Message the engine said, in the order said.
        auto ipc_order_eliminated_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderEliminated; });
        BOOST_REQUIRE_EQUAL(ipc_order_eliminated_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_eliminated_message::parse(reinterpret_cast<std::byte*>(ipc_order_eliminated_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

