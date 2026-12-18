# Odx Equities Complete Components

Each component is a process of its own where the components run apart. Its heading leads to its directory.
What one reads and writes is as its part states it, in the part's own model; a component naming no part is not a
part of its own yet, so nothing states what it reads and writes.

## Gateways

### [`gatewaymakerbasic`](../system/gateways/gatewaymakerbasic)

The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's.

Part: `Odx.OdxEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message
- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message

Writes:

- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message
- `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message

In [`system/gateways/gatewaymakerbasic/`](../system/gateways/gatewaymakerbasic) and [`distributed/gateways/gatewaymakerbasic/`](../distributed/gateways/gatewaymakerbasic), on machine `entry`.

### [`gatewaytakerbasic`](../system/gateways/gatewaytakerbasic)

The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's.

Part: `Odx.OdxEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message
- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message

Writes:

- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message
- `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message

In [`system/gateways/gatewaytakerbasic/`](../system/gateways/gatewaytakerbasic) and [`distributed/gateways/gatewaytakerbasic/`](../distributed/gateways/gatewaytakerbasic), on machine `entry`.

### [`gatewayreplay`](../system/gateways/gatewayreplay)

The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's.

Part: `Odx.OdxEquities.Equities.Complete.Ouch.Gateway`

Reads:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message
- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message

Writes:

- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message
- `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message

In [`system/gateways/gatewayreplay/`](../system/gateways/gatewayreplay) and [`distributed/gateways/gatewayreplay/`](../distributed/gateways/gatewayreplay), on machine `entry`.

## Boards

### [`engine`](../system/boards/engine)

The book: it matches what it is sent and emits what happened.

In [`system/boards/engine/`](../system/boards/engine) and [`distributed/boards/engine/`](../distributed/boards/engine), on machine `matching`.

## Operations

### [`sequencer`](../system/operations/sequencer)

The sequencer in front of the matching engine: everything bound for the engine - every gateway's orders, replaces and cancels, and the day's changes of phase - put in one order before the engine sees it, each stamped with its place in that order and the time it was put there, and handed on. ODX's documents do not say how its PTS orders its gateways' messages: the simulator's choice.

Part: `Odx.OdxEquities.Equities.Complete.Inbound.Sequencer`

Reads:

- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message

Writes:

- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message

In [`system/operations/sequencer/`](../system/operations/sequencer) and [`distributed/operations/sequencer/`](../distributed/operations/sequencer), on machine `matching`.

### [`scheduler`](../system/operations/scheduler)

The trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at.

In [`system/operations/scheduler/`](../system/operations/scheduler) and [`distributed/operations/scheduler/`](../distributed/operations/scheduler), on machine `scheduler`.

### [`itch`](../system/operations/itch)

ITCH 2.2 over MoldUDP64, multicast: the day's system events and the orderbook's trading state as the day changes, the tick sizes and the orderbook directory at its start, and each order as it rests, executes, is replaced and leaves, each message made by the transforms from an event of the venue's engine.

Part: `Odx.OdxEquities.Equities.Complete.Itch.Feed`

Reads:

- `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: order_rested_message, trade_message, order_canceled_message, order_replaced_message, phase_announced_message

Writes:

- `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message

In [`system/operations/itch/`](../system/operations/itch) and [`distributed/operations/itch/`](../distributed/operations/itch), on machine `data`.

### [`glimpse`](../system/operations/glimpse)

GLIMPSE 2.0 over SoupBinTCP: the book as the ITCH feed leaves it - the day's Start of Messages and, once sent, its End of Messages, the tick sizes, the orderbook directory, the orderbook's latest trading state and each resting order - served to a client as it logs in, then End of Snapshot naming the ITCH sequence number to go on from.

Part: `Odx.OdxEquities.Equities.Complete.Glimpse.Recovery`

Reads:

- `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message

Writes:

- `Odx.OdxEquities.Pts.Glimpse.v2.0`: system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message, end_of_snapshot_message, order_added_message

In [`system/operations/glimpse/`](../system/operations/glimpse) and [`distributed/operations/glimpse/`](../distributed/operations/glimpse), on machine `recovery`.

### [`itchtcp`](../system/operations/itchtcp)

ITCH 2.2 over SoupBinTCP: the ITCH feed's sequenced stream, replayed from the sequence number a client logs in with, then live, under the feed's own session and numbering.

Part: `Odx.OdxEquities.Equities.Complete.ItchTcp.Recovery`

Reads:

- `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message

Writes:

- `Odx.OdxEquities.TcpPts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message

In [`system/operations/itchtcp/`](../system/operations/itchtcp) and [`distributed/operations/itchtcp/`](../distributed/operations/itchtcp), on machine `recovery`.

### [`rings`](../system/operations/rings)

Makes the links in shared memory, and removes them: run by `launch.sh`, not by hand.

## Participants

### [`makerbasic`](../system/participants/makerbasic)

The trader MakerBasic, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading 9999, logged in as MAKER1.

Part: `Odx.OdxEquities.Equities.Complete.Participants`

Reads:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message

Writes:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message

In [`system/participants/makerbasic/`](../system/participants/makerbasic) and [`distributed/participants/makerbasic/`](../distributed/participants/makerbasic), on machine `participants`.

### [`takerbasic`](../system/participants/takerbasic)

The trader TakerBasic, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading 9999, logged in as TAKER1.

Part: `Odx.OdxEquities.Equities.Complete.Participants`

Reads:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message

Writes:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message

In [`system/participants/takerbasic/`](../system/participants/takerbasic) and [`distributed/participants/takerbasic/`](../distributed/participants/takerbasic), on machine `participants`.

### [`replay`](../system/participants/replay)

The trader Replay, a capture trading through the venue's own order entry.

Strategy Capture, logged in as REPLAY.

Part: `Odx.OdxEquities.Equities.Complete.Participants`

Reads:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message

Writes:

- `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message

In [`system/participants/replay/`](../system/participants/replay) and [`distributed/participants/replay/`](../distributed/participants/replay), on machine `participants`.
