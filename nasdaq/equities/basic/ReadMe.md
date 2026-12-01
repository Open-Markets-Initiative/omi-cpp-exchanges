# Nasdaq Stock Market Basic Simulator

Generated exchange simulator for Nasdaq Stock Market Basic: an order-entry gateway for each client, an always open price-time matching engine,
a market data feed publisher
and traders that exercise the exchange end to end. Every link between two components carries
framed Nasdaq.NsmEquities.BasicMatchingEngine.Ipc.v2026 messages: the gateway owns the client sockets, the engine owns the
book, and each feed owns its market data.

The components are generated once, into `common/`, and deployed as `process/`, one binary with a thread per component. Each directory has a ReadMe of its own.

## Layout

```
CMakeLists.txt         every target: the single binary and the tests
Dockerfile             the venue as one image
simulator.ini          runtime endpoints, read at process start (docker/ holds the container copy)
common/                everything the deployments share, generated once
  protocols/           the generated structs, messages and sessions of each protocol
  engine/ traders/     the matching engine and the venue's own traders
  run/                 the links: a queue, a ring in shared memory, a socket
process/               one binary, a thread per component - deterministic, the reference
```

`process/` has a ReadMe saying what it is and what it is not.

## Protocols

| Role | Model |
| --- | --- |
| Order Entry | Nasdaq.NsmEquities.Orders.Ouch.v5.0 |
| Order Entry Session | Nasdaq.SoupBinTcp |
| Market Data (TotalView) | Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026 |
| Always Open | Nasdaq.NsmEquities.Equities.Basic.TradingSession |
| Internal Messaging | Nasdaq.NsmEquities.BasicMatchingEngine.Ipc.v2026 |

## Orders and Clients

What a new order may be, as the venue's internal messaging carries it:

| Order | What it may be |
| --- | --- |
| Type | Market, Limit |
| Time in force | Day (`0`), Ioc (`3`) |

The clients the order entry admits, each at every gateway, and the port each logs in at: a port of
its own where the venue runs a gateway for each client, its traders' where it runs one for each
trader - any, for a client no trader logs in as - and the order entry's own where its gateway is
shared:

| Client | Logs in at | Traders |
| --- | --- | --- |
| MAKER1 | Ouch 15011 | MakerBasic |
| TAKER1 | Ouch 15012 | TakerBasic |
| TESTER | Ouch 15013 | - |

## Always Open

The engine runs `Nasdaq.NsmEquities.Equities.Basic.TradingSession`: one phase, whatever the time, in which an order
trades what it crosses and rests the rest, and a cancel takes it out of the book. The chart
answers no change of phase, so nothing asks it one. What it refuses is said on the internal
messaging, and answered to the client whose order it was.
## Build

Requirements: C++20, CMake 3.28+, Boost, and a standard library with the C++20 time zone database - GCC 14 or newer (g++-14, `-DCMAKE_CXX_COMPILER=g++-14`; Ubuntu 24.04's default g++ is 13) - with tzdata installed

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## Run

```bash
./build/nasdaq_simulator                # endpoints from simulator.ini
./build/nasdaq_simulator --config my.ini
./build/simulator_tests              # Boost.Test suite
```

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:15011 (MakerBasic), 15012 (TakerBasic), 15013 (TESTER) |
| TotalView feed (Udp multicast) | 233.54.12.111:26477 |

Recording output (order-entry log, market data captures) lands under `recordings/`.

## Latency

What this venue does under load is measured by the latency lab, which reads a capture of it
running in containers through the venue's own declaration: `omi-latency-lab`, generated from
the same specifications, with a worked example per venue. Nothing of the lab is in this tree.