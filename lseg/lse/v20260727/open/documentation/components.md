# London Stock Exchange Open Components

Each component is a process of its own where the components run apart. Its heading leads to its directory.
What one reads and writes is as its part states it, in the part's own model; a component naming no part is not a
part of its own yet, so nothing states what it reads and writes.

## Gateways

### [`gateway1`](../system/gateways/gateway1)

The gateway members enter orders through in the venue's Native Trading Gateway: it admits a client's New Order, Order Cancel Request and Order Cancel/Replace Request, writes each to the engine, and answers the client from the engine's events in Execution Reports; a cancel or amendment naming no order of its user's it answers itself, with an Order Cancel Reject, as it answers one the engine finds no order for, and an order or amendment a field of which it does not take, with a Reject.

Part: `Lseg.Lse.Equities.Open.v20260727.Ntgi.Gateway`

Reads:

- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: new_order_message, order_cancel_request_message, order_cancel_replace_request_message
- `Lseg.Lse.MatchingEngine.Ipc.v2026`: order_accepted_message, order_replaced_message, order_canceled_message, order_eliminated_message, trade_message, order_refused_message, cancel_refused_message

Writes:

- `Lseg.Lse.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message
- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: execution_report_message, order_cancel_reject_message, reject_message

In [`system/gateways/gateway1/`](../system/gateways/gateway1) and [`distributed/gateways/gateway1/`](../distributed/gateways/gateway1), on machine `entry`.

### [`gateway2`](../system/gateways/gateway2)

The gateway members enter orders through in the venue's Native Trading Gateway: it admits a client's New Order, Order Cancel Request and Order Cancel/Replace Request, writes each to the engine, and answers the client from the engine's events in Execution Reports; a cancel or amendment naming no order of its user's it answers itself, with an Order Cancel Reject, as it answers one the engine finds no order for, and an order or amendment a field of which it does not take, with a Reject.

Part: `Lseg.Lse.Equities.Open.v20260727.Ntgi.Gateway`

Reads:

- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: new_order_message, order_cancel_request_message, order_cancel_replace_request_message
- `Lseg.Lse.MatchingEngine.Ipc.v2026`: order_accepted_message, order_replaced_message, order_canceled_message, order_eliminated_message, trade_message, order_refused_message, cancel_refused_message

Writes:

- `Lseg.Lse.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message
- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: execution_report_message, order_cancel_reject_message, reject_message

In [`system/gateways/gateway2/`](../system/gateways/gateway2) and [`distributed/gateways/gateway2/`](../distributed/gateways/gateway2), on machine `entry`.

## Boards

### [`engine`](../system/boards/engine)

The matching engine: one engine over every symbol the venue lists, matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the Native gateway and the GTP feed.

Part: `Lseg.Lse.Equities.Open.v20260727.Matching.Engine`

Reads:

- `Lseg.Lse.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, phase_request_message, imbalance_request_message

Writes:

- `Lseg.Lse.MatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, cancel_refused_message, order_replaced_message, phase_announced_message, cross_completed_message, imbalance_indicated_message, orderbook_price_message

In [`system/boards/engine/`](../system/boards/engine) and [`distributed/boards/engine/`](../distributed/boards/engine), on machine `matching`.

## Operations

### [`ntgirecovery`](../system/operations/ntgirecovery)

The Native Trading Gateway's Recovery Channel. A user logged on at the Real Time Channel logs on here as well, asks with a Missed Message Request for the messages of one partition from a sequence number on, and is answered with a Missed Message Request Ack, the Execution Reports the order entry told it from and including that number, and a Missed Message Report. It keeps every Execution Report the order cache of the pool's gateways tells it, under the user it was told to, and is a component of its own on a port of its own.

Part: `Lseg.Lse.Equities.Open.v20260727.NtgiRecovery.Recovery`

Reads:

- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: execution_report_message
- `Lseg.Millennium.NativeTradingGatewayRecovery.Ntgi.v21.3`: missed_message_request_message

Writes:

- `Lseg.Millennium.NativeTradingGatewayRecovery.Ntgi.v21.3`: missed_message_request_ack_message, missed_message_report_message, execution_report_message

In [`system/operations/ntgirecovery/`](../system/operations/ntgirecovery) and [`distributed/operations/ntgirecovery/`](../distributed/operations/ntgirecovery), on machine `entry`.

### [`ordercache`](../system/operations/ordercache)

The gateway members enter orders through in the venue's Native Trading Gateway: it admits a client's New Order, Order Cancel Request and Order Cancel/Replace Request, writes each to the engine, and answers the client from the engine's events in Execution Reports; a cancel or amendment naming no order of its user's it answers itself, with an Order Cancel Reject, as it answers one the engine finds no order for, and an order or amendment a field of which it does not take, with a Reject.

Part: `Lseg.Lse.Equities.Open.v20260727.Ntgi.Gateway`

Reads:

- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: new_order_message, order_cancel_request_message, order_cancel_replace_request_message
- `Lseg.Lse.MatchingEngine.Ipc.v2026`: order_accepted_message, order_replaced_message, order_canceled_message, order_eliminated_message, trade_message, order_refused_message, cancel_refused_message

Writes:

- `Lseg.Lse.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message
- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: execution_report_message, order_cancel_reject_message, reject_message

In [`system/operations/ordercache/`](../system/operations/ordercache) and [`distributed/operations/ordercache/`](../distributed/operations/ordercache), on machine `matching`.

### [`sequencer`](../system/operations/sequencer)

The sequencer in front of the matching engine: everything bound for the engine put in one order, each message stamped with its place in that order and the time it was put there, and handed on. The simulator's own component.

Part: `Lseg.Lse.Equities.Open.v20260727.Inbound.Sequencer`

Reads:

- `Lseg.Lse.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, phase_request_message, imbalance_request_message

Writes:

- `Lseg.Lse.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, phase_request_message, imbalance_request_message

In [`system/operations/sequencer/`](../system/operations/sequencer) and [`distributed/operations/sequencer/`](../distributed/operations/sequencer), on machine `matching`.

### [`scheduler`](../system/operations/scheduler)

The trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at.

In [`system/operations/scheduler/`](../system/operations/scheduler) and [`distributed/operations/scheduler/`](../distributed/operations/scheduler), on machine `scheduler`.

### [`gtp`](../system/operations/gtp)

The Group Ticker Plant's Level 2 Incremental service, multicast: the open venue's one market data - its start and end of day, each security's status as its day moves, and each order as it is added, amended, traded and deleted, what an auction call would cross at, and each security's opening and closing prices - each message made by the transforms from an event of the venue's engine, what an execution left of an order read from the book the publisher keeps.

Part: `Lseg.Lse.Equities.Open.v20260727.Gtp.Feed`

Reads:

- `Lseg.Lse.MatchingEngine.Ipc.v2026`: phase_announced_message, order_rested_message, order_canceled_message, order_eliminated_message, order_replaced_message, trade_message, cross_completed_message, imbalance_indicated_message, orderbook_price_message

Writes:

- `Lseg.Lse.Level2Incremental.Gtp.v27.3`: system_event_message, instrument_directory_message, instrument_status_message, add_order_incremental_message, order_delete_message, order_modify_message, trade_message, statistics_update_message

In [`system/operations/gtp/`](../system/operations/gtp) and [`distributed/operations/gtp/`](../distributed/operations/gtp), on machine `data`.

### [`rings`](../system/operations/rings)

Makes the links in shared memory, and removes them: run by `launch.sh`, not by hand.

## Participants

### [`makerbasic`](../system/participants/makerbasic)

The trader MakerBasic, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading AAL, logged in as MAKER1.

Part: `Lseg.Lse.Equities.Open.v20260727.Participants`

Reads:

- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: execution_report_message, order_cancel_reject_message, reject_message

Writes:

- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: new_order_message, order_cancel_request_message, order_cancel_replace_request_message

In [`system/participants/makerbasic/`](../system/participants/makerbasic) and [`distributed/participants/makerbasic/`](../distributed/participants/makerbasic), on machine `participants`.

### [`takerbasic`](../system/participants/takerbasic)

The trader TakerBasic, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading AAL, logged in as TAKER1.

Part: `Lseg.Lse.Equities.Open.v20260727.Participants`

Reads:

- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: execution_report_message, order_cancel_reject_message, reject_message

Writes:

- `Lseg.Millennium.NativeTradingGateway.Ntgi.v21.3`: new_order_message, order_cancel_request_message, order_cancel_replace_request_message

In [`system/participants/takerbasic/`](../system/participants/takerbasic) and [`distributed/participants/takerbasic/`](../distributed/participants/takerbasic), on machine `participants`.
