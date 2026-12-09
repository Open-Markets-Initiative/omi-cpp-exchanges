# Odx Security Token Session Simulator

Generated exchange simulator for Odx Security Token Session: an order-entry gateway for each trader, a price-time matching engine running the trading day,
a market data feed publisher, the replay services a client logs into (ItchTcp),
and traders that exercise the exchange end to end. Every link between two components carries
framed Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 messages: the gateway owns the client sockets, the engine owns the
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
| Order Entry | Odx.OdxSecurityToken.OrderEntry.Fix.v1.1 |
| Order Entry Session | Fix.Fix |
| Market Data (Itch) | Odx.OdxSecurityToken.Pts.Itch.v1.2 |
| Stream of Itch (ItchTcp) | Odx.OdxSecurityToken.Pts.Itch.v1.2 |
| Trading Day | Odx.OdxSecurityToken.SecurityToken.Session.TradingSession |
| Internal Messaging | Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 |

## Orders and Clients

What a new order may be, as the venue's internal messaging carries it:

| Order | What it may be |
| --- | --- |
| Type | Market, Limit |
| Time in force | Day (`0`), At The Opening (`2`), At The Close (`7`) |

The clients the order entry admits, each at every gateway, and the port each logs in at: a port of
its own where the venue runs a gateway for each client, its traders' where it runs one for each
trader - any, for a client no trader logs in as - and the order entry's own where its gateway is
shared:

| Client | Logs in at | Traders |
| --- | --- | --- |
| MAKER1 | Fix 17111 | MakerBasic |
| TAKER1 | Fix 17112 | TakerBasic |
| TESTER | any gateway | - |

## Trading Day

The engine runs `Odx.OdxSecurityToken.SecurityToken.Session.TradingSession`: each phase of the day decides whether an order
trades, waits for the next cross, or is refused. Each change of phase is announced on the
internal messaging, and so is each cross completed, with the price it crossed at and the
shares that traded there. The day the simulator is generated with:

| Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- |
| Start | 0 | 0 |
| PreOpen | 1 | 2 |
| NoCancel | 6 | 25 |
| Open | 8 | 30 |
| PreClose | 10 | 35 |
| NoCancel | 15 | 55 |
| Close | 17 | 60 |
| End | 20 | 65 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.

While an auction collects, the day asks the engine what it would cross at, and the engine
answers on the internal messaging with the price, the shares that would pair there, and those
left over and on which side. The startup run asks once a turn; a served venue asks on this
cadence, in seconds:

| Auction | First ask after the collection starts | Then every | Then every, over the last part | Last part |
| --- | --- | --- | --- | --- |
| Opening | 0 | 5 | - | - |
| Closing | 0 | 5 | - | - |

The engine keeps one book and one kind of order, so the price it would cross at is the only
one it has: a feed that publishes several prices for an auction is given that one for each,
which is an approximation.

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement, not built, or measured on the venue's own feed.

`Odx.OdxSecurityToken.SecurityToken.MatchingEngine`

**Rebase** - セキュリティトークン取引に係る業務規程 (2026-08-21), 第12条2

- The venue: 「基準価格は、原則として、直前営業日の最終価格とする。」
- The engine: As the day ends the base price the next day's itayose is referred to becomes the last price the orderbook traded at that day; where it did not trade, the base price carries over. The Session exchange's day ends, so it rebases; the always open exchange's day does not, and it keeps its base.
- Not built: The base price of a day whose Session 2 is halted, which 第12条4 takes from Session 1 alone, and the base of a security token's first day (第12条5): START is never halted here, and its one orderbook trades from the declaration's reference. The adjustment of the base on an ex-rights day (権利落日, 業務規程 第2条(20)). And an itayose executing a tick beyond the limits where limit orders stand at them (制度要綱): the uncross crosses only at prices orders stand at, which are within them.

**RebaseUntraded** - セキュリティトークン取引に係る業務規程 (2026-08-21), 第12条2 (1) to (7); 業務規程施行規則, 別表-2

- The venue: 「約定が発生しなかった場合は、次の各号で定まる価格を翌営業日の基準価格とする。なお、以下のいずれの条件にも該当しなかった場合は、当該日の基準価格を翌営業日も引き継ぐこととする。また、第1号から第7号のいずれの場合であっても、当日の基準価格より上下でそれぞれ呼値の単位の100倍を限度とし」
- The engine: Where the day did not trade, the next day's base is worked out from the orders Session 2's itayose leaves, before they expire: (1) limit orders alone on both sides, their midpoint, the price nearer the day's base where two, and whichever of them is nearer where they stand a tick apart; (2) sells alone, market and limit, midway between the lowest limit and the lower price limit, the lower where two, the lowest limit where none; (3) buys alone, market and limit, midway between the highest limit and the upper price limit, the higher where two, the highest limit where none; (4) sell limits alone, the lowest; (5) buy limits alone, the highest; (6) market sells alone, midway between the base and the lower price limit, the lower where two; (7) market buys alone, midway between the base and the upper price limit, the higher where two. Otherwise the base carries over. The move is held within 100 ticks of the tick at the day's base. The price limits are the base plus and minus the width of 別表-2's band the base is in, the lower never below the lowest price there is, 1.00 yen. Every number is the declaration's: its LimitTable, which the orderbook's Listing names, and its Rebase Cap.
- Judgement: A midpoint is a price on the tick strictly between the two, or the two either side of the middle where it is none (「当該価格が複数ある場合」); where two are as near the base in (1), the lower. 「複数の指値注文」 and 「複数の成行…注文」 in (4) to (7) are taken to be one order or more. The tick of the cap is the one at the day's base. The orders weighed are those the day leaves after Session 2's itayose, before Session 2 expires them.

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
| Order entry (Tcp) | 127.0.0.1:17111 (MakerBasic), 17112 (TakerBasic) |
| Itch feed (Udp multicast) | :0 |
| ItchTcp stream (Tcp) | 127.0.0.1:17103 |

Recording output (order-entry log, market data captures) lands under `recordings/`.

## Latency

What this venue does under load is measured by the latency lab, which reads a capture of it
running in containers through the venue's own declaration: `omi-latency-lab`, generated from
the same specifications, with a worked example per venue. Nothing of the lab is in this tree.