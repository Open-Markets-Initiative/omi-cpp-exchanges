# Odx Equities Session — the components

One process per component, and every link between them a ring in shared memory carrying framed
Odx.OdxEquities.MatchingEngine.Ipc.v2026 messages. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

| Binary | Here | Part | What it is | Reads | Writes |
| --- | --- | --- | --- | --- | --- |
| `odx_system_gatewaymakerbasic` | `gatewaymakerbasic/` | `Odx.OdxEquities.Equities.Session.Ouch.Gateway` | The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message |
| `odx_system_gatewaytakerbasic` | `gatewaytakerbasic/` | `Odx.OdxEquities.Equities.Session.Ouch.Gateway` | The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message |
| `odx_system_gatewayreplay` | `gatewayreplay/` | `Odx.OdxEquities.Equities.Session.Ouch.Gateway` | The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message |
| `odx_system_engine` | `engine/` | — | the book: it matches what it is sent and emits what happened | — | — |
| `odx_system_sequencer` | `sequencer/` | `Odx.OdxEquities.Equities.Session.Inbound.Sequencer` | The sequencer in front of the matching engine: everything bound for the engine - every gateway's orders, replaces and cancels, and the day's changes of phase - put in one order before the engine sees it, each stamped with its place in that order and the time it was put there, and handed on. ODX's documents do not say how its PTS orders its gateways' messages: the simulator's choice. | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message |
| `odx_system_day` | `day/` | — | the trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at | — | — |
| `odx_system_itch` | `itch/` | `Odx.OdxEquities.Equities.Session.Itch.Feed` | ITCH 2.2 over MoldUDP64, multicast: the day's system events and the orderbook's trading state as the day changes, the tick sizes and the orderbook directory at its start, and each order as it rests, executes, is replaced and leaves, each message made by the transforms from an event of the venue's engine. | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: order_rested_message, trade_message, order_canceled_message, order_replaced_message, phase_announced_message | `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message |
| `odx_system_glimpse` | `glimpse/` | `Odx.OdxEquities.Equities.Session.Glimpse.Recovery` | GLIMPSE 2.0 over SoupBinTCP: the book as the ITCH feed leaves it - the day's Start of Messages and, once sent, its End of Messages, the tick sizes, the orderbook directory, the orderbook's latest trading state and each resting order - served to a client as it logs in, then End of Snapshot naming the ITCH sequence number to go on from. | `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message | `Odx.OdxEquities.Pts.Glimpse.v2.0`: system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message, end_of_snapshot_message, order_added_message |
| `odx_system_itchtcp` | `itchtcp/` | `Odx.OdxEquities.Equities.Session.ItchTcp.Recovery` | ITCH 2.2 over SoupBinTCP: the ITCH feed's sequenced stream, replayed from the sequence number a client logs in with, then live, under the feed's own session and numbering. | `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message | `Odx.OdxEquities.TcpPts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message |
| `odx_system_makerbasic` | `makerbasic/` | `Odx.OdxEquities.Equities.Session.Participants` | The simulator's clients and traders of ODX Equities Session: the logins its OUCH order entry and its replay services admit, and the traders that trade through them by their strategies - a maker, a taker and a capture- driven trader. They are the simulator's own, not the venue's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message |
| `odx_system_takerbasic` | `takerbasic/` | `Odx.OdxEquities.Equities.Session.Participants` | The simulator's clients and traders of ODX Equities Session: the logins its OUCH order entry and its replay services admit, and the traders that trade through them by their strategies - a maker, a taker and a capture- driven trader. They are the simulator's own, not the venue's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message |
| `odx_system_replay` | `replay/` | `Odx.OdxEquities.Equities.Session.Participants` | The simulator's clients and traders of ODX Equities Session: the logins its OUCH order entry and its replay services admit, and the traders that trade through them by their strategies - a maker, a taker and a capture- driven trader. They are the simulator's own, not the venue's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message |
| `odx_rings` | `rings/` | — | makes the links, and removes them: run by `launch.sh`, not by hand | — | — |

A component a part runs is described as its part states it, in the part's own model: what it is, and
the messages it reads and writes, each under the model it is a message of. A row naming no part is a
component that is not a part of its own yet, so nothing states what it reads and writes; it is
described as the generator builds it.

## The topology

```mermaid
flowchart LR
    clients([clients])
    gatewaymakerbasic["gatewaymakerbasic<br/><small>order entry</small>"]
    gatewaytakerbasic["gatewaytakerbasic<br/><small>order entry</small>"]
    gatewayreplay["gatewayreplay<br/><small>order entry</small>"]
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    day["day<br/><small>trading day</small>"]
    itch["itch<br/><small>feed</small>"]
    glimpse["glimpse<br/><small>replay</small>"]
    itchtcp["itchtcp<br/><small>replay</small>"]
    makerbasic["makerbasic<br/><small>trader</small>"]
    takerbasic["takerbasic<br/><small>trader</small>"]
    replay["replay<br/><small>trader</small>"]
    itch_out([Itch Udp])
    clients -->|SoupBin Tcp| gatewaymakerbasic
    clients -->|SoupBin Tcp| gatewaytakerbasic
    clients -->|SoupBin Tcp| gatewayreplay
    gatewaymakerbasic -->|ipc ring| sequencer
    gatewaytakerbasic -->|ipc ring| sequencer
    gatewayreplay -->|ipc ring| sequencer
    day -->|ipc ring| sequencer
    sequencer -->|ipc ring| engine
    engine -->|ipc ring| gatewaymakerbasic
    engine -->|ipc ring| gatewaytakerbasic
    engine -->|ipc ring| gatewayreplay
    engine -->|ipc ring| itch
    itch -->|messages ring| glimpse
    itch -->|messages ring| itchtcp
    gatewaymakerbasic -->|messages ring| makerbasic
    makerbasic -->|messages ring| gatewaymakerbasic
    gatewaytakerbasic -->|messages ring| takerbasic
    takerbasic -->|messages ring| gatewaytakerbasic
    gatewayreplay -->|messages ring| replay
    replay -->|messages ring| gatewayreplay
    itch -.-> itch_out
```

The same graph is in `topology.dot`, for a picture rather than a sketch:

```bash
dot -Tsvg topology.dot -o topology.svg
```

Both come from the exchange's own declaration, so neither can go stale against what was built.

## Running it

```bash
cmake -S .. -B ../build -DCMAKE_BUILD_TYPE=Release
cmake --build ../build --parallel

bash launch.sh ../build          # up, until interrupted
```

`launch.sh` makes the rings, starts the components, and on the way out stops them and removes the
rings. Do not start the components by hand unless you have made the rings first: a component only
ever attaches to a ring, and says so if it is not there.

That is also why the rings are made by a binary rather than by the script. The links are a **cycle**
— the gateway writes to the engine and the engine writes back, and each trader likewise — so there
is no order to start the components in where every reader finds its writer already up. And the size
of a ring is `sizeof(Layout)` in `../common/run/SharedRing.hpp`, which a shell cannot know.

Stopping is ordered the other way, in producer order: traders, then the gateway, then the engine,
then the feeds. A component stopped before the one feeding it has drained would lose whatever was
still on the ring.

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

Posix shared memory: `shm_open` and `mmap`. The single binary builds anywhere its compiler does;
this version is Linux and the Unixes, and the rings live under `/dev/shm`. A run that ends badly
leaves them there, which costs nothing — `launch.sh` unlinks each ring before it makes it, so the
next run starts on an empty one either way.