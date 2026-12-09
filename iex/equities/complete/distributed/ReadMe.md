# Investors Exchange Equities Complete — the components, across machines

One process per component again, but across machines: every link between them is Tcp carrying the
same framed Iex.IexEquities.MatchingEngine.Ipc.v2026 messages the other two versions carry in a queue and in a ring. The
components are the same code from `../common/`, built against a different adapter — which is the
reason there are three versions of a venue and one implementation of it.

A tier is a machine, or a set of machines that may as well be one. The matching engine is on its
own and so is recovery, because what the venue matches and what tells a client where to resume
should not fail at the same moment.

This is the only version whose links can fail. A queue and a ring cannot lose a message, write
half of one, or go away; Tcp does all three. So a link here carries a sequence and reports a gap
to its reader rather than handing on a stream with a hole in it. It does **not** hold history or
serve a resume — that is what the recovery tier is for, and a second copy of it inside the link
would be the wrong place for it.

| Binary | Here | Machine | Part | What it is | Reads | Writes |
| --- | --- | --- | --- | --- | --- | --- |
| `iex_distributed_gatewaymakerbasic` | `gatewaymakerbasic/` | `entry` | `Iex.IexEquities.Equities.Complete.Fix.Gateway` | The gateway members enter orders through in IEX's FIX: it admits a client's New Order Single, Order Cancel Request and Order Cancel/Replace Request, writes each to the engine, and answers the client from the engine's events in Execution Reports and Order Cancel Rejects. | `Iex.IexEquities.OrderEntry.Fix.v2.91`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest<br>`Iex.IexEquities.MatchingEngine.Ipc.v2026`: order_accepted_message, order_refused_message, trade_message, trade_broken_message, order_canceled_message, order_eliminated_message, order_replaced_message, cancel_refused_message | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message<br>`Iex.IexEquities.OrderEntry.Fix.v2.91`: ExecutionReport, IEXTradeBust, OrderCancelReject |
| `iex_distributed_gatewaytakerbasic` | `gatewaytakerbasic/` | `entry` | `Iex.IexEquities.Equities.Complete.Fix.Gateway` | The gateway members enter orders through in IEX's FIX: it admits a client's New Order Single, Order Cancel Request and Order Cancel/Replace Request, writes each to the engine, and answers the client from the engine's events in Execution Reports and Order Cancel Rejects. | `Iex.IexEquities.OrderEntry.Fix.v2.91`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest<br>`Iex.IexEquities.MatchingEngine.Ipc.v2026`: order_accepted_message, order_refused_message, trade_message, trade_broken_message, order_canceled_message, order_eliminated_message, order_replaced_message, cancel_refused_message | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message<br>`Iex.IexEquities.OrderEntry.Fix.v2.91`: ExecutionReport, IEXTradeBust, OrderCancelReject |
| `iex_distributed_engine` | `engine/` | `matching` | `Iex.IexEquities.Equities.Complete.Matching.Engine` | The matching engine: one engine over every symbol the venue lists, matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the FIX gateway and the TOPS, DEEP and DEEP+ feeds. | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, break_trade_message, clock_message, book_request_message, instrument_message | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, phase_announced_message, cross_completed_message, imbalance_indicated_message, order_replaced_message, cancel_refused_message, trade_broken_message, instrument_message, book_order_message, book_end_message |
| `iex_distributed_sequencer` | `sequencer/` | `matching` | `Iex.IexEquities.Equities.Complete.Inbound.Sequencer` | The sequencer in front of the matching engine: everything bound for the engine put in one order, each message stamped with its place in that order and the time it was put there, and handed on. It puts the venue's schedule in order itself: each change of phase, and what the day asks of the engine, when its time comes. | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message, break_trade_message, adjust_schedule_message, phase_request_message, instrument_message | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, break_trade_message, clock_message, book_request_message, instrument_message |
| `iex_distributed_operations` | `operations/` | `operations` | `Iex.IexEquities.Equities.Complete.Market.Operations` | The venue's market operations: it takes what the venue's supervisor asks - a match broken, a change of the day's schedule moved or held - and puts each request in order with the orders bound for the engine, as the venue's own Break Trade or Adjust Schedule, answering the supervisor whether it did. Real venues run market control apart from matching, so a supervisor's action reaches the engine through its sequencer, as an order does. | `Iex.IexEquities.Supervisor.Ipc.v2026`: break_trade_message, adjust_schedule_message | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: break_trade_message, adjust_schedule_message<br>`Iex.IexEquities.Supervisor.Ipc.v2026`: asked_message, refused_message |
| `iex_distributed_listing` | `listing/` | `listing` | `Iex.IexEquities.Equities.Complete.Primary.Listing` | The market that lists a security the venue trades and does not list: its primary listing market and the SIP. It says each of its trading actions - a halt, a volatility pause, a resumption - as the SIP's Cross SRO Trading Action, at the times its timeline states or as an operator sends one, and the venue takes each as a Phase Request of the security, halting or resuming it, put in order with the orders bound for the engine through its sequencer. | `Nasdaq.Uqdf.Output.Utp.v4.1.a`: cross_sro_trading_action_message | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: phase_request_message |
| `iex_distributed_store` | `store/` | `matching` | `Iex.IexEquities.Equities.Complete.Instruments.Store` | The instrument store: each instrument the venue lists said once as it starts, in the Instrument Message, to the sequencer of the engine that trades it, which puts every one in its engine's order before anything else; the engine says each on to the gateways and the feeds. | none | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: instrument_message |
| `iex_distributed_deep` | `deep/` | `data` | `Iex.IexEquities.Equities.Complete.Deep.Feed` | DEEP over IEX-TP, multicast: each price level's displayed size, held until the engine's event ends, and the trades and the day of each security, from the book the feed keeps of the venue's displayed orders. | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: trade_message, trade_broken_message, order_rested_message, order_canceled_message, order_eliminated_message, order_replaced_message, phase_announced_message, imbalance_indicated_message, cross_completed_message | `Iex.IexEquities.Deep.IexTp.v1.08`: trade_report_message, trade_break_message, price_level_buy_update_message, price_level_sell_update_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, auction_information_message, official_price_message, security_event_message |
| `iex_distributed_tops` | `tops/` | `data` | `Iex.IexEquities.Equities.Complete.Tops.Feed` | TOPS over IEX-TP, multicast: each security's best bid and offer, held until the engine's event ends and published where it changed, and its trades and day, from the book the feed keeps of the venue's displayed orders. | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: trade_message, trade_broken_message, order_rested_message, order_canceled_message, order_eliminated_message, order_replaced_message, phase_announced_message, imbalance_indicated_message, cross_completed_message | `Iex.IexEquities.Tops.IexTp.v1.66`: trade_report_message, trade_break_message, quote_update_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, auction_information_message, official_price_message |
| `iex_distributed_deepplus` | `deepplus/` | `data` | `Iex.IexEquities.Equities.Complete.DeepPlus.Feed` | DEEP+ over IEX-TP, multicast: every displayed order as it rests, executes and leaves, and the day of each security, each order and fill numbered by the feed itself for its security, as IEX's DEEP+ numbers them. | `Iex.IexEquities.MatchingEngine.Ipc.v2026`: order_rested_message, trade_message, trade_broken_message, order_canceled_message, order_eliminated_message, order_replaced_message, phase_announced_message, cross_completed_message, order_accepted_message | `Iex.IexEquities.DeepPlus.IexTp.v1.05`: add_order_message, order_executed_message, trade_message, trade_break_message, order_delete_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, security_event_message |
| `iex_distributed_deepsnap` | `deepsnap/` | `recovery` | `Iex.IexEquities.Equities.Complete.DeepSnap.Recovery` | DEEP SNAP: a point-in-time snapshot of what the DEEP feed has published - each symbol's latest status and each price level - asked by a SnapshotRequest, served as a SnapshotStart, each message carried in a SnapshotData, and a SnapshotEnd, or refused by an ErrorResponse. | `Iex.IexEquities.Deep.IexTp.v1.08`: trade_report_message, trade_break_message, price_level_buy_update_message, price_level_sell_update_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, auction_information_message, official_price_message, security_event_message<br>`Iex.IexEquities.Deep.Snap.v1.6`: snapshot_request_message | `Iex.IexEquities.Deep.Snap.v1.6`: security_directory_message, system_event_message, trading_status_message, security_event_message, operational_halt_status_message, short_sale_price_test_status_message, official_price_message, price_level_buy_update_message, price_level_sell_update_message, retail_liquidity_indicator_message, snapshot_end_message, snapshot_start_message, snapshot_data_message, error_response_message |
| `iex_distributed_topssnap` | `topssnap/` | `recovery` | `Iex.IexEquities.Equities.Complete.TopsSnap.Recovery` | TOPS SNAP: a point-in-time snapshot of what the TOPS feed has published - each symbol's latest status and quote - asked by a SnapshotRequest, served as a SnapshotStart, each message carried in a SnapshotData, and a SnapshotEnd, or refused by an ErrorResponse. | `Iex.IexEquities.Tops.IexTp.v1.66`: trade_report_message, trade_break_message, quote_update_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, auction_information_message, official_price_message<br>`Iex.IexEquities.Tops.Snap.v1.6`: snapshot_request_message | `Iex.IexEquities.Tops.Snap.v1.6`: security_directory_message, system_event_message, trading_status_message, operational_halt_status_message, short_sale_price_test_status_message, official_price_message, quote_update_message, retail_liquidity_indicator_message, snapshot_end_message, snapshot_start_message, snapshot_data_message, error_response_message |
| `iex_distributed_deepplussnap` | `deepplussnap/` | `recovery` | `Iex.IexEquities.Equities.Complete.DeepPlusSnap.Recovery` | DEEP+ SNAP: a point-in-time snapshot of what the DEEP+ feed has published - each symbol's latest status and every resting order - asked by a SnapshotRequest, served as a SnapshotStart, each message carried in a SnapshotData, and a SnapshotEnd, or refused by an ErrorResponse. | `Iex.IexEquities.DeepPlus.IexTp.v1.05`: add_order_message, order_executed_message, trade_message, trade_break_message, order_delete_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, security_event_message<br>`Iex.IexEquities.DeepPlus.Snap.v1.06`: snapshot_request_message | `Iex.IexEquities.DeepPlus.Snap.v1.06`: security_directory_message, system_event_message, trading_status_message, security_event_message, operational_halt_status_message, short_sale_price_test_status_message, add_order_message, retail_liquidity_indicator_message, snapshot_end_message, snapshot_start_message, snapshot_data_message, error_response_message |
| `iex_distributed_deepgapfill` | `deepgapfill/` | `recovery` | `Iex.IexEquities.Equities.Complete.DeepGapFill.Recovery` | DEEP's Gap Fill Server over Tcp: a receiver sends a Gap Fill Request naming the runs of DEEP's sequence numbers it missed, and is sent them as standard IEX-TP Outbound Segments, numbered and offset as the multicast published them, until every run is served or the service has caught up with the feed, when the connection is closed. | `Iex.IexEquities.Deep.IexTp.v1.08`: trade_report_message, trade_break_message, price_level_buy_update_message, price_level_sell_update_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, auction_information_message, official_price_message, security_event_message<br>`Iex.IexEquities.IexTpGapFill.Tcp.v1.26`: gap_fill_request_message | `Iex.IexEquities.Deep.IexTp.v1.08`: trade_report_message, trade_break_message, price_level_buy_update_message, price_level_sell_update_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, auction_information_message, official_price_message, security_event_message |
| `iex_distributed_topsgapfill` | `topsgapfill/` | `recovery` | `Iex.IexEquities.Equities.Complete.TopsGapFill.Recovery` | TOPS's Gap Fill Server over Tcp: a receiver sends a Gap Fill Request naming the runs of TOPS's sequence numbers it missed, and is sent them as standard IEX-TP Outbound Segments, numbered and offset as the multicast published them, until every run is served or the service has caught up with the feed, when the connection is closed. | `Iex.IexEquities.Tops.IexTp.v1.66`: trade_report_message, trade_break_message, quote_update_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, auction_information_message, official_price_message<br>`Iex.IexEquities.IexTpGapFill.Tcp.v1.26`: gap_fill_request_message | `Iex.IexEquities.Tops.IexTp.v1.66`: trade_report_message, trade_break_message, quote_update_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, auction_information_message, official_price_message |
| `iex_distributed_deepplusgapfill` | `deepplusgapfill/` | `recovery` | `Iex.IexEquities.Equities.Complete.DeepPlusGapFill.Recovery` | DEEP+'s Gap Fill Server over Tcp: a receiver sends a Gap Fill Request naming the runs of DEEP+'s sequence numbers it missed, and is sent them as standard IEX-TP Outbound Segments, numbered and offset as the multicast published them, until every run is served or the service has caught up with the feed, when the connection is closed. | `Iex.IexEquities.DeepPlus.IexTp.v1.05`: add_order_message, order_executed_message, trade_message, trade_break_message, order_delete_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, security_event_message<br>`Iex.IexEquities.IexTpGapFill.Tcp.v1.26`: gap_fill_request_message | `Iex.IexEquities.DeepPlus.IexTp.v1.05`: add_order_message, order_executed_message, trade_message, trade_break_message, order_delete_message, system_event_message, security_directory_message, short_sale_price_test_status_message, operational_halt_status_message, trading_status_message, retail_liquidity_indicator_message, security_event_message |
| `iex_distributed_makerbasic` | `makerbasic/` | `clients` | `Iex.IexEquities.Equities.Complete.Participants` | The simulator's clients and traders of IEX Session: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Iex.IexEquities.OrderEntry.Fix.v2.91`: ExecutionReport, IEXTradeBust, OrderCancelReject | `Iex.IexEquities.OrderEntry.Fix.v2.91`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest |
| `iex_distributed_takerbasic` | `takerbasic/` | `clients` | `Iex.IexEquities.Equities.Complete.Participants` | The simulator's clients and traders of IEX Session: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Iex.IexEquities.OrderEntry.Fix.v2.91`: ExecutionReport, IEXTradeBust, OrderCancelReject | `Iex.IexEquities.OrderEntry.Fix.v2.91`: NewOrderSingle, OrderCancelRequest, OrderCancelReplaceRequest |

A component a part runs is described as its part states it, in the part's own model: what it is, and
the messages it reads and writes, each under the model it is a message of. A row naming no part is a
component that is not a part of its own yet, so nothing states what it reads and writes; it is
described as the generator builds it.

## The topology

```mermaid
flowchart LR
    clients([clients])
    subgraph tier_entry[entry]
    gatewaymakerbasic["gatewaymakerbasic<br/><small>order entry</small>"]
    gatewaytakerbasic["gatewaytakerbasic<br/><small>order entry</small>"]
    end
    subgraph tier_matching[matching]
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    store["store<br/><small>instrument store</small>"]
    end
    subgraph tier_operations[operations]
    operations["operations<br/><small>market operations</small>"]
    end
    subgraph tier_listing[listing]
    listing["listing<br/><small>listing market</small>"]
    end
    subgraph tier_data[data]
    tops["tops<br/><small>feed</small>"]
    deep["deep<br/><small>feed</small>"]
    deepplus["deepplus<br/><small>feed</small>"]
    end
    subgraph tier_recovery[recovery]
    topssnap["topssnap<br/><small>replay</small>"]
    deepsnap["deepsnap<br/><small>replay</small>"]
    deepplussnap["deepplussnap<br/><small>replay</small>"]
    deepgapfill["deepgapfill<br/><small>replay</small>"]
    topsgapfill["topsgapfill<br/><small>replay</small>"]
    deepplusgapfill["deepplusgapfill<br/><small>replay</small>"]
    end
    subgraph tier_clients[clients]
    makerbasic["makerbasic<br/><small>trader</small>"]
    takerbasic["takerbasic<br/><small>trader</small>"]
    end
    deep_out([Deep Udp])
    tops_out([Tops Udp])
    deepplus_out([DeepPlus Udp])
    clients -->|Fix Tcp| gatewaymakerbasic
    clients -->|Fix Tcp| gatewaytakerbasic
    gatewaymakerbasic -->|ipc Tcp| sequencer
    gatewaytakerbasic -->|ipc Tcp| sequencer
    operations -->|ipc Tcp| sequencer
    listing -->|ipc Tcp| sequencer
    store -->|ipc Tcp| sequencer
    sequencer -->|ipc Tcp| engine
    engine -->|ipc Tcp| gatewaymakerbasic
    engine -->|ipc Tcp| gatewaytakerbasic
    engine -->|ipc Tcp| deep
    engine -->|ipc Tcp| tops
    engine -->|ipc Tcp| deepplus
    deep -->|messages Tcp| deepsnap
    tops -->|messages Tcp| topssnap
    deepplus -->|messages Tcp| deepplussnap
    deep -->|messages Tcp| deepgapfill
    tops -->|messages Tcp| topsgapfill
    deepplus -->|messages Tcp| deepplusgapfill
    gatewaymakerbasic -->|messages Tcp| makerbasic
    makerbasic -->|messages Tcp| gatewaymakerbasic
    gatewaytakerbasic -->|messages Tcp| takerbasic
    takerbasic -->|messages Tcp| gatewaytakerbasic
    deep -.-> deep_out
    tops -.-> tops_out
    deepplus -.-> deepplus_out
```

The same graph is in `topology.dot`, for a picture rather than a sketch:

```bash
dot -Tsvg topology.dot -o topology.svg
```

Both come from the exchange's own declaration, so neither can go stale against what was built.

## Running it

Two ways, and they are for different questions.

**On this machine**, which answers whether the components work over sockets at all:

```bash
cmake -S .. -B ../build -DCMAKE_BUILD_TYPE=Release
cmake --build ../build --parallel

bash launch.sh ../build          # up, until interrupted
```

Every component runs here and the links are loopback. It is a smoke test of the distributed venue
rather than the distributed venue: nothing is on its own machine, so nothing can fail on its own.
The launcher passes `--config ../simulator.ini`, whose link hosts are `127.0.0.1`.

**Across containers**, which answers whether the tiers work when they really are apart:

```bash
docker compose -f compose.yaml up --build        # one container per component
docker compose -f compose.yaml logs -f engine     # what the matching tier is doing
docker compose -f compose.yaml down
```

Each component is a service on a container network, and every link host is the name of the service
that reads it — Docker's own resolver turns that into wherever the container is. Nothing in the
image knows an address, which is the point: the same image runs the same component on another
machine by being told a different name.

Taking a tier away is how recovery is exercised:

```bash
docker compose -f compose.yaml stop engine        # the matching tier goes
docker compose -f compose.yaml start engine        # and comes back
```

The components either side keep running. What was in flight is lost — a producer that dies with
messages buffered loses them whatever the link believes — and the reader reports the gap rather
than carrying on as though the stream were whole.

## Two things to know before you rely on it

**It is not reproducible.** Every component runs free, and nothing can see that the venue has gone
quiet, so the same run gives different numbers each time. The single binary under `../process/`
takes turns and settles between them, which is what makes *its* counts a fixed number — so a change
is checked against that one, and this one shows the venue working as separate processes.

**Ctrl-C only works in the foreground.** A script started as a background job inherits `SIGINT`
ignored, and bash cannot trap a signal that was ignored when it started — so `bash launch.sh &`
followed by `kill -INT` does nothing at all. Run it in the foreground and Ctrl-C behaves; from a
script, send `SIGTERM`, which is never ignored:

```bash
bash launch.sh ../build &
kill -TERM %1                    # SIGINT would be ignored here
```

## What it needs

Posix sockets, and for the container route Docker with Compose. Nothing shared: no shared memory,
no shared filesystem, no shared clock. That is what makes this the version that can be spread over
real machines — and what makes it the one where a component can be somewhere else entirely, which
is the only honest way to test recovery.

The feeds are Udp multicast, which a bridged container network does not carry between hosts. A
client on another machine takes the stream off the recovery tier, which is Tcp, or shares the
feed container's network.