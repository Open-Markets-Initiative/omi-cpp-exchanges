# Investors Exchange Equities Open Components

Each component is a process of its own where the components run apart. Its heading leads to its directory.
What one reads and writes is as its part states it, in the part's own model; a component naming no part is not a
part of its own yet, so nothing states what it reads and writes.

## Gateways

### [`gatewaymakerbasic`](../system/gateways/gatewaymakerbasic)

The gateway members enter orders through in IEX's FIX: it admits a client's New Order Single, Order Cancel Request and Order Cancel/Replace Request, writes each to the engine, and answers the client from the engine's events in Execution Reports and Order Cancel Rejects.

Part: `Iex.IexEquities.Equities.Open.Fix.Gateway`

Reads:

- `Iex.IexEquities.OrderEntry.Fix.v3.12`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest
- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: order_accepted_message, order_refused_message, trade_message, order_rested_message, order_canceled_message, order_reduced_message, order_eliminated_message, order_replaced_message, cancel_refused_message, instrument_message

Writes:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message
- `Iex.IexEquities.OrderEntry.Fix.v3.12`: ExecutionReport, OrderCancelReject

In [`system/gateways/gatewaymakerbasic/`](../system/gateways/gatewaymakerbasic) and [`distributed/gateways/gatewaymakerbasic/`](../distributed/gateways/gatewaymakerbasic), on machine `entry`.

### [`gatewaytakerbasic`](../system/gateways/gatewaytakerbasic)

The gateway members enter orders through in IEX's FIX: it admits a client's New Order Single, Order Cancel Request and Order Cancel/Replace Request, writes each to the engine, and answers the client from the engine's events in Execution Reports and Order Cancel Rejects.

Part: `Iex.IexEquities.Equities.Open.Fix.Gateway`

Reads:

- `Iex.IexEquities.OrderEntry.Fix.v3.12`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest
- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: order_accepted_message, order_refused_message, trade_message, order_rested_message, order_canceled_message, order_reduced_message, order_eliminated_message, order_replaced_message, cancel_refused_message, instrument_message

Writes:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message
- `Iex.IexEquities.OrderEntry.Fix.v3.12`: ExecutionReport, OrderCancelReject

In [`system/gateways/gatewaytakerbasic/`](../system/gateways/gatewaytakerbasic) and [`distributed/gateways/gatewaytakerbasic/`](../distributed/gateways/gatewaytakerbasic), on machine `entry`.

## Boards

### [`engine`](../system/boards/engine)

The matching engine: one engine over every symbol the venue lists, matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the FIX gateway and the TOPS, DEEP and DEEP+ feeds.

Part: `Iex.IexEquities.Equities.Open.Matching.Engine`

Reads:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, instrument_message

Writes:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_reduced_message, order_accepted_message, order_eliminated_message, order_refused_message, order_replaced_message, cancel_refused_message, instrument_message

In [`system/boards/engine/`](../system/boards/engine) and [`distributed/boards/engine/`](../distributed/boards/engine), on machine `matching`.

## Operations

### [`sequencer`](../system/operations/sequencer)

The sequencer in front of the matching engine: everything bound for the engine put in one order, each message stamped with its place in that order and the time it was put there, and handed on.

Part: `Iex.IexEquities.Equities.Open.Inbound.Sequencer`

Reads:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, instrument_message

Writes:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, instrument_message

In [`system/operations/sequencer/`](../system/operations/sequencer) and [`distributed/operations/sequencer/`](../distributed/operations/sequencer), on machine `matching`.

### [`store`](../system/operations/store)

The instrument store: each instrument the venue lists said once as it starts, in the Instrument Message, to the sequencer of the engine that trades it, which puts every one in its engine's order before anything else; the engine says each on to the gateways and the feeds.

Part: `Iex.IexEquities.Equities.Open.Instruments.Store`

Reads: nothing.

Writes:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: instrument_message

In [`system/operations/store/`](../system/operations/store) and [`distributed/operations/store/`](../distributed/operations/store), on machine `matching`.

### [`tops`](../system/operations/tops)

TOPS over IEX-TP, multicast: each security's best bid and offer, held until the engine's event ends and published where it changed, and its trades and day, from the book the feed keeps of the venue's displayed orders.

Part: `Iex.IexEquities.Equities.Open.Tops.Feed`

Reads:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_eliminated_message, order_replaced_message, instrument_message, order_reduced_message

Writes:

- `Iex.IexEquities.Tops.IexTp.v1.66`: trade_report_message, quote_update_message

In [`system/operations/tops/`](../system/operations/tops) and [`distributed/operations/tops/`](../distributed/operations/tops), on machine `data`.

### [`deep`](../system/operations/deep)

DEEP over IEX-TP, multicast: each price level's displayed size, held until the engine's event ends, and the trades and the day of each security, from the book the feed keeps of the venue's displayed orders.

Part: `Iex.IexEquities.Equities.Open.Deep.Feed`

Reads:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_eliminated_message, order_replaced_message, instrument_message, order_reduced_message

Writes:

- `Iex.IexEquities.Deep.IexTp.v1.08`: trade_report_message, price_level_buy_update_message, price_level_sell_update_message

In [`system/operations/deep/`](../system/operations/deep) and [`distributed/operations/deep/`](../distributed/operations/deep), on machine `data`.

### [`deepplus`](../system/operations/deepplus)

DEEP+ over IEX-TP, multicast: every displayed order as it rests, executes and leaves, and the day of each security, each order and fill numbered by the feed itself for its security, as IEX's DEEP+ numbers them.

Part: `Iex.IexEquities.Equities.Open.DeepPlus.Feed`

Reads:

- `Iex.IexEquities.MatchingEngine.Ipc.v2026`: order_rested_message, trade_message, order_canceled_message, order_eliminated_message, order_replaced_message, order_accepted_message, instrument_message, order_reduced_message

Writes:

- `Iex.IexEquities.DeepPlus.IexTp.v1.05`: add_order_message, order_executed_message, trade_message, order_delete_message, order_modify_message

In [`system/operations/deepplus/`](../system/operations/deepplus) and [`distributed/operations/deepplus/`](../distributed/operations/deepplus), on machine `data`.

### [`topssnap`](../system/operations/topssnap)

TOPS SNAP: a point-in-time snapshot of what the TOPS feed has published - each symbol's latest status and quote - asked by a SnapshotRequest, served as a SnapshotStart, each message carried in a SnapshotData, and a SnapshotEnd, or refused by an ErrorResponse.

Part: `Iex.IexEquities.Equities.Open.TopsSnap.Recovery`

Reads:

- `Iex.IexEquities.Tops.IexTp.v1.66`: trade_report_message, quote_update_message
- `Iex.IexEquities.Tops.Snap.v1.6`: snapshot_request_message

Writes:

- `Iex.IexEquities.Tops.Snap.v1.6`: security_directory_message, system_event_message, trading_status_message, operational_halt_status_message, short_sale_price_test_status_message, official_price_message, quote_update_message, retail_liquidity_indicator_message, snapshot_end_message, snapshot_start_message, snapshot_data_message, error_response_message

In [`system/operations/topssnap/`](../system/operations/topssnap) and [`distributed/operations/topssnap/`](../distributed/operations/topssnap), on machine `recovery`.

### [`deepsnap`](../system/operations/deepsnap)

DEEP SNAP: a point-in-time snapshot of what the DEEP feed has published - each symbol's latest status and each price level - asked by a SnapshotRequest, served as a SnapshotStart, each message carried in a SnapshotData, and a SnapshotEnd, or refused by an ErrorResponse.

Part: `Iex.IexEquities.Equities.Open.DeepSnap.Recovery`

Reads:

- `Iex.IexEquities.Deep.IexTp.v1.08`: trade_report_message, price_level_buy_update_message, price_level_sell_update_message
- `Iex.IexEquities.Deep.Snap.v1.6`: snapshot_request_message

Writes:

- `Iex.IexEquities.Deep.Snap.v1.6`: security_directory_message, system_event_message, trading_status_message, security_event_message, operational_halt_status_message, short_sale_price_test_status_message, official_price_message, price_level_buy_update_message, price_level_sell_update_message, retail_liquidity_indicator_message, snapshot_end_message, snapshot_start_message, snapshot_data_message, error_response_message

In [`system/operations/deepsnap/`](../system/operations/deepsnap) and [`distributed/operations/deepsnap/`](../distributed/operations/deepsnap), on machine `recovery`.

### [`deepplussnap`](../system/operations/deepplussnap)

DEEP+ SNAP: a point-in-time snapshot of what the DEEP+ feed has published - each symbol's latest status and every resting order - asked by a SnapshotRequest, served as a SnapshotStart, each message carried in a SnapshotData, and a SnapshotEnd, or refused by an ErrorResponse.

Part: `Iex.IexEquities.Equities.Open.DeepPlusSnap.Recovery`

Reads:

- `Iex.IexEquities.DeepPlus.IexTp.v1.05`: add_order_message, order_executed_message, order_modify_message, trade_message, order_delete_message
- `Iex.IexEquities.DeepPlus.Snap.v1.06`: snapshot_request_message

Writes:

- `Iex.IexEquities.DeepPlus.Snap.v1.06`: security_directory_message, system_event_message, trading_status_message, security_event_message, operational_halt_status_message, short_sale_price_test_status_message, add_order_message, retail_liquidity_indicator_message, snapshot_end_message, snapshot_start_message, snapshot_data_message, error_response_message

In [`system/operations/deepplussnap/`](../system/operations/deepplussnap) and [`distributed/operations/deepplussnap/`](../distributed/operations/deepplussnap), on machine `recovery`.

### [`rings`](../system/operations/rings)

Makes the links in shared memory, and removes them: run by `launch.sh`, not by hand.

## Participants

### [`makerbasic`](../system/participants/makerbasic)

The trader MakerBasic, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading ZIEXT, logged in as MAKER1.

Part: `Iex.IexEquities.Equities.Open.Participants`

Reads:

- `Iex.IexEquities.OrderEntry.Fix.v3.12`: ExecutionReport, OrderCancelReject

Writes:

- `Iex.IexEquities.OrderEntry.Fix.v3.12`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest

In [`system/participants/makerbasic/`](../system/participants/makerbasic) and [`distributed/participants/makerbasic/`](../distributed/participants/makerbasic), on machine `participants`.

### [`takerbasic`](../system/participants/takerbasic)

The trader TakerBasic, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading ZIEXT, logged in as TAKER1.

Part: `Iex.IexEquities.Equities.Open.Participants`

Reads:

- `Iex.IexEquities.OrderEntry.Fix.v3.12`: ExecutionReport, OrderCancelReject

Writes:

- `Iex.IexEquities.OrderEntry.Fix.v3.12`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest

In [`system/participants/takerbasic/`](../system/participants/takerbasic) and [`distributed/participants/takerbasic/`](../distributed/participants/takerbasic), on machine `participants`.
