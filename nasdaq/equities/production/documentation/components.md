# Nasdaq Stock Market Production Components

Each component is a process of its own where the components run apart. Its heading leads to its directory.
What one reads and writes is as its part states it, in the part's own model; a component naming no part is not a
part of its own yet, so nothing states what it reads and writes.

## Gateways

### [`gatewaymakerbasic`](../system/gateways/gatewaymakerbasic)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, trade_broken_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewaymakerbasic/`](../system/gateways/gatewaymakerbasic) and [`distributed/gateways/gatewaymakerbasic/`](../distributed/gateways/gatewaymakerbasic), on machine `entry`.

### [`gatewaytakerbasic`](../system/gateways/gatewaytakerbasic)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, trade_broken_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewaytakerbasic/`](../system/gateways/gatewaytakerbasic) and [`distributed/gateways/gatewaytakerbasic/`](../distributed/gateways/gatewaytakerbasic), on machine `entry`.

### [`gatewayreplay`](../system/gateways/gatewayreplay)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, trade_broken_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewayreplay/`](../system/gateways/gatewayreplay) and [`distributed/gateways/gatewayreplay/`](../distributed/gateways/gatewayreplay), on machine `entry`.

### [`gatewayrequests`](../system/gateways/gatewayrequests)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, trade_broken_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewayrequests/`](../system/gateways/gatewayrequests) and [`distributed/gateways/gatewayrequests/`](../distributed/gateways/gatewayrequests), on machine `entry`.

### [`gatewaymakersecond`](../system/gateways/gatewaymakersecond)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, trade_broken_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewaymakersecond/`](../system/gateways/gatewaymakersecond) and [`distributed/gateways/gatewaymakersecond/`](../distributed/gateways/gatewaymakersecond), on machine `entry`.

### [`gatewaytakersecond`](../system/gateways/gatewaytakersecond)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, trade_broken_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewaytakersecond/`](../system/gateways/gatewaytakersecond) and [`distributed/gateways/gatewaytakersecond/`](../distributed/gateways/gatewaytakersecond), on machine `entry`.

### [`gatewayfixmaker`](../system/gateways/gatewayfixmaker)

The gateway members enter orders through in INET FIX 4.2: it converts each FIX request into OUCH and enters it at the OUCH gateway as a client of it, and answers the client in FIX's own messages from what OUCH answers.

Part: `Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway`

Reads:

- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: aiq_canceled_message, broken_trade_message, cancel_pending_message, cancel_reject_message, canceled_message, order_accepted_message, order_executed_message, rejected_order_message, replaced_message

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: cancel_order_message, disable_order_entry_request_message, enable_order_entry_request_message, enter_order_message, mass_cancel_request_message, replace_order_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

In [`system/gateways/gatewayfixmaker/`](../system/gateways/gatewayfixmaker) and [`distributed/gateways/gatewayfixmaker/`](../distributed/gateways/gatewayfixmaker), on machine `entry`.

### [`gatewayfixtaker`](../system/gateways/gatewayfixtaker)

The gateway members enter orders through in INET FIX 4.2: it converts each FIX request into OUCH and enters it at the OUCH gateway as a client of it, and answers the client in FIX's own messages from what OUCH answers.

Part: `Nasdaq.NsmEquities.Equities.Complete.Fix.Gateway`

Reads:

- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: aiq_canceled_message, broken_trade_message, cancel_pending_message, cancel_reject_message, canceled_message, order_accepted_message, order_executed_message, rejected_order_message, replaced_message

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: cancel_order_message, disable_order_entry_request_message, enable_order_entry_request_message, enter_order_message, mass_cancel_request_message, replace_order_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

In [`system/gateways/gatewayfixtaker/`](../system/gateways/gatewayfixtaker) and [`distributed/gateways/gatewayfixtaker/`](../distributed/gateways/gatewayfixtaker), on machine `entry`.

### [`gatewayfixmakerorders`](../system/gateways/gatewayfixmakerorders)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, trade_broken_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewayfixmakerorders/`](../system/gateways/gatewayfixmakerorders) and [`distributed/gateways/gatewayfixmakerorders/`](../distributed/gateways/gatewayfixmakerorders), on machine `entry`.

### [`gatewayfixtakerorders`](../system/gateways/gatewayfixtakerorders)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, trade_broken_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewayfixtakerorders/`](../system/gateways/gatewayfixtakerorders) and [`distributed/gateways/gatewayfixtakerorders/`](../distributed/gateways/gatewayfixtakerorders), on machine `entry`.

### [`totalviewtcp`](../system/gateways/totalviewtcp)

TotalView-ITCH 5.0 over SoupBinTCP: the TotalView feed's sequenced stream, replayed from the sequence number a client logs in with, then live.

Part: `Nasdaq.NsmEquities.Equities.Complete.TotalViewTcp.Recovery`

Reads:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_executed_with_price_message, order_cancel_message, non_cross_trade_message, order_replace_message, system_event_message, ipo_quoting_period_update, stock_trading_action_message, operational_halt_message, luld_auction_collar_message, broken_trade_message, mwcb_status_level_message, mwcb_decline_level_message, stock_directory_message, reg_sho_short_sale_price_test_restricted_indicator_message, market_participant_position_message, cross_trade_message, net_order_imbalance_indicator_message

Writes:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_executed_with_price_message, order_cancel_message, non_cross_trade_message, order_replace_message, system_event_message, ipo_quoting_period_update, stock_trading_action_message, operational_halt_message, luld_auction_collar_message, broken_trade_message, mwcb_status_level_message, mwcb_decline_level_message, stock_directory_message, reg_sho_short_sale_price_test_restricted_indicator_message, market_participant_position_message, cross_trade_message, net_order_imbalance_indicator_message

In [`system/gateways/totalviewtcp/`](../system/gateways/totalviewtcp) and [`distributed/gateways/totalviewtcp/`](../distributed/gateways/totalviewtcp), on machine `recovery`.

## Boards

### [`boarda`](../system/boards/a)

The books of ZVZZT: it matches what the gateways route to it and tells the outbound sequencer what happened.

Part: `Nasdaq.NsmEquities.Equities.Complete.Matching.Engine`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, instrument_message, engine_break_trade_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, phase_announced_message, cross_completed_message, imbalance_indicated_message, order_replaced_message, order_reduced_message, cancel_pending_message, reduce_refused_message, trade_broken_message, price_test_message, instrument_message, book_order_message, book_end_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

In [`system/boards/a/`](../system/boards/a) and [`distributed/boards/a/`](../distributed/boards/a), on machine `matching`.

### [`boardb`](../system/boards/b)

The books of ZWZZT, ZXZZT: it matches what the gateways route to it and tells the outbound sequencer what happened.

Part: `Nasdaq.NsmEquities.Equities.Complete.Matching.Engine`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, instrument_message, engine_break_trade_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, phase_announced_message, cross_completed_message, imbalance_indicated_message, order_replaced_message, order_reduced_message, cancel_pending_message, reduce_refused_message, trade_broken_message, price_test_message, instrument_message, book_order_message, book_end_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

In [`system/boards/b/`](../system/boards/b) and [`distributed/boards/b/`](../distributed/boards/b), on machine `matching`.

### [`standbya`](../distributed/boards/standbya)

The matching engines: every engine the venue binds (A and B, each over its own symbols behind its own inbound sequencer, their events put in one order by the outbound sequencer), each matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the OUCH and FIX gateways and the TotalView feed.

Part: `Nasdaq.NsmEquities.Equities.Complete.Matching.Engine`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, instrument_message, engine_break_trade_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, phase_announced_message, cross_completed_message, imbalance_indicated_message, order_replaced_message, order_reduced_message, cancel_pending_message, reduce_refused_message, trade_broken_message, price_test_message, instrument_message, book_order_message, book_end_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

In [`distributed/boards/standbya/`](../distributed/boards/standbya), on machine `standby`.

### [`standbyb`](../distributed/boards/standbyb)

The matching engines: every engine the venue binds (A and B, each over its own symbols behind its own inbound sequencer, their events put in one order by the outbound sequencer), each matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the OUCH and FIX gateways and the TotalView feed.

Part: `Nasdaq.NsmEquities.Equities.Complete.Matching.Engine`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, instrument_message, engine_break_trade_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, phase_announced_message, cross_completed_message, imbalance_indicated_message, order_replaced_message, order_reduced_message, cancel_pending_message, reduce_refused_message, trade_broken_message, price_test_message, instrument_message, book_order_message, book_end_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

In [`distributed/boards/standbyb/`](../distributed/boards/standbyb), on machine `standby`.

## Operations

### [`outbound`](../system/operations/outbound)

The venue's outbound sequencer: every engine's events put in one order on their way to the gateways and the feeds, the venue's matches numbered once in that order, and a supervisor's Break Trade, which names the venue's number of a match, asked of the engine that made it by its own number.

Part: `Nasdaq.NsmEquities.Equities.Complete.Outbound.Sequencer`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: order_accepted_message, order_refused_message, order_rested_message, trade_message, order_canceled_message, order_eliminated_message, cancel_pending_message, order_replaced_message, order_reduced_message, reduce_refused_message, phase_announced_message, imbalance_indicated_message, cross_completed_message, price_test_message, trade_broken_message, book_order_message, book_end_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, switch_over_message, instrument_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: order_accepted_message, order_refused_message, order_rested_message, trade_message, order_canceled_message, order_eliminated_message, cancel_pending_message, order_replaced_message, order_reduced_message, reduce_refused_message, phase_announced_message, imbalance_indicated_message, cross_completed_message, price_test_message, trade_broken_message, book_order_message, book_end_message, engine_break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, instrument_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

In [`system/operations/outbound/`](../system/operations/outbound) and [`distributed/operations/outbound/`](../distributed/operations/outbound), on machine `matching`.

### [`sequencera`](../system/operations/sequencera)

The sequencer in front of each matching engine: everything bound for the engine - every gateway's orders and cancels, the store's instruments, market operations' and the outbound sequencer's breaks - put in one order, each stamped with its place in that order and the time it was put there, and handed on. It puts the venue's schedule in order itself: each change of phase, and what the day asks of the engine, when its time comes.

Part: `Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, reduce_order_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, engine_break_trade_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message
- `Nasdaq.NsmEquities.InstrumentStore.Ipc.v2026`: instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, instrument_message, engine_break_trade_message, exchange_state_asked_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

In [`system/operations/sequencera/`](../system/operations/sequencera) and [`distributed/operations/sequencera/`](../distributed/operations/sequencera), on machine `matching`.

### [`sequencerb`](../system/operations/sequencerb)

The sequencer in front of each matching engine: everything bound for the engine - every gateway's orders and cancels, the store's instruments, market operations' and the outbound sequencer's breaks - put in one order, each stamped with its place in that order and the time it was put there, and handed on. It puts the venue's schedule in order itself: each change of phase, and what the day asks of the engine, when its time comes.

Part: `Nasdaq.NsmEquities.Equities.Complete.Inbound.Sequencer`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, reduce_order_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, engine_break_trade_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message
- `Nasdaq.NsmEquities.InstrumentStore.Ipc.v2026`: instrument_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, withdraw_orders_message, adjust_schedule_message, make_change_message, instrument_message, engine_break_trade_message, exchange_state_asked_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

In [`system/operations/sequencerb/`](../system/operations/sequencerb) and [`distributed/operations/sequencerb/`](../distributed/operations/sequencerb), on machine `matching`.

### [`store`](../system/operations/store)

The instrument store: each instrument the venue lists said once as it starts, in the Instrument Message, to the sequencer of the engine that trades it, which puts every one in its engine's order before anything else; the engine says each on to the gateways and the feeds.

Part: `Nasdaq.NsmEquities.Equities.Complete.Instruments.Store`

Reads: nothing.

Writes:

- `Nasdaq.NsmEquities.InstrumentStore.Ipc.v2026`: instrument_message

In [`system/operations/store/`](../system/operations/store) and [`distributed/operations/store/`](../distributed/operations/store), on machine `matching`.

### [`exchangestate`](../system/operations/exchangestate)

The exchange state: each security the engine put under the short sale price test during a day, kept under its business date as the day ends, and said to each engine's sequencer as the next starts.

Part: `Nasdaq.NsmEquities.Equities.Complete.ExchangeState`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: exchange_state_asked_message, exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: exchange_state_start_message, exchange_state_restriction_message, exchange_state_end_message

In [`system/operations/exchangestate/`](../system/operations/exchangestate) and [`distributed/operations/exchangestate/`](../distributed/operations/exchangestate), on machine `matching`.

### [`control`](../system/operations/control)

The venue's market operations: it takes what the venue's supervisor asks - a match broken - and puts each request in order with the orders bound for the engines, as the venue's own Break Trade, answering the supervisor whether it did; and the supervisor's cancels of resting orders, changes of phase made now and adjustments of the day's schedule. Real venues run market control apart from matching, so a supervisor's action reaches the engines through their sequencers, as an order does.

Part: `Nasdaq.NsmEquities.Equities.Complete.Market.Operations`

Reads:

- `Nasdaq.NsmEquities.Supervisor.Ipc.v2026`: break_trade_message, switch_over_message, withdraw_orders_message, adjust_schedule_message, make_change_message

Writes:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: break_trade_message, switch_over_message, withdraw_orders_message, adjust_schedule_message, make_change_message
- `Nasdaq.NsmEquities.Supervisor.Ipc.v2026`: asked_message, refused_message

In [`system/operations/control/`](../system/operations/control) and [`distributed/operations/control/`](../distributed/operations/control), on machine `operations`.

### [`totalview`](../system/operations/totalview)

TotalView-ITCH 5.0 over MoldUDP64, multicast: every displayable order as it rests, executes, is replaced and leaves, every trade and cross, the imbalances and the day's events of the venue, each message made by the transforms from an event of the venue's engines, until End of Messages ends the session.

Part: `Nasdaq.NsmEquities.Equities.Complete.TotalView.Feed`

Reads:

- `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`: order_rested_message, trade_message, order_canceled_message, order_replaced_message, order_reduced_message, order_eliminated_message, phase_announced_message, trade_broken_message, price_test_message, cross_completed_message, imbalance_indicated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_executed_with_price_message, order_cancel_message, non_cross_trade_message, order_replace_message, system_event_message, ipo_quoting_period_update, stock_trading_action_message, operational_halt_message, luld_auction_collar_message, broken_trade_message, mwcb_status_level_message, mwcb_decline_level_message, stock_directory_message, reg_sho_short_sale_price_test_restricted_indicator_message, market_participant_position_message, cross_trade_message, net_order_imbalance_indicator_message

In [`system/operations/totalview/`](../system/operations/totalview) and [`distributed/operations/totalview/`](../distributed/operations/totalview), on machine `data`.

### [`glimpse`](../system/operations/glimpse)

GLIMPSE 5.0 over SoupBinTCP: the book as the TotalView feed leaves it - each security's directory, trading action, Reg SHO indicator and operational halt as last published, and each displayable order - served to a client as it logs in, then End of Snapshot naming the TotalView sequence number to go on from.

Part: `Nasdaq.NsmEquities.Equities.Complete.Glimpse.Recovery`

Reads:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_executed_with_price_message, order_cancel_message, non_cross_trade_message, order_replace_message, system_event_message, ipo_quoting_period_update, stock_trading_action_message, operational_halt_message, luld_auction_collar_message, broken_trade_message, mwcb_status_level_message, mwcb_decline_level_message, stock_directory_message, reg_sho_short_sale_price_test_restricted_indicator_message, market_participant_position_message, cross_trade_message, net_order_imbalance_indicator_message

Writes:

- `Nasdaq.NsmEquities.TotalView.Glimpse.v5.0.2026`: system_event_message, stock_directory_message, stock_trading_action_message, operational_halt_message, end_of_snapshot_message
- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: reg_sho_short_sale_price_test_restricted_indicator_message, add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message

In [`system/operations/glimpse/`](../system/operations/glimpse) and [`distributed/operations/glimpse/`](../distributed/operations/glimpse), on machine `recovery`.

### [`totalviewrerequest`](../system/operations/totalviewrerequest)

TotalView-ITCH 5.0's MoldUDP64 Re-request Server over Udp: a listener that missed messages on the multicast sends a Request Packet naming the session, the first sequence number it missed and how many, and is sent one standard Downstream Packet holding as many of them as fit, numbered as the multicast numbered them, back to where it asked from.

Part: `Nasdaq.NsmEquities.Equities.Production.TotalViewRerequest.Recovery`

Reads:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_executed_with_price_message, order_cancel_message, non_cross_trade_message, order_replace_message, system_event_message, ipo_quoting_period_update, stock_trading_action_message, operational_halt_message, luld_auction_collar_message, broken_trade_message, mwcb_status_level_message, mwcb_decline_level_message, stock_directory_message, reg_sho_short_sale_price_test_restricted_indicator_message, market_participant_position_message, cross_trade_message, net_order_imbalance_indicator_message
- `Nasdaq.Common.Mold64Rerequest.Udp.v1.0`: request_message

Writes:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_executed_with_price_message, order_cancel_message, non_cross_trade_message, order_replace_message, system_event_message, ipo_quoting_period_update, stock_trading_action_message, operational_halt_message, luld_auction_collar_message, broken_trade_message, mwcb_status_level_message, mwcb_decline_level_message, stock_directory_message, reg_sho_short_sale_price_test_restricted_indicator_message, market_participant_position_message, cross_trade_message, net_order_imbalance_indicator_message

In [`system/operations/totalviewrerequest/`](../system/operations/totalviewrerequest) and [`distributed/operations/totalviewrerequest/`](../distributed/operations/totalviewrerequest), on machine `recovery`.

### [`rings`](../system/operations/rings)

Makes the links in shared memory, and removes them: run by `launch.sh`, not by hand.

## Participants

### [`makerbasic`](../system/participants/makerbasic)

The trader MakerBasic, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading ZVZZT, logged in as MAKER1.

Part: `Nasdaq.NsmEquities.Equities.Complete.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest

In [`system/participants/makerbasic/`](../system/participants/makerbasic) and [`distributed/participants/makerbasic/`](../distributed/participants/makerbasic), on machine `participants`.

### [`takerbasic`](../system/participants/takerbasic)

The trader TakerBasic, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading ZVZZT, logged in as TAKER1.

Part: `Nasdaq.NsmEquities.Equities.Complete.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest

In [`system/participants/takerbasic/`](../system/participants/takerbasic) and [`distributed/participants/takerbasic/`](../distributed/participants/takerbasic), on machine `participants`.

### [`replay`](../system/participants/replay)

The trader Replay, a capture trading through the venue's own order entry.

Strategy Capture, logged in as REPLAY.

Part: `Nasdaq.NsmEquities.Equities.Complete.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest

In [`system/participants/replay/`](../system/participants/replay) and [`distributed/participants/replay/`](../distributed/participants/replay), on machine `participants`.

### [`requests`](../system/participants/requests)

The trader Requests, a capture trading through the venue's own order entry.

Strategy Capture, logged in as ASKER1.

Part: `Nasdaq.NsmEquities.Equities.Complete.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest

In [`system/participants/requests/`](../system/participants/requests) and [`distributed/participants/requests/`](../distributed/participants/requests), on machine `participants`.

### [`makersecond`](../system/participants/makersecond)

The trader MakerSecond, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading ZWZZT, logged in as MAKER2.

Part: `Nasdaq.NsmEquities.Equities.Complete.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest

In [`system/participants/makersecond/`](../system/participants/makersecond) and [`distributed/participants/makersecond/`](../distributed/participants/makersecond), on machine `participants`.

### [`takersecond`](../system/participants/takersecond)

The trader TakerSecond, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading ZWZZT, logged in as TAKER2.

Part: `Nasdaq.NsmEquities.Equities.Complete.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest

In [`system/participants/takersecond/`](../system/participants/takersecond) and [`distributed/participants/takersecond/`](../distributed/participants/takersecond), on machine `participants`.

### [`fixmaker`](../system/participants/fixmaker)

The trader FixMaker, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading ZWZZT, logged in as FIXMKR.

Part: `Nasdaq.NsmEquities.Equities.Complete.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest

In [`system/participants/fixmaker/`](../system/participants/fixmaker) and [`distributed/participants/fixmaker/`](../distributed/participants/fixmaker), on machine `participants`.

### [`fixtaker`](../system/participants/fixtaker)

The trader FixTaker, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading ZWZZT, logged in as FIXTKR.

Part: `Nasdaq.NsmEquities.Equities.Complete.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, system_event_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, broken_trade_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: ExecutionReport, OrderCancelReject, OrderPurgeResponse

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OrderEntry.Fix.v4.2`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest, OrderPurgeRequest

In [`system/participants/fixtaker/`](../system/participants/fixtaker) and [`distributed/participants/fixtaker/`](../distributed/participants/fixtaker), on machine `participants`.
