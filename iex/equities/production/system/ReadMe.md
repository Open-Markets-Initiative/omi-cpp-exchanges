# Investors Exchange Equities Production — the components

One process per component, and every link between them a ring in shared memory carrying framed
Iex.IexEquities.MatchingEngine.Ipc.v2026 messages. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

A component's binary is `iex_system_<name>`, but for these: `control`'s is `iex_system_operations` and `rings`'s is `iex_rings`.
Each component's link leads to its full description, and to what it reads and writes.

## Gateways

| Component | What it does |
| --- | --- |
| [`gateways/gatewaymakerbasic/`](../documentation/components.md#gatewaymakerbasic) | Takes MakerBasic's orders, and answers each from what the engine does with it. |
| [`gateways/gatewaytakerbasic/`](../documentation/components.md#gatewaytakerbasic) | Takes TakerBasic's orders, and answers each from what the engine does with it. |

## Boards

| Component | What it does |
| --- | --- |
| [`boards/engine/`](../documentation/components.md#engine) | Matches every order, and says what happened. |

## Operations

| Component | What it does |
| --- | --- |
| [`operations/sequencer/`](../documentation/components.md#sequencer) | Puts everything bound for the engine in one order. |
| [`operations/store/`](../documentation/components.md#store) | Tells the engine the instruments it lists, as the exchange starts. |
| [`operations/exchangestate/`](../documentation/components.md#exchangestate) | Keeps what the engine carries into the next trading day, and says it back as the day starts. |
| [`operations/control/`](../documentation/components.md#control) | Takes the supervisor's requests, and puts each in order with the orders. |
| [`operations/listing/`](../documentation/components.md#listing) | Says each trading action of the securities another market lists. |
| [`operations/tops/`](../documentation/components.md#tops) | Publishes the Tops market data feed. |
| [`operations/deep/`](../documentation/components.md#deep) | Publishes the Deep market data feed. |
| [`operations/deepplus/`](../documentation/components.md#deepplus) | Publishes the DeepPlus market data feed. |
| [`operations/topssnap/`](../documentation/components.md#topssnap) | Serves a client the Tops feed's picture as it stands. |
| [`operations/deepsnap/`](../documentation/components.md#deepsnap) | Serves a client the Deep feed's picture as it stands. |
| [`operations/deepplussnap/`](../documentation/components.md#deepplussnap) | Serves a client the DeepPlus feed's picture as it stands. |
| [`operations/deepgapfill/`](../documentation/components.md#deepgapfill) | Serves again the part of the Deep feed a client asks for. |
| [`operations/topsgapfill/`](../documentation/components.md#topsgapfill) | Serves again the part of the Tops feed a client asks for. |
| [`operations/deepplusgapfill/`](../documentation/components.md#deepplusgapfill) | Serves again the part of the DeepPlus feed a client asks for. |
| [`operations/rings/`](../documentation/components.md#rings) | Makes the links in shared memory and removes them; `launch.sh` runs it. |

## Participants

Each enters orders through the exchange's own order entry, as a member would, by its strategy.

| Component | Strategy | Instrument | Login |
| --- | --- | --- | --- |
| [`participants/makerbasic/`](../documentation/components.md#makerbasic) | MakerBasic | ZIEXT | MAKER1 |
| [`participants/takerbasic/`](../documentation/components.md#takerbasic) | TakerBasic | ZIEXT | TAKER1 |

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