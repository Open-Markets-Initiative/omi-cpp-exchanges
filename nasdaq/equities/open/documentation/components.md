# Nasdaq Stock Market Open Components

Each component is a process of its own where the components run apart. Its heading leads to its directory.
What one reads and writes is as its part states it, in the part's own model; a component naming no part is not a
part of its own yet, so nothing states what it reads and writes.

## Gateways

### [`gatewaymakerbasic`](../system/gateways/gatewaymakerbasic)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewaymakerbasic/`](../system/gateways/gatewaymakerbasic) and [`distributed/gateways/gatewaymakerbasic/`](../distributed/gateways/gatewaymakerbasic), on machine `entry`.

### [`gatewaytakerbasic`](../system/gateways/gatewaytakerbasic)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewaytakerbasic/`](../system/gateways/gatewaytakerbasic) and [`distributed/gateways/gatewaytakerbasic/`](../distributed/gateways/gatewaytakerbasic), on machine `entry`.

### [`gatewayreplay`](../system/gateways/gatewayreplay)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewayreplay/`](../system/gateways/gatewayreplay) and [`distributed/gateways/gatewayreplay/`](../distributed/gateways/gatewayreplay), on machine `entry`.

### [`gatewayrequests`](../system/gateways/gatewayrequests)

The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages.

Part: `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message
- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message
- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

In [`system/gateways/gatewayrequests/`](../system/gateways/gatewayrequests) and [`distributed/gateways/gatewayrequests/`](../distributed/gateways/gatewayrequests), on machine `entry`.

## Boards

### [`engine`](../system/boards/engine)

The matching engine: one engine over every symbol the venue lists, matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the OUCH gateway and the TotalView feed.

Part: `Nasdaq.NsmEquities.Equities.Open.Matching.Engine`

Reads:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, reduce_order_message, instrument_message

Writes:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, order_replaced_message, order_reduced_message, cancel_pending_message, reduce_refused_message, instrument_message

In [`system/boards/engine/`](../system/boards/engine) and [`distributed/boards/engine/`](../distributed/boards/engine), on machine `matching`.

## Operations

### [`sequencer`](../system/operations/sequencer)

The sequencer in front of the matching engine: everything bound for the engine put in one order, each message stamped with its place in that order and the time it was put there, and handed on.

Part: `Nasdaq.NsmEquities.Equities.Open.Inbound.Sequencer`

Reads:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, reduce_order_message
- `Nasdaq.NsmEquities.InstrumentStore.Ipc.v2026`: instrument_message

Writes:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, reduce_order_message, instrument_message

In [`system/operations/sequencer/`](../system/operations/sequencer) and [`distributed/operations/sequencer/`](../distributed/operations/sequencer), on machine `matching`.

### [`store`](../system/operations/store)

The instrument store: each instrument the venue lists said once as it starts, in the Instrument Message, to the sequencer of the engine that trades it, which puts every one in its engine's order before anything else; the engine says each on to the gateways and the feeds.

Part: `Nasdaq.NsmEquities.Equities.Open.Instruments.Store`

Reads: nothing.

Writes:

- `Nasdaq.NsmEquities.InstrumentStore.Ipc.v2026`: instrument_message

In [`system/operations/store/`](../system/operations/store) and [`distributed/operations/store/`](../distributed/operations/store), on machine `matching`.

### [`totalview`](../system/operations/totalview)

TotalView-ITCH 5.0 over MoldUDP64, multicast: every displayable order as it rests, executes, is replaced and leaves, every trade and cross, the imbalances and the day's events of the venue, each message made by the transforms from an event of the venue's engines, until End of Messages ends the session.

Part: `Nasdaq.NsmEquities.Equities.Open.TotalView.Feed`

Reads:

- `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: order_rested_message, trade_message, order_canceled_message, order_replaced_message, order_reduced_message, order_eliminated_message

Writes:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message

In [`system/operations/totalview/`](../system/operations/totalview) and [`distributed/operations/totalview/`](../distributed/operations/totalview), on machine `data`.

### [`glimpse`](../system/operations/glimpse)

GLIMPSE 5.0 over SoupBinTCP: each displayable order as the TotalView feed leaves it, served to a client as it logs in, then End of Snapshot naming the TotalView sequence number to go on from.

Part: `Nasdaq.NsmEquities.Equities.Open.Glimpse.Recovery`

Reads:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message

Writes:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message
- `Nasdaq.NsmEquities.TotalView.Glimpse.v5.0.2026`: end_of_snapshot_message

In [`system/operations/glimpse/`](../system/operations/glimpse) and [`distributed/operations/glimpse/`](../distributed/operations/glimpse), on machine `recovery`.

### [`totalviewtcp`](../system/operations/totalviewtcp)

TotalView-ITCH 5.0 over SoupBinTCP: the TotalView feed's sequenced stream, replayed from the sequence number a client logs in with, then live.

Part: `Nasdaq.NsmEquities.Equities.Open.TotalViewTcp.Recovery`

Reads:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message

Writes:

- `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message

In [`system/operations/totalviewtcp/`](../system/operations/totalviewtcp) and [`distributed/operations/totalviewtcp/`](../distributed/operations/totalviewtcp), on machine `recovery`.

### [`rings`](../system/operations/rings)

Makes the links in shared memory, and removes them: run by `launch.sh`, not by hand.

## Participants

### [`makerbasic`](../system/participants/makerbasic)

The trader MakerBasic, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading ZVZZT, logged in as MAKER1.

Part: `Nasdaq.NsmEquities.Equities.Open.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message

In [`system/participants/makerbasic/`](../system/participants/makerbasic) and [`distributed/participants/makerbasic/`](../distributed/participants/makerbasic), on machine `participants`.

### [`takerbasic`](../system/participants/takerbasic)

The trader TakerBasic, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading ZVZZT, logged in as TAKER1.

Part: `Nasdaq.NsmEquities.Equities.Open.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message

In [`system/participants/takerbasic/`](../system/participants/takerbasic) and [`distributed/participants/takerbasic/`](../distributed/participants/takerbasic), on machine `participants`.

### [`replay`](../system/participants/replay)

The trader Replay, a capture trading through the venue's own order entry.

Strategy Capture, logged in as REPLAY.

Part: `Nasdaq.NsmEquities.Equities.Open.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message

In [`system/participants/replay/`](../system/participants/replay) and [`distributed/participants/replay/`](../distributed/participants/replay), on machine `participants`.

### [`requests`](../system/participants/requests)

The trader Requests, a capture trading through the venue's own order entry.

Strategy Capture, logged in as ASKER1.

Part: `Nasdaq.NsmEquities.Equities.Open.Participants`

Reads:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message

Writes:

- `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message

In [`system/participants/requests/`](../system/participants/requests) and [`distributed/participants/requests/`](../distributed/participants/requests), on machine `participants`.
