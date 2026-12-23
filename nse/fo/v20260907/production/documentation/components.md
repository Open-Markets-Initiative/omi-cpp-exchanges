# Nse Futures and Options Production Components

Each component is a process of its own where the components run apart. Its heading leads to its directory.
What one reads and writes is as its part states it, in the part's own model; a component naming no part is not a
part of its own yet, so nothing states what it reads and writes.

## Gateways

### [`gateway`](../system/gateways/gateway)

The gateway every client enters orders through in NNF 9.50 over Tcp. It admits an order entry, a modification, a change of price alone and a cancellation request; refuses itself, with an Order Response, an entry or modification stating what the venue does not take - a book type it does not run, all-or-none, GTC, a good-till date, MF, MIT, a stop loss flag or trigger price out of place, or a quantity above its contract's freeze; writes the rest to the engine; and answers the client from the engine's events: an order confirmation, a modification confirmation, a trade confirmation to each side of a trade and as a stop loss order is triggered, a cancellation confirmation for an order cancelled or eliminated, and an Order Response for an entry or modification the engine refuses and for a cancellation its day does not take. An order the venue modifies itself - what the pre-open call auction left of a market order, made a limit order at the equilibrium price - is told with a modification confirmation as modified by the exchange.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Nnf.Gateway`

Reads:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message
- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, cancel_refused_message, order_replaced_message, order_triggered_message, trade_message, phase_announced_message, trade_broken_message

Writes:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: new_order_message, replace_order_message, cancel_order_message
- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message

In [`system/gateways/gateway/`](../system/gateways/gateway) and [`distributed/gateways/gateway/`](../distributed/gateways/gateway), on machine `entry`.

### [`gatewaynnfdirect`](../system/gateways/gatewaynnfdirect)

The gateway a client enters orders through in NNF's direct interface, version 9.50, over Tcp: a box registers in the clear, signs on and logs in, and every message after its registration is sealed. It admits, refuses and answers as the Nnf gateway does - the same requests, the same refusals and the same confirmations - into the same engine. A box it does not hold is refused at registration.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.NnfDirect.Gateway`

Reads:

- `NseIndia.NseFo.OrderEntry.NnfDirect.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message
- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, cancel_refused_message, order_replaced_message, order_triggered_message, trade_message, phase_announced_message, trade_broken_message

Writes:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: new_order_message, replace_order_message, cancel_order_message
- `NseIndia.NseFo.OrderEntry.NnfDirect.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message

In [`system/gateways/gatewaynnfdirect/`](../system/gateways/gatewaynnfdirect) and [`distributed/gateways/gatewaynnfdirect/`](../distributed/gateways/gatewaynnfdirect), on machine `entry`.

## Boards

### [`engine`](../system/boards/engine)

The matching engine: one engine over the contract the venue lists, matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the NNF gateway, the NNF direct gateway and the MTBT feed.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Matching.Engine`

Reads:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: new_order_message, replace_order_message, cancel_order_message, phase_request_message, imbalance_request_message, break_trade_message, withdraw_orders_message, market_state_decision_message

Writes:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: order_accepted_message, order_rested_message, order_published_message, order_canceled_message, order_eliminated_message, order_refused_message, cancel_refused_message, order_replaced_message, order_triggered_message, trade_message, phase_announced_message, cross_completed_message, imbalance_indicated_message, trade_broken_message

In [`system/boards/engine/`](../system/boards/engine) and [`distributed/boards/engine/`](../distributed/boards/engine), on machine `matching`.

## Operations

### [`sequencer`](../system/operations/sequencer)

The sequencer in front of the matching engine: everything bound for the engine - every NNF gateway's orders, modifications and cancels, the trading day's phase and imbalance requests and its decisions on suspensions, and the trades market operations cancels - put in one order, each message stamped with its place in that order and the time it was put there, journaled, and handed on.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Inbound.Sequencer`

Reads:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: new_order_message, replace_order_message, cancel_order_message, phase_request_message, imbalance_request_message, break_trade_message, withdraw_orders_message, market_state_decision_message

Writes:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: new_order_message, replace_order_message, cancel_order_message, phase_request_message, imbalance_request_message, break_trade_message, withdraw_orders_message, market_state_decision_message

In [`system/operations/sequencer/`](../system/operations/sequencer) and [`distributed/operations/sequencer/`](../distributed/operations/sequencer), on machine `matching`.

### [`control`](../system/operations/control)

The venue's market operations: it takes what the venue's supervisor asks - a trade cancelled - and puts each request in order with the orders bound for the engine, answering the supervisor whether it did. A suspension of a contract or its revocation it asks the trading day, which decides it, and answers the supervisor with the decision.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Market.Operations`

Reads:

- `NseIndia.NseFo.Supervisor.Ipc.v2026`: break_trade_message, market_state_message, withdraw_orders_message
- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: market_state_decision_message

Writes:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: break_trade_message, market_state_request_message, withdraw_orders_message
- `NseIndia.NseFo.Supervisor.Ipc.v2026`: decided_message, asked_message, refused_message

In [`system/operations/control/`](../system/operations/control) and [`distributed/operations/control/`](../distributed/operations/control), on machine `operations`.

### [`scheduler`](../system/operations/scheduler)

The trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at.

In [`system/operations/scheduler/`](../system/operations/scheduler) and [`distributed/operations/scheduler/`](../distributed/operations/scheduler), on machine `scheduler`.

### [`mtbt`](../system/operations/mtbt)

MTBT 7.1 over Udp multicast, one message per packet under the stream header: a new order as the book takes it, before any trade it makes, every modification and cancellation - an order eliminated is published as cancelled - and every trade, each message made by the transforms from an event of the venue's engine. A client that misses ticks recovers them from the tick recovery service, and the book from the order book snapshot service.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Mtbt.Feed`

Reads:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`: order_published_message, order_canceled_message, order_eliminated_message, order_replaced_message, trade_message, trade_broken_message

Writes:

- `NseIndia.NseFo.Mtbt.Tbt.v7.1`: heartbeat_message, new_order_message, order_cancellation_message, order_modification_message, trade_message, trade_cancel_message

In [`system/operations/mtbt/`](../system/operations/mtbt) and [`distributed/operations/mtbt/`](../distributed/operations/mtbt), on machine `data`.

### [`recovery`](../system/operations/recovery)

MTBT 7.1 tick recovery over Tcp, NSE's Mtbt Recovery Server: a client names the feed's stream and a run of its sequence numbers in a Tick Data Recovery Request, and is answered with a Tick Data Recovery Response, then, where it is accepted, those ticks as the Mtbt feed published them, each under the stream header with its own sequence number. A run longer than 300,000 messages is refused.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Recovery.Recovery`

Reads:

- `NseIndia.NseFo.Mtbt.Tbt.v7.1`: new_order_message, order_cancellation_message, order_modification_message, trade_message, trade_cancel_message
- `NseIndia.NseFo.Recovery.Tbt.v7.1`: tick_data_recovery_request_message

Writes:

- `NseIndia.NseFo.Recovery.Tbt.v7.1`: tick_data_recovery_response_message, new_order_message, order_cancellation_message, order_modification_message, trade_message, trade_cancel_message

In [`system/operations/recovery/`](../system/operations/recovery) and [`distributed/operations/recovery/`](../distributed/operations/recovery), on machine `recovery`.

### [`snapshot`](../system/operations/snapshot)

MTBT 7.1 order book snapshot recovery over Tcp, NSE's Order Book Snapshot Recovery Server: a client names the feed's stream in an Order Book Snapshot Recovery Request, and is answered with an Orderbook Snapshot Recovery Response, then, where it is accepted, the book as last taken - kept from what the Mtbt feed publishes, and taken again once 30 seconds old - each outstanding order a New Order behind one Snapshot Header.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Snapshot.Recovery`

Reads:

- `NseIndia.NseFo.Mtbt.Tbt.v7.1`: new_order_message, order_cancellation_message, order_modification_message, trade_message, trade_cancel_message
- `NseIndia.NseFo.Snapshot.Tbt.v7.1`: order_book_snapshot_recovery_request_message

Writes:

- `NseIndia.NseFo.Snapshot.Tbt.v7.1`: order_book_snapshot_recovery_response_message, new_order_message

In [`system/operations/snapshot/`](../system/operations/snapshot) and [`distributed/operations/snapshot/`](../distributed/operations/snapshot), on machine `recovery`.

### [`rings`](../system/operations/rings)

Makes the links in shared memory, and removes them: run by `launch.sh`, not by hand.

## Participants

### [`makerbasic`](../system/participants/makerbasic)

The trader MakerBasic, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading BANKNIFTY26DEC, logged in as 10001.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Participants`

Reads:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message
- `NseIndia.NseFo.OrderEntry.NnfDirect.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message

Writes:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message
- `NseIndia.NseFo.OrderEntry.NnfDirect.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message

In [`system/participants/makerbasic/`](../system/participants/makerbasic) and [`distributed/participants/makerbasic/`](../distributed/participants/makerbasic), on machine `participants`.

### [`takerbasic`](../system/participants/takerbasic)

The trader TakerBasic, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading BANKNIFTY26DEC, logged in as 10002.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Participants`

Reads:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message
- `NseIndia.NseFo.OrderEntry.NnfDirect.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message

Writes:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message
- `NseIndia.NseFo.OrderEntry.NnfDirect.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message

In [`system/participants/takerbasic/`](../system/participants/takerbasic) and [`distributed/participants/takerbasic/`](../distributed/participants/takerbasic), on machine `participants`.

### [`directmaker`](../system/participants/directmaker)

The trader DirectMaker, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading BANKNIFTY26DEC, logged in as 10003.

Part: `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Participants`

Reads:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message
- `NseIndia.NseFo.OrderEntry.NnfDirect.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message

Writes:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message
- `NseIndia.NseFo.OrderEntry.NnfDirect.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message

In [`system/participants/directmaker/`](../system/participants/directmaker) and [`distributed/participants/directmaker/`](../distributed/participants/directmaker), on machine `participants`.
