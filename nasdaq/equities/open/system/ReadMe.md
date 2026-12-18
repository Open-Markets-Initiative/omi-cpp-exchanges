# Nasdaq Stock Market Open — the components

One process per component, and every link between them a ring in shared memory carrying framed
Ipc messages, each link those of its own route's Ipc. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

A component's binary is `nasdaq_system_<name>`, but for these: `rings`'s is `nasdaq_rings`.
Each component's link leads to its full description, and to what it reads and writes.

## Gateways

| Component | What it does |
| --- | --- |
| [`gateways/gatewaymakerbasic/`](../documentation/components.md#gatewaymakerbasic) | Takes MakerBasic's orders, and answers each from what the engine does with it. |
| [`gateways/gatewaytakerbasic/`](../documentation/components.md#gatewaytakerbasic) | Takes TakerBasic's orders, and answers each from what the engine does with it. |
| [`gateways/gatewayreplay/`](../documentation/components.md#gatewayreplay) | Takes Replay's orders, and answers each from what the engine does with it. |
| [`gateways/gatewayrequests/`](../documentation/components.md#gatewayrequests) | Takes Requests' orders, and answers each from what the engine does with it. |
| [`gateways/totalviewtcp/`](../documentation/components.md#totalviewtcp) | Serves the TotalView feed to each client in its own session, from the sequence it logs in with, then live. |

## Boards

| Component | What it does |
| --- | --- |
| [`boards/engine/`](../documentation/components.md#engine) | Matches every order, and says what happened. |

## Operations

| Component | What it does |
| --- | --- |
| [`operations/sequencer/`](../documentation/components.md#sequencer) | Puts everything bound for the engine in one order. |
| [`operations/store/`](../documentation/components.md#store) | Tells the engine the instruments it lists, as the exchange starts. |
| [`operations/totalview/`](../documentation/components.md#totalview) | Publishes the TotalView market data feed. |
| [`operations/glimpse/`](../documentation/components.md#glimpse) | Serves a client the TotalView feed's picture as it stands. |
| [`operations/rings/`](../documentation/components.md#rings) | Makes the links in shared memory and removes them; `launch.sh` runs it. |

## Participants

Each enters orders through the exchange's own order entry, as a member would, by its strategy.

| Component | Strategy | Instrument | Login |
| --- | --- | --- | --- |
| [`participants/makerbasic/`](../documentation/components.md#makerbasic) | MakerBasic | ZVZZT | MAKER1 |
| [`participants/takerbasic/`](../documentation/components.md#takerbasic) | TakerBasic | ZVZZT | TAKER1 |
| [`participants/replay/`](../documentation/components.md#replay) | Capture | — | REPLAY |
| [`participants/requests/`](../documentation/components.md#requests) | Capture | — | ASKER1 |

## The topology

The exchange's map is in its [topology](../documentation/topology.md). This deployment's own components and links are in
`topology.dot`:

```bash
dot -Tsvg topology.dot -o topology.svg
```

Both come from the exchange's own declaration, so neither can disagree with what was built.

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