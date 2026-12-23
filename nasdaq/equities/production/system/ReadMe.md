# Nasdaq Stock Market Production — the components

One process per component, and every link between them a ring in shared memory carrying framed
Ipc messages, each link those of its own route's Ipc. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

A component's binary is `nasdaq_system_<name>`, but for these: a board's is `nasdaq_system_board<name>`, `control`'s is `nasdaq_system_operations` and `rings`'s is `nasdaq_rings`.
Each component's link leads to its full description, and to what it reads and writes.

## Gateways

| Component | What it does |
| --- | --- |
| [`gateways/gatewaymakerbasic/`](../documentation/components.md#gatewaymakerbasic) | Takes MakerBasic's orders, and answers each from what the board does with it. |
| [`gateways/gatewaytakerbasic/`](../documentation/components.md#gatewaytakerbasic) | Takes TakerBasic's orders, and answers each from what the board does with it. |
| [`gateways/gatewayreplay/`](../documentation/components.md#gatewayreplay) | Takes Replay's orders, and answers each from what the board does with it. |
| [`gateways/gatewayrequests/`](../documentation/components.md#gatewayrequests) | Takes Requests' orders, and answers each from what the board does with it. |
| [`gateways/gatewaymakersecond/`](../documentation/components.md#gatewaymakersecond) | Takes MakerSecond's orders, and answers each from what the board does with it. |
| [`gateways/gatewaytakersecond/`](../documentation/components.md#gatewaytakersecond) | Takes TakerSecond's orders, and answers each from what the board does with it. |
| [`gateways/gatewayfixmaker/`](../documentation/components.md#gatewayfixmaker) | Takes FixMaker's orders, and enters each at gatewayfixmakerorders as its client. |
| [`gateways/gatewayfixtaker/`](../documentation/components.md#gatewayfixtaker) | Takes FixTaker's orders, and enters each at gatewayfixtakerorders as its client. |
| [`gateways/gatewayfixmakerorders/`](../documentation/components.md#gatewayfixmakerorders) | Takes FixMakerOrders' orders, and answers each from what the board does with it. |
| [`gateways/gatewayfixtakerorders/`](../documentation/components.md#gatewayfixtakerorders) | Takes FixTakerOrders' orders, and answers each from what the board does with it. |
| [`gateways/totalviewtcp/`](../documentation/components.md#totalviewtcp) | Serves the TotalView feed to each client in its own session, from the sequence it logs in with, then live. |

## Boards

A board is the exchange's matching engine for its market: each runs here as a process of its own, with a
sequencer of its own. A board matches its own orders;
its sequencer puts everything bound for it in one order. The venue publishes no boards:
which symbols each trades is this simulator's choice, not a fact of the venue's. The single process runs one engine over every board.

| Board | Sequencer |
| --- | --- |
| [`boards/a/`](../documentation/components.md#boarda) | [`operations/sequencera/`](../documentation/components.md#sequencera) |
| [`boards/b/`](../documentation/components.md#boardb) | [`operations/sequencerb/`](../documentation/components.md#sequencerb) |

## Operations

Each board's sequencer is listed with it, under [Boards](#boards).

| Component | What it does |
| --- | --- |
| [`operations/outbound/`](../documentation/components.md#outbound) | Puts every board's events in one order for the gateways and the feeds. |
| [`operations/store/`](../documentation/components.md#store) | Tells each board the instruments it lists, as the exchange starts. |
| [`operations/exchangestate/`](../documentation/components.md#exchangestate) | Keeps what each board carries into the next trading day, and says it back as the day starts. |
| [`operations/control/`](../documentation/components.md#control) | Takes the supervisor's requests, and puts each in order with the orders. |
| [`operations/totalview/`](../documentation/components.md#totalview) | Publishes the TotalView market data feed. |
| [`operations/glimpse/`](../documentation/components.md#glimpse) | Serves a client the TotalView feed's picture as it stands. |
| [`operations/totalviewrerequest/`](../documentation/components.md#totalviewrerequest) | Serves again the part of the TotalView feed a client asks for. |
| [`operations/rings/`](../documentation/components.md#rings) | Makes the links in shared memory and removes them; `launch.sh` runs it. |

## Participants

Each enters orders through the exchange's own order entry, as a member would, by its strategy.

| Component | Strategy | Instrument | Login |
| --- | --- | --- | --- |
| [`participants/makerbasic/`](../documentation/components.md#makerbasic) | MakerBasic | ZVZZT | MAKER1 |
| [`participants/takerbasic/`](../documentation/components.md#takerbasic) | TakerBasic | ZVZZT | TAKER1 |
| [`participants/replay/`](../documentation/components.md#replay) | Capture | — | REPLAY |
| [`participants/requests/`](../documentation/components.md#requests) | Capture | — | ASKER1 |
| [`participants/makersecond/`](../documentation/components.md#makersecond) | MakerBasic | ZWZZT | MAKER2 |
| [`participants/takersecond/`](../documentation/components.md#takersecond) | TakerBasic | ZWZZT | TAKER2 |
| [`participants/fixmaker/`](../documentation/components.md#fixmaker) | MakerBasic | ZWZZT | FIXMKR |
| [`participants/fixtaker/`](../documentation/components.md#fixtaker) | TakerBasic | ZWZZT | FIXTKR |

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