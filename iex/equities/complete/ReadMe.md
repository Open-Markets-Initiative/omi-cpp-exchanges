# Investors Exchange Equities Complete Simulator

Generated exchange simulator for Investors Exchange Equities Complete: an order-entry gateway for each trader, a price-time matching engine running each board's trading day,
market data feed publishers, the replay services a client asks (DeepSnap, TopsSnap, DeepPlusSnap, DeepGapFill, TopsGapFill, DeepPlusGapFill),
and traders that exercise the exchange end to end. Every link between two components carries
framed Iex.IexEquities.MatchingEngine.Ipc.v2026 messages: the gateway owns the client sockets, the engine owns the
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
| Order Entry | Iex.IexEquities.OrderEntry.Fix.v2.91 |
| Order Entry Session | Iex.IexEquities.Fix |
| Market Data (Tops) | Iex.IexEquities.Tops.IexTp.v1.66 |
| Market Data (Deep) | Iex.IexEquities.Deep.IexTp.v1.08 |
| Market Data (DeepPlus) | Iex.IexEquities.DeepPlus.IexTp.v1.05 |
| Snapshot of Deep (DeepSnap) | Iex.IexEquities.Deep.Snap.v1.6 |
| Snapshot of Tops (TopsSnap) | Iex.IexEquities.Tops.Snap.v1.6 |
| Snapshot of DeepPlus (DeepPlusSnap) | Iex.IexEquities.DeepPlus.Snap.v1.06 |
| Retransmission of Deep (DeepGapFill) | Iex.IexEquities.IexTpGapFill.Tcp.v1.26 |
| Retransmission of Tops (TopsGapFill) | Iex.IexEquities.IexTpGapFill.Tcp.v1.26 |
| Retransmission of DeepPlus (DeepPlusGapFill) | Iex.IexEquities.IexTpGapFill.Tcp.v1.26 |
| Trading Day (IexListed) | Iex.IexEquities.Equities.Session.TradingSession |
| Trading Day (NonIexListed) | Iex.IexEquities.Equities.Session.NonIexListed.TradingSession |
| Internal Messaging | Iex.IexEquities.MatchingEngine.Ipc.v2026 |

## Orders and Clients

What a new order may be, as the venue's internal messaging carries it:

| Order | What it may be |
| --- | --- |
| Type | Market, Limit, Pegged |
| Time in force | Day (`0`), Ioc (`3`), Fok (`4`), Gtx (`5`), Gtt (`6`), System Hours (`M`), At The Opening (`2`), At The Close (`7`) |
| Cross | Continuous (`N`), Opening (`O`), Closing (`C`), Halt (`H`) |

The clients the order entry admits, each at every gateway, and the port each logs in at: a port of
its own where the venue runs a gateway for each client, its traders' where it runs one for each
trader - any, for a client no trader logs in as - and the order entry's own where its gateway is
shared:

| Client | Logs in at | Traders |
| --- | --- | --- |
| MAKER1 | Fix 9111 | MakerBasic |
| TAKER1 | Fix 9112 | TakerBasic |

## Trading Days

The engine runs a day for each board the venue lists orderbooks on, each as the board's chart
states it: each phase of a board's day decides whether an order for one of its orderbooks
trades, waits for the next cross, or is refused.

| Board | Chart | Orderbooks |
| --- | --- | --- |
| IexListed | `Iex.IexEquities.Equities.Session.TradingSession` | ZEXIT, ZIEXT, ZXIET |
| NonIexListed | `Iex.IexEquities.Equities.Session.NonIexListed.TradingSession` | ZJZZT |

Each change of phase is made of one board's day, in every orderbook listed on that board, and
is announced on the internal messaging, as is each cross completed, with the price it crossed
at and the shares that traded there. The days the simulator is generated with:

| Board | Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- | --- |
|  | PreOpen | 0 | 0 |
| IexListed | OpeningLockIn | 3 | 27 |
| IexListed | OpeningLockOut | 4 | 29 |
| IexListed | Open | 4 | 30 |
| NonIexListed | Open | 4 | 30 |
| IexListed | Halt | 8 | 120 |
| IexListed | Resume | 10 | 150 |
| IexListed | PreClose | 14 | 240 |
| IexListed | ClosingLockOut | 18 | 269 |
| IexListed | Close | 18 | 270 |
| NonIexListed | Close | 18 | 270 |
|  | End | 20 | 300 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.
## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement, not built, or measured on the venue's own feed.

`Iex.IexEquities.Equities.MatchingEngine`

**Pegged** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(3), (9), (13) and (18), pp. 201, 204, 208 and 213

- The venue: A Midpoint Peg Order is "A pegged order that upon entry and when posting to the Order Book, the price of the order is automatically adjusted by the System to be equal to and ranked at the less aggressive of the Midpoint Price or the order's limit price, if any." (Rule 11.190(b)(9))
- The venue: An Offset Peg Order is priced at "the less aggressive of the primary quote (i.e. the NBB for buy orders and NBO for sell orders) plus or minus an offset amount or the order's limit price, if any" (Rule 11.190(b)(13)); a Market Peg Order at "the less aggressive of the contra-side primary quote (i.e., the NBO for buy orders and NBB for sell orders) minus (plus) an offset amount for buy (sell) orders, if any, or the order's limit price, if any" (Rule 11.190(b)(18)).
- The venue: "Note that pegged orders must be non-displayed." (Rule 11.190(b)(3)(A))
- The engine: A pegged order is never shown. A Midpoint Peg rests at the midpoint of the best bid and offer the book shows, no further than its limit - a midpoint between two prices taken at the price away from the other side, a buy's below and a sell's above; an Offset Peg at the best price on its own side, and a Market Peg at the best on the other, each moved by its PegDifference and neither beyond the other side's best. One with nothing to follow waits out of the book, and goes where it is never to rest. As each order arrives, every pegged order the quote has moved posts again at its new price, behind what rests there.
- Judgement: The NBBO is the book's own best shown bid and offer: the simulator has no other market.
- Judgement: A pegged order follows the quote as each order arrives, not as the quote changes otherwise.
- Not built: The Primary, Discretionary, Corporate Discretionary and Market Maker pegs: an order for one is refused as of a type the engine has not.

**Hidden** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(3), p. 200; Rule 11.220(a)(1), p. 235

- The venue: A Non-Displayed Order is "An order for which no portion is displayed on the Exchange." (Rule 11.190(b)(3))
- The venue: "Displayed orders and displayed portions of orders will have precedence over non-displayed orders"; "The System shall rank equally priced trading interest with the same display within the System in time priority." (Rule 11.220(a)(1)(B), (C))
- The engine: An order the book does not show - a limit order whose MaxFloor is 0, and every pegged order - rests and trades unseen, behind every shown order at its price and in time order among the unseen.
- Not built: Reserve orders, a displayed portion with the rest non-displayed (Rule 11.190(b)(2)): a MaxFloor above 0 is not carried.

**Expiring** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(c)(6), p. 216; IEX FIX Specification v2.91, ExpireTime (126), p. 12

- The venue: Orders marked GTT "may trade or route during System Hours and expire at the earlier of the User specified expire time or the end of the Post-Market Session." (Rule 11.190(c)(6))
- The venue: ExpireTime: "Required for GTT orders. Must be today's date with a valid value within the remaining trading time." (FIX Specification v2.91)
- The engine: A GTT order expires by its own ExpireTime: once the venue's time, which its day hands the engine, has reached it, it leaves the book and its owner is told. One whose ExpireTime has already come, or that states none, is refused for its time in force.
- Judgement: The venue's time reaches the engine a tick of its day's clock at a time, so an order expires up to a tick late. One whose ExpireTime is past the end of System Hours, or not today, is taken, and expires when System Hours end.

**Instructed** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(6), p. 201; IEX FIX Specification v2.91, ExecInst (18) and Appendix E

- The venue: An IEX Only Order is "An order that is to be ranked and executed on the Exchange pursuant to IEX Rule 11.220 and IEX Rule 11.230(a)(1) or canceled, without routing away to an away trading center." (Rule 11.190(b)(6))
- The engine: An order's instruction says how it is handled beside its type: IEX Only, Router, ISO, Trade-At ISO or Discretionary Limit, each taken only where the day's phase takes it, and the day may take every order of one instruction out as its hours end. Whatever its instruction, an order trades on the book as an IEX Only order does.
- Judgement: The simulator is IEX alone, with no away market and no quote of another venue's: a Router order is never routed, an ISO and a Trade-At ISO trade as IEX Only orders do, and a Discretionary Limit order does not step back while the quote is unstable.
- Not built: Routing to away trading centers (Rule 11.230); the price sliding of an IEX Only order posting to the Order Book (Rule 11.190(h)); the quote instability of a Discretionary Limit order (Rule 11.190(g)).

**CrossOnly** - Investors Exchange Rule Book (2026-10-29), Rule 11.350(a)(20), (21), (24) and (25), pp. 283-284; Rule 11.350(c)(3)(A) and (d)(3)(A), pp. 292 and 294

- The venue: A "Limit-On-Close" or "LOC" order is "a limit order that specifically requests execution at the IEX Official Closing Price and is designated for execution in the Closing Auction" (Rule 11.350(a)(20)), and a "Limit-On-Open" or "LOO" order "a limit order that specifically requests execution at the IEX Official Opening Price" (Rule 11.350(a)(21)); MOC and MOO orders are the market orders of each (Rule 11.350(a)(24), (25)).
- The venue: "LOO, MOO, and market orders that are not fully executed at the conclusion of the Opening Auction will be canceled immediately after the Opening Auction match." (Rule 11.350(c)(3)(A)) "LOC, MOC, and pegged orders, as well as limit orders with a TIF of DAY that are not fully executed at the conclusion of the Closing Auction will be canceled immediately after the Closing Auction match" (Rule 11.350(d)(3)(A)).
- The engine: An order for one cross alone - At the Opening (TimeInForce 2) or At the Close (TimeInForce 7) - waits aside, unseen and trading with nothing, until that cross collects; it then joins the cross, and what is left of it once the cross completes is eliminated, its owner told. The Opening and the Closing Cross are each done for the day once completed.
- Not built: The Halt Auction's own orders, and an auction order's refusal as a pegged order (Rule 11.350(a)(20)): neither is checked.

**MinimumQuantity** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(11), pp. 206-207

- The venue: A Minimum Quantity Order is "A non-displayed, non-routable order which must have at least the minimum indicated share size satisfied in order to execute." (Rule 11.190(b)(11))
- The venue: "If marked Composite, it executes against all willing resting orders of any size, provided that the aggregate execution size is equal to or greater than its effective minimum quantity." "MQTY are not eligible to participate in the Opening Process pursuant to IEX Rule 11.231." (Rule 11.190(b)(11)(G)(iii)(a), (F))
- The engine: An order names the fewest shares it trades as its MinQty. As it arrives it executes only where at least that many rest within its price, counting every resting order it is not too small for, against several orders together; otherwise it posts unseen at its price, or a tick short of the best price on the other side where its price would cross it. Once posted it trades only with an order of at least its minimum, and once fewer shares are left of it than its minimum, what is left is its minimum. It is never shown; one entered to be shown is taken as IOC. It takes no part in a cross: it is set aside while the cross is made, and rejoins behind what rests at its price.
- Judgement: Every Minimum Quantity order is taken as marked Composite, the one of the rule's methods that executes against several resting orders together.
- Not built: MinExec with Cancel Remaining and MinExec with AON Remaining (MinQtyInstruction, Rule 11.190(b)(11)(G)); and the refusal of a displayed order with a MinQty, which the engine takes as IOC instead.

**EffectiveMinimumQuantity** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(11), pp. 206-207

- The venue: "Upon order entry or order amendment by the User the "effective minimum quantity" of an order is equal to the lesser of the submitted minimum quantity or the total share size of the order." (Rule 11.190(b)(11))
- The engine: An order's minimum, as it is entered or replaced, is the lesser of the minimum it states and its own size, so an order stating more than its size trades with as much as its size.

**SelfMatchPrevention** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(e), p. 217; IEX FIX Specification v2.91, Anti-Internalization Qualifiers (7928), pp. 11-12

- The venue: "Any active order that is part of the same AIQ group will be prevented from executing against a resting opposite side order that is part of the same AIQ group. The AIQ modifier on the order with the newer timestamp will control the interaction between the two orders in an AIQ group." (Rule 11.190(e))
- The venue: "If the newer order is marked or designated with the CN AIQ modifier, then the newer order will be cancelled back to the originating User. The older order will remain on the Order Book." "If the newer order is marked or designated with the CB AIQ modifier, then the entire size of both orders will be cancelled back to the originating User." (Rule 11.190(e)(2)(B), (C))
- The venue: "If the newer order is marked or designated with the CO AIQ modifier, then the older order will be canceled back to the originating User." "If the orders are not equivalent in size, then the smaller of the two orders will be cancelled back to the originating User and the larger order will remain on or post to the Order Book." (Rule 11.190(e)(2)(A), (D))
- The engine: Two orders of one group, each stating a modifier, do not trade with each other. The arriving order's modifier says what is done of them: Cancel Newest cancels the arriving order, Cancel Oldest the resting one, the arriving one trading on and posting what is left, Cancel Both both, and Cancel Smallest the smaller - both where they are equal. Each canceled order is told what would have traded, at what price and against which order. Nothing is prevented in a cross.
- Judgement: The group is the one the Ipc carries; who an order's owner is - its port's Account - is the order entry's to say.
- Not built: Decrement Larger (DLO), which lowers the larger order by the smaller's size: an order stating it is taken as stating Cancel Smallest.

## Build

Requirements: C++20, CMake 3.28+, Boost

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## Run

```bash
./build/iex_simulator                # endpoints from simulator.ini
./build/iex_simulator --config my.ini
./build/simulator_tests              # Boost.Test suite
```

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:9111 (MakerBasic), 9112 (TakerBasic) |
| Tops feed (Udp multicast) | 233.54.12.11:10101 |
| Deep feed (Udp multicast) | 233.54.12.12:10102 |
| DeepPlus feed (Udp multicast) | 233.54.12.13:10103 |
| DeepSnap snapshot (Tcp) | 127.0.0.1:11479 |
| TopsSnap snapshot (Tcp) | 127.0.0.1:11480 |
| DeepPlusSnap snapshot (Tcp) | 127.0.0.1:11481 |
| DeepGapFill retransmission (Tcp) | 127.0.0.1:11482 |
| TopsGapFill retransmission (Tcp) | 127.0.0.1:11483 |
| DeepPlusGapFill retransmission (Tcp) | 127.0.0.1:11484 |

Recording output (order-entry log, market data captures) lands under `recordings/`.

## Latency

What this venue does under load is measured by the latency lab, which reads a capture of it
running in containers through the venue's own declaration: `omi-latency-lab`, generated from
the same specifications, with a worked example per venue. Nothing of the lab is in this tree.