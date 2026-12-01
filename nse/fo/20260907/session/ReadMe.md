# Nse Futures and Options Session Simulator

Generated exchange simulator for Nse Futures and Options Session: an order-entry gateway, a price-time matching engine running the trading day,
a market data feed publisher, the replay services a client asks (Recovery, Snapshot),
and traders that exercise the exchange end to end. Every link between two components carries
framed Nse.NseFo.MatchingEngine.Ipc.v2026.Session messages: the gateway owns the client sockets, the engine owns the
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

Exchange version 2026-09-07: the venue as of that day, speaking these protocol versions.

| Role | Model |
| --- | --- |
| Order Entry | Nse.NseFo.OrderEntry.Nnf.v9.50 |
| Order Entry Session | Nse.Nnf |
| Market Data (Mtbt) | Nse.NseFo.Mtbt.Tbt.v7.1 |
| Range of Mtbt (Recovery) | Nse.NseFo.Recovery.Tbt.v7.1 |
| Snapshot of Mtbt (Snapshot) | Nse.NseFo.Snapshot.Tbt.v7.1 |
| Trading Day | Nse.NseFo.FuturesAndOptions.Session.TradingSession |
| Internal Messaging | Nse.NseFo.MatchingEngine.Ipc.v2026.Session |

## Orders and Clients

What a new order may be, as the venue's internal messaging carries it:

| Order | What it may be |
| --- | --- |
| Type | Market, Limit |
| Time in force | Day (`0`), Ioc (`1`) |

The clients the order entry admits, each at every gateway, and the port each logs in at: a port of
its own where the venue runs a gateway for each client, its traders' where it runs one for each
trader - any, for a client no trader logs in as - and the order entry's own where its gateway is
shared:

| Client | Logs in at | Traders |
| --- | --- | --- |
| 10001 | Nnf 10910 | MakerBasic |
| 10002 | Nnf 10910 | TakerBasic |

## Trading Day

The engine runs `Nse.NseFo.FuturesAndOptions.Session.TradingSession`: each phase of the day decides whether an order
trades, waits for the next cross, or is refused. Each change of phase is announced on the
internal messaging, and so is each cross completed, with the price it crossed at and the
shares that traded there. The day the simulator is generated with:

| Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- |
| PreOpen | 0 | 0 |
| LimitOnly | 3 | 15 |
| EntryClose | 5 | 24 |
| OrderMatching | 6 | 30 |
| Open | 7 | 45 |
| Close | 18 | 270 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement, not built, or measured on the venue's own feed.

`Nse.NseFo.FuturesAndOptions.MatchingEngine`

**PriceTime** - NNF Protocol 9.50, chapter 1 and Order Entry

- The venue: "It adopts the principles of an order driven market, based on price-time priority." "If the order does not match, the order is placed in the appropriate book with the price and time stamp."
- The engine: In the normal market an order trades with the best opposite price first and, at a price, with the order that came to rest there first, at the resting order's price; what is left of it rests behind every order already at its price (the chart's Send.Book.Cross).

**AmendPriority** - NNF Protocol 9.50, Effect of Modifying the Terms of an Order (on Price/Time Priority)

- The venue: Price: "Changing the order price will always result in the order losing its time priority." Quantity: "The quantity of an order can be reduced any number of times without the order losing its time priority. However, increasing the quantity of an order will always result in the order losing its time priority."
- The engine: A replace that only lowers an order's quantity, at the price it rests at, lowers it where it stands: it keeps its place and its id (the Session declaration's Lowered: Kept). Any other replace takes the order out and gives it again as an order entered then, so it rests behind every order already at its price (the chart's Send.Book.Cross for Receive.Order.Replace). The always open day answers no replace: its chart takes none, so a Replace Order reaching its engine changes nothing.
- Not built: NNF's Order Modification Request is not mapped to the Ipc by the gateway (NseFo.Session.Ipc.Transforms.xml), so only the Ipc's Replace Order reaches the engine: an NNF client cannot modify an order.

**CallAuction** - F&O consolidated circular NSE/FAOP/73928, 1.1 D, Trading session; NSE/FAOP/74970 A, Session Timings

- The venue: NSE/FAOP/73928: "Order matching period starts immediately after completion of order collection period." "Order will be matched at a single (equilibrium) price which will be open price." NSE/FAOP/74970, 9:00 am - 9:05 am: "Order entry, Modification and Cancellation for both limit and market orders."
- The engine: While pre-open order entry is open an order is held uncrossed for the call auction (the chart's Send.Book.Queue); at order matching what was collected uncrosses at one price (Send.Uncross.Opening), told as a Cross Completed and a Trade for each fill.

**EquilibriumPrice** - F&O consolidated circular NSE/FAOP/73928, 1.1 E, Determination of Equilibrium / Opening price

- The venue: "The equilibrium price is the price at which the maximum volume is executable." "In case more than one price meets the said criteria, the equilibrium price is the price at which there is minimum order imbalance quantity (unmatched order quantity)." "In case more than one price has same minimum order imbalance quantity, the equilibrium price is the price closest to the previous day's closing price." "Both limit and market orders reckon for computation of equilibrium price." "In case of only market orders exist both in the buy and sell side, then order is matched at base price. Therefore, Base price is the opening price."
- The engine: The call auction crosses at the price executing the most, then leaving the least unmatched, then nearest the base price - the reference the declaration states, the previous day's close - then the higher (the declaration's Uncross: Volume, Surplus, Reference, Higher). Only prices limit orders rest at are weighed, and a market order is counted at every one of them. Where none of those prices executes anything and market orders were collected on both sides, the base price is weighed, and they match there (the Session chart's Send.Uncross.Opening, Markets 'Reference').
- Judgement: Where the base price is midway between the two prices nearest it, NSE takes the base price itself; the engine weighs only prices orders rest at, and takes the higher, as the declaration says.

**AuctionPriority** - NSE/FAOP/74970 B, Order matching priority during the Pre-Open session

- The venue: "Market orders shall be given priority over limit orders. The sequence for order matching shall be as under: a) Eligible market orders shall be matched with eligible market orders in the order of time priority at the equilibrium price. b) Residual eligible market orders, in the order of time priority, shall be matched with limit orders in the order of price-time priority. c) Remaining limit orders shall be matched with limit orders in the order of price-time priority."
- The engine: The uncross fills the best buy against the best sell, the first come first filled within a price, and a market order stands before every price on its side: market orders against market orders first, then what is left of them against limit orders, then limit orders against limit orders.

**MarketOrderCarry** - F&O consolidated circular NSE/FAOP/73928, 1.1 F, Unmatched order; NNF Protocol 9.50, Order Modification Confirmation Response

- The venue: NSE/FAOP/73928: "All unmatched / outstanding limit orders will be moved to the normal market retaining the original time stamp. All unmatched / outstanding market orders will be modified to assign discovered equilibrium price and moved to normal market as limit orders with such modified time stamp." "In a situation where no equilibrium price is discovered in the pre-open session, all market orders are moved to normal market at base price following price time priority." "Order modification and/or cancellation of all unmatched / outstanding orders shall not be permitted before start of normal market session." NNF: "For unmatched ATO orders which are carried forward, derived price will be assigned, response for these orders will be sent to traders as "Unsolicited" modification response."
- The engine: What the call auction leaves of a limit order stays where it rests. What it leaves of a market order is priced at the price the auction crossed at, or the base price where it crossed nothing, and rests there behind every order already at that price, its owner told it was replaced under its own id (the chart's Send.Book.Convert). From order matching until the normal market opens a cancel is refused (Send.Cancel.Refused).
- Judgement: NNF says "Unmatched ATO/ Limit Pre-open orders are carried forward to the Normal Market without any change in time priority"; the circular's "with such modified time stamp" is followed for a market order. An equilibrium price is discovered where the auction matched any quantity, as the Session chart judges.

**LimitOnly** - NSE/FAOP/74970 A, Session Timings, and Additional Note b

- The venue: 9:05 am - 9:10 am: "Order entry, Modification and Cancellation for limit orders only" "No modification/ cancellation allowed for market orders" Additional Note: "During Order entry period when market orders are restricted, any market order placed shall be rejected by the Exchange with an appropriate error message on NEAT: "Market orders are currently not allowed""
- The engine: Once pre-open order entry takes limit orders alone, a market order entered, or a replace to one, is refused for its type (Order Refused, Type Not Allowed); a limit order is held for the call auction as before. A market order collected before then is locked in: its cancel is refused (Cancel Refused), and so is its modification (Order Refused) (the Session chart's Locked 'Market').

**EntryClose** - NSE/FAOP/74970, Annexure A, FAQ Version 2.0, questions 2, 8 and 9

- The venue: "Order collection period ends by system driven random closure in the last 2 minutes." "(*) Order matching period will start immediately after completion of order entry period." "During order matching period order modification, order cancellation, trade modification and trade cancellation are not allowed."
- The engine: From the close of pre-open order entry until the normal market opens, a new order or a replace is refused (Order Refused, Not Allowed) and a cancel is refused (Cancel Refused). When order entry closes is the declaration's, drawn within its last two minutes.
- Judgement: That a new order is refused from the close of order entry is the Session chart's: NSE's documents here say the order matching period starts as order entry completes, and name no rejection for an order arriving between.

**PreOpenBroadcasts** - NSE/FAOP/74970, Annexure A, FAQ Version 2.0, question 21

- The venue: "Pre-Open session has started in F&O segment for DD MMM YYYY." "Market orders are now restricted during pre-open session" "Pre-Open session has ended in F&O segment."
- The engine: The day announces each as it changes (Phase Announced: Pre Open Started, Market Orders Restricted, Pre Open Ended), and the normal market's start (Start Of Market Hours).
- Judgement: Pre-Open session has ended is announced as the call auction has matched, at 09:10: NSE's documents here give the words, not the time.

## Build

Requirements: C++20, CMake 3.28+, Boost

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## Run

```bash
./build/nse_simulator                # endpoints from simulator.ini
./build/nse_simulator --config my.ini
./build/simulator_tests              # Boost.Test suite
```

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:10910 |
| Mtbt feed (Udp multicast) | 239.70.70.62:17762 |
| Recovery range (Tcp) | 127.0.0.1:10970 |
| Snapshot snapshot (Tcp) | 127.0.0.1:10971 |

Recording output (order-entry log, market data captures) lands under `recordings/`.

## Latency

What this venue does under load is measured by the latency lab, which reads a capture of it
running in containers through the venue's own declaration: `omi-latency-lab`, generated from
the same specifications, with a worked example per venue. Nothing of the lab is in this tree.