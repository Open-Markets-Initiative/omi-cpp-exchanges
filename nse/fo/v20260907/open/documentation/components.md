# Nse Futures and Options Components

Each component is a process of its own where the components run apart. Its heading leads to its directory.
What one reads and writes is as its part states it, in the part's own model; a component naming no part is not a
part of its own yet, so nothing states what it reads and writes.

## Gateways

### [`gateway`](../system/gateways/gateway)

The gateway every client enters orders through in NNF 9.50 over Tcp. It admits an order entry, a modification, a change of price alone and a cancellation request; refuses itself, with an Order Response, an entry or modification stating what the venue does not take - a book type it does not run, all-or-none, GTC, a good-till date, MF, MIT, a stop loss flag or trigger price out of place, or a quantity above its contract's freeze; writes the rest to the engine; and answers the client from the engine's events: an order confirmation, a modification confirmation, a trade confirmation to each side of a trade and as a stop loss order is triggered, a cancellation confirmation for an order cancelled or eliminated, and an Order Response for an entry or modification the engine refuses.

Part: `NseIndia.NseFo.FuturesAndOptions.Open.v20260907.Nnf.Gateway`

Reads:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message
- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Open`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, order_replaced_message, order_triggered_message, trade_message

Writes:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Open`: new_order_message, replace_order_message, cancel_order_message
- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message

In [`system/gateways/gateway/`](../system/gateways/gateway) and [`distributed/gateways/gateway/`](../distributed/gateways/gateway), on machine `entry`.

## Boards

### [`engine`](../system/boards/engine)

The book: it matches what it is sent and emits what happened.

In [`system/boards/engine/`](../system/boards/engine) and [`distributed/boards/engine/`](../distributed/boards/engine), on machine `matching`.

## Operations

### [`mtbt`](../system/operations/mtbt)

MTBT 7.1 over Udp multicast, one message per packet under the stream header: a new order as the book takes it, before any trade it makes, every modification and cancellation - an order eliminated is published as cancelled - and every trade, each message made by the transforms from an event of the venue's engine. No recovery of the feed is served.

Part: `NseIndia.NseFo.FuturesAndOptions.Open.v20260907.Mtbt.Feed`

Reads:

- `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Open`: order_published_message, order_canceled_message, order_eliminated_message, order_replaced_message, trade_message

Writes:

- `NseIndia.NseFo.Mtbt.Tbt.v7.1`: heartbeat_message, new_order_message, order_cancellation_message, order_modification_message, trade_message

In [`system/operations/mtbt/`](../system/operations/mtbt) and [`distributed/operations/mtbt/`](../distributed/operations/mtbt), on machine `data`.

### [`rings`](../system/operations/rings)

Makes the links in shared memory, and removes them: run by `launch.sh`, not by hand.

## Participants

### [`makerbasic`](../system/participants/makerbasic)

The trader MakerBasic, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading BANKNIFTY26DEC, logged in as 10001.

Part: `NseIndia.NseFo.FuturesAndOptions.Open.v20260907.Participants`

Reads:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message

Writes:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message

In [`system/participants/makerbasic/`](../system/participants/makerbasic) and [`distributed/participants/makerbasic/`](../distributed/participants/makerbasic), on machine `participants`.

### [`takerbasic`](../system/participants/takerbasic)

The trader TakerBasic, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading BANKNIFTY26DEC, logged in as 10002.

Part: `NseIndia.NseFo.FuturesAndOptions.Open.v20260907.Participants`

Reads:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, invalid_message_length_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message

Writes:

- `NseIndia.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, price_modification_message, order_cancellation_request_message, kill_switch_request_message

In [`system/participants/takerbasic/`](../system/participants/takerbasic) and [`distributed/participants/takerbasic/`](../distributed/participants/takerbasic), on machine `participants`.
