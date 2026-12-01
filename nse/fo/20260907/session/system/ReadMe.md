# Nse Futures and Options Session — the components

One process per component, and every link between them a ring in shared memory carrying framed
Nse.NseFo.MatchingEngine.Ipc.v2026.Session messages. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

| Binary | Here | What it is |
| --- | --- | --- |
| `nse_system_gateway` | `gateway/` | order entry over Tcp, a session per client, the orders it has admitted |
| `nse_system_engine` | `engine/` | the book: it matches what it is sent and emits what happened |
| `nse_system_day` | `day/` | the trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at |
| `nse_system_mtbt` | `mtbt/` | the mtbt feed: engine events through its transforms, out as multicast and into the recording |
| `nse_system_recovery` | `recovery/` | the Recovery service: the range of Mtbt a client asks for |
| `nse_system_snapshot` | `snapshot/` | the Snapshot service: the snapshot of Mtbt a client asks for |
| `nse_system_makerbasic` | `makerbasic/` | the trader MakerBasic, a makerbasic trading through the venue's own order entry |
| `nse_system_takerbasic` | `takerbasic/` | the trader TakerBasic, a takerbasic trading through the venue's own order entry |
| `nse_rings` | `rings/` | makes the links, and removes them: run by `launch.sh`, not by hand |

## The topology

```mermaid
flowchart LR
    clients([clients])
    gateway["gateway<br/><small>order entry</small>"]
    engine["engine<br/><small>matching</small>"]
    day["day<br/><small>trading day</small>"]
    mtbt["mtbt<br/><small>feed</small>"]
    recovery["recovery<br/><small>replay</small>"]
    snapshot["snapshot<br/><small>replay</small>"]
    makerbasic["makerbasic<br/><small>trader</small>"]
    takerbasic["takerbasic<br/><small>trader</small>"]
    mtbt_out([Mtbt Udp])
    clients -->|Nse Nnf Tcp| gateway
    gateway -->|ipc ring| engine
    day -->|ipc ring| engine
    engine -->|ipc ring| gateway
    engine -->|ipc ring| mtbt
    mtbt -->|messages ring| recovery
    mtbt -->|messages ring| snapshot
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