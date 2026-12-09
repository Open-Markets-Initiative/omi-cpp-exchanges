# Odx Equities Session — the components, across machines

One process per component again, but across machines: every link between them is Tcp carrying the
same framed Odx.OdxEquities.MatchingEngine.Ipc.v2026 messages the other two versions carry in a queue and in a ring. The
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
| `odx_distributed_gatewaymakerbasic` | `gatewaymakerbasic/` | `entry` | `Odx.OdxEquities.Equities.Session.Ouch.Gateway` | The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message |
| `odx_distributed_gatewaytakerbasic` | `gatewaytakerbasic/` | `entry` | `Odx.OdxEquities.Equities.Session.Ouch.Gateway` | The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message |
| `odx_distributed_gatewayreplay` | `gatewayreplay/` | `entry` | `Odx.OdxEquities.Equities.Session.Ouch.Gateway` | The gateway a trader enters orders through in OUCH 2.0 over SoupBinTCP: it admits a client's Enter Order, Replace Order and Cancel Order, writes each to the engine, and answers the client from the engine's events in OUCH 2.0's System Event, Accepted, Replaced, Executed, Canceled and Rejected, rejecting an order the phase of the day does not take. One gateway listens for each trader, each numbering the orders it admits in an interleave of its own: the simulator's scheme, not ODX's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.MatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, trade_message, order_canceled_message, order_eliminated_message, order_refused_message | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, replace_order_message<br>`Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message |
| `odx_distributed_engine` | `engine/` | `matching` | — | the book: it matches what it is sent and emits what happened | — | — |
| `odx_distributed_sequencer` | `sequencer/` | `matching` | `Odx.OdxEquities.Equities.Session.Inbound.Sequencer` | The sequencer in front of the matching engine: everything bound for the engine - every gateway's orders, replaces and cancels, and the day's changes of phase - put in one order before the engine sees it, each stamped with its place in that order and the time it was put there, and handed on. ODX's documents do not say how its PTS orders its gateways' messages: the simulator's choice. | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message |
| `odx_distributed_day` | `day/` | `day` | — | the trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at | — | — |
| `odx_distributed_itch` | `itch/` | `data` | `Odx.OdxEquities.Equities.Session.Itch.Feed` | ITCH 2.2 over MoldUDP64, multicast: the day's system events and the orderbook's trading state as the day changes, the tick sizes and the orderbook directory at its start, and each order as it rests, executes, is replaced and leaves, each message made by the transforms from an event of the venue's engine. | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`: order_rested_message, trade_message, order_canceled_message, order_replaced_message, phase_announced_message | `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message |
| `odx_distributed_glimpse` | `glimpse/` | `recovery` | `Odx.OdxEquities.Equities.Session.Glimpse.Recovery` | GLIMPSE 2.0 over SoupBinTCP: the book as the ITCH feed leaves it - the day's Start of Messages and, once sent, its End of Messages, the tick sizes, the orderbook directory, the orderbook's latest trading state and each resting order - served to a client as it logs in, then End of Snapshot naming the ITCH sequence number to go on from. | `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message | `Odx.OdxEquities.Pts.Glimpse.v2.0`: system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message, end_of_snapshot_message, order_added_message |
| `odx_distributed_itchtcp` | `itchtcp/` | `recovery` | `Odx.OdxEquities.Equities.Session.ItchTcp.Recovery` | ITCH 2.2 over SoupBinTCP: the ITCH feed's sequenced stream, replayed from the sequence number a client logs in with, then live, under the feed's own session and numbering. | `Odx.OdxEquities.Pts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message | `Odx.OdxEquities.TcpPts.Itch.v2.2`: order_added_message, order_executed_message, order_deleted_message, order_replaced_message, system_event_message, price_tick_size_message, orderbook_directory_message, trading_state_message |
| `odx_distributed_makerbasic` | `makerbasic/` | `clients` | `Odx.OdxEquities.Equities.Session.Participants` | The simulator's clients and traders of ODX Equities Session: the logins its OUCH order entry and its replay services admit, and the traders that trade through them by their strategies - a maker, a taker and a capture- driven trader. They are the simulator's own, not the venue's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message |
| `odx_distributed_takerbasic` | `takerbasic/` | `clients` | `Odx.OdxEquities.Equities.Session.Participants` | The simulator's clients and traders of ODX Equities Session: the logins its OUCH order entry and its replay services admit, and the traders that trade through them by their strategies - a maker, a taker and a capture- driven trader. They are the simulator's own, not the venue's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message |
| `odx_distributed_replay` | `replay/` | `clients` | `Odx.OdxEquities.Equities.Session.Participants` | The simulator's clients and traders of ODX Equities Session: the logins its OUCH order entry and its replay services admit, and the traders that trade through them by their strategies - a maker, a taker and a capture- driven trader. They are the simulator's own, not the venue's. | `Odx.OdxEquities.Pts.Ouch.v2.0`: system_event_message, order_accepted_message, order_replaced_message, order_executed_message, order_canceled_message, order_rejected_message | `Odx.OdxEquities.Pts.Ouch.v2.0`: enter_order_message, cancel_order_message, replace_order_message |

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
    gatewayreplay["gatewayreplay<br/><small>order entry</small>"]
    end
    subgraph tier_matching[matching]
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    end
    subgraph tier_day[day]
    day["day<br/><small>trading day</small>"]
    end
    subgraph tier_data[data]
    itch["itch<br/><small>feed</small>"]
    end
    subgraph tier_recovery[recovery]
    glimpse["glimpse<br/><small>replay</small>"]
    itchtcp["itchtcp<br/><small>replay</small>"]
    end
    subgraph tier_clients[clients]
    makerbasic["makerbasic<br/><small>trader</small>"]
    takerbasic["takerbasic<br/><small>trader</small>"]
    replay["replay<br/><small>trader</small>"]
    end
    itch_out([Itch Udp])
    clients -->|SoupBin Tcp| gatewaymakerbasic
    clients -->|SoupBin Tcp| gatewaytakerbasic
    clients -->|SoupBin Tcp| gatewayreplay
    gatewaymakerbasic -->|ipc Tcp| sequencer
    gatewaytakerbasic -->|ipc Tcp| sequencer
    gatewayreplay -->|ipc Tcp| sequencer
    day -->|ipc Tcp| sequencer
    sequencer -->|ipc Tcp| engine
    engine -->|ipc Tcp| gatewaymakerbasic
    engine -->|ipc Tcp| gatewaytakerbasic
    engine -->|ipc Tcp| gatewayreplay
    engine -->|ipc Tcp| itch
    itch -->|messages Tcp| glimpse
    itch -->|messages Tcp| itchtcp
    gatewaymakerbasic -->|messages Tcp| makerbasic
    makerbasic -->|messages Tcp| gatewaymakerbasic
    gatewaytakerbasic -->|messages Tcp| takerbasic
    takerbasic -->|messages Tcp| gatewaytakerbasic
    gatewayreplay -->|messages Tcp| replay
    replay -->|messages Tcp| gatewayreplay
    itch -.-> itch_out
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