# Nse Futures and Options — the components

One process per component, and every link between them a ring in shared memory carrying framed
Nse.NseFo.MatchingEngine.Ipc.v2026.Open messages. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

| Binary | Here | Part | What it is | Reads | Writes |
| --- | --- | --- | --- | --- | --- |
| `nse_system_gateway` | `gateway/` | `Nse.NseFo.FuturesAndOptions.Open.v20260907.Nnf.Gateway` | The gateway every client enters orders through in NNF 9.50 over Tcp. It admits an order entry, a modification and a cancellation request; refuses itself, with an Order Response, an entry or modification stating what the venue does not take - a book type it does not run, all-or-none, GTC, a good-till date, MF, MIT, a stop loss flag or trigger price out of place, or a quantity above the freeze of 600; writes the rest to the engine; and answers the client from the engine's events: an order confirmation, a modification confirmation, a trade confirmation to each side of a trade and as a stop loss order is triggered, a cancellation confirmation for an order cancelled or eliminated, and an Order Response for an entry or modification the engine refuses. | `Nse.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, order_cancellation_request_message<br>`Nse.NseFo.MatchingEngine.Ipc.v2026.Open`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, order_replaced_message, order_triggered_message, trade_message | `Nse.NseFo.MatchingEngine.Ipc.v2026.Open`: new_order_message, replace_order_message, cancel_order_message<br>`Nse.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message |
| `nse_system_engine` | `engine/` | — | the book: it matches what it is sent and emits what happened | — | — |
| `nse_system_mtbt` | `mtbt/` | `Nse.NseFo.FuturesAndOptions.Open.v20260907.Mtbt.Feed` | MTBT 7.1 over Udp multicast, one message per packet under the stream header: a new order as it rests in the book, every modification and cancellation - an order eliminated is published as cancelled - and every trade, each message made by the transforms from an event of the venue's engine. No recovery of the feed is served. | `Nse.NseFo.MatchingEngine.Ipc.v2026.Open`: order_rested_message, order_canceled_message, order_eliminated_message, order_replaced_message, trade_message | `Nse.NseFo.Mtbt.Tbt.v7.1`: new_order_message, order_cancellation_message, order_modification_message, trade_message |
| `nse_system_makerbasic` | `makerbasic/` | `Nse.NseFo.FuturesAndOptions.Open.v20260907.Participants` | The simulator's clients and traders of NSE Futures and Options Open: the two logins its NNF order entry admits, and the two traders that trade through them by their strategies, a maker and a taker. They are the simulator's own, not the venue's. | `Nse.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message | `Nse.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, order_cancellation_request_message |
| `nse_system_takerbasic` | `takerbasic/` | `Nse.NseFo.FuturesAndOptions.Open.v20260907.Participants` | The simulator's clients and traders of NSE Futures and Options Open: the two logins its NNF order entry admits, and the two traders that trade through them by their strategies, a maker and a taker. They are the simulator's own, not the venue's. | `Nse.NseFo.OrderEntry.Nnf.v9.50`: order_confirmation_message, order_response_message, order_cancellation_confirmation_order_entry_body, order_modification_confirmation_message, trade_confirmation_message | `Nse.NseFo.OrderEntry.Nnf.v9.50`: order_entry_request_message, order_modification_request_message, order_cancellation_request_message |
| `nse_rings` | `rings/` | — | makes the links, and removes them: run by `launch.sh`, not by hand | — | — |

A component a part runs is described as its part states it, in the part's own model: what it is, and
the messages it reads and writes, each under the model it is a message of. A row naming no part is a
component that is not a part of its own yet, so nothing states what it reads and writes; it is
described as the generator builds it.

## The topology

```mermaid
flowchart LR
    clients([clients])
    gateway["gateway<br/><small>order entry</small>"]
    engine["engine<br/><small>matching</small>"]
    mtbt["mtbt<br/><small>feed</small>"]
    makerbasic["makerbasic<br/><small>trader</small>"]
    takerbasic["takerbasic<br/><small>trader</small>"]
    mtbt_out([Mtbt Udp])
    clients -->|Nse Nnf Tcp| gateway
    gateway -->|ipc ring| engine
    engine -->|ipc ring| gateway
    engine -->|ipc ring| mtbt
    gateway -->|messages ring| makerbasic
    makerbasic -->|messages ring| gateway
    gateway -->|messages ring| takerbasic
    takerbasic -->|messages ring| gateway
    mtbt -.-> mtbt_out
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