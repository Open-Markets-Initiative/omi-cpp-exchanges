# Odx Equities Session Simulator

Generated exchange simulator for Odx Equities Session: an order-entry gateway for each trader, a price-time matching engine running the trading day,
a market data feed publisher, the replay services a client logs into (Glimpse, ItchTcp),
and traders that exercise the exchange end to end. Every link between two components carries
framed Odx.OdxEquities.MatchingEngine.Ipc.v2026 messages: the gateway owns the client sockets, the engine owns the
book, and each feed owns its market data.

The components are generated once, into `common/`, and deployed three ways - `process/`, one binary with a thread per component, `system/`, a process per component on this host, `distributed/`, a process per component across machines. Each directory has a ReadMe of its own.

## Layout

```
CMakeLists.txt         every target: the single binary, a binary per component, the tests
Dockerfile             the venue as one image; distributed/compose.yaml runs a component per container
simulator.ini          runtime endpoints, read at process start (docker/ holds the container copy)
common/                everything the deployments share, generated once
  protocols/           the generated structs, messages and sessions of each protocol
  engine/ traders/     the matching engine and the venue's own traders
  run/                 the links: a queue, a ring in shared memory, a socket
process/               one binary, a thread per component - deterministic, the reference
system/                a process per component on one host, rings in shared memory
distributed/           a process per component across machines, Tcp, tiers that fail apart
```

Each of `process/`, `system/`, `distributed/` has a ReadMe saying what it is and what it is not; the separated ones have a `launch.sh`
and a `verify.sh` that runs the venue and checks what its components carried.

## Protocols

| Role | Model |
| --- | --- |
| Order Entry | Odx.OdxEquities.Pts.Ouch.v2.0 |
| Order Entry Session | Nasdaq.SoupBinTcp |
| Market Data (Itch) | Odx.OdxEquities.Pts.Itch.v2.2 |
| Snapshot of Itch (Glimpse) | Odx.OdxEquities.Pts.Glimpse.v2.0 |
| Stream of Itch (ItchTcp) | Odx.OdxEquities.TcpPts.Itch.v2.2 |
| Trading Day | Odx.OdxEquities.Equities.Session.TradingSession |
| Internal Messaging | Odx.OdxEquities.MatchingEngine.Ipc.v2026 |

## Orders and Clients

What a new order may be, as the venue's internal messaging carries it:

| Order | What it may be |
| --- | --- |
| Type | Limit |
| Time in force | Immediate (`0`), Day (`99999`) |

The clients the order entry admits, each at every gateway, and the port each logs in at: a port of
its own where the venue runs a gateway for each client, its traders' where it runs one for each
trader - any, for a client no trader logs in as - and the order entry's own where its gateway is
shared:

| Client | Logs in at | Traders |
| --- | --- | --- |
| MAKER1 | Ouch 16111 | MakerBasic |
| TAKER1 | Ouch 16112 | TakerBasic |
| REPLAY | Ouch 16113 | Replay |
| TESTER | any gateway | - |

## Trading Day

The engine runs `Odx.OdxEquities.Equities.Session.TradingSession`: each phase of the day decides whether an order
trades, waits for the next cross, or is refused. Each change of phase is announced on the
internal messaging, and so is each cross completed, with the price it crossed at and the
shares that traded there. The day the simulator is generated with:

| Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- |
| Start | 0 | 0 |
| PreOpen | 1 | 10 |
| Open | 4 | 30 |
| Halt | 8 | 120 |
| Resume | 10 | 150 |
| Close | 16 | 270 |
| End | 20 | 300 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement, not built, or measured on the venue's own feed.

`Odx.OdxEquities.Equities.MatchingEngine`

**MinimumQuantity** - ODX PTS OUCH 2.0, 6.1 Enter Order Message, Minimum Quantity

- The venue: "Specifies the minimum acceptable quantity to execute. Non zero values are only supported for immediate orders."
- The engine: An Immediate order names the fewest shares it trades: it executes as it arrives only where at least that many rest within its price, and otherwise trades nothing and is accepted Dead. A Day order naming a minimum is rejected N, Invalid minimum quantity, by the gateway.
- Judgement: OUCH 2.0 says neither whether the minimum is met against several resting orders together or against each, nor what an Immediate order whose minimum is not met is told: the first is taken, and it is told as one that found nothing to trade with, accepted Dead (7.2).
- Not built: A replace naming a minimum for a Day order, which OUCH 2.0 has canceled with reason N (6.2, 7.4 Table 2): the replacement is taken with its minimum.

## Build

Requirements: C++20, CMake 3.28+, Boost, and a standard library with the C++20 time zone database - GCC 14 or newer (g++-14, `-DCMAKE_CXX_COMPILER=g++-14`; Ubuntu 24.04's default g++ is 13) - with tzdata installed

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## Run

```bash
./build/odx_simulator                # endpoints from simulator.ini
./build/odx_simulator --config my.ini
./build/simulator_tests              # Boost.Test suite
```

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:16111 (MakerBasic), 16112 (TakerBasic), 16113 (Replay) |
| Itch feed (Udp multicast) | 233.54.12.122:26502 |
| Glimpse snapshot (Tcp) | 127.0.0.1:16102 |
| ItchTcp stream (Tcp) | 127.0.0.1:16103 |

Recording output (order-entry log, market data captures) lands under `recordings/`.

## Latency

What this venue does under load is measured by the latency lab, which reads a capture of it
running in containers through the venue's own declaration: `omi-latency-lab`, generated from
the same specifications, with a worked example per venue. Nothing of the lab is in this tree.