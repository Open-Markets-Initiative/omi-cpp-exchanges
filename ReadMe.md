# Omi C++ Exchanges

[![Build](https://github.com/Open-Markets-Initiative/omi-cpp-exchanges/actions/workflows/build.yml/badge.svg)](https://github.com/Open-Markets-Initiative/omi-cpp-exchanges/actions/workflows/build.yml)

[![Omi](https://github.com/Open-Markets-Initiative/Directory/blob/main/About/Images/Logo.png)](https://github.com/Open-Markets-Initiative/Directory)

**Beta**: this repository is an early release - interfaces, generated layouts, and
protocols are still evolving and may change without notice.

Omi C++ exchanges provide generated exchange simulators for common market data and order entry protocols.

Each simulator is a standalone C++ project: an order-entry gateway, a price-time matching engine -
trading continuously, or running the venue's trading day - market data feed publishers, the replay
services a client logs into, and traders that exercise the exchange end to end. The components are
generated once and deployed in up to three ways - one process with a thread per component, a
process per component on one host joined by rings in shared memory, and a process per component
across machines joined by Tcp - with the same framed internal messages on every link, whatever
carries it.

## Exchanges

| Simulator | Directory | Matching | Deployments |
| --- | --- | --- | --- |
| Investors Exchange Equities Basic | [iex/equities/basic](iex/equities/basic) | Always open | process |
| Investors Exchange Equities Open | [iex/equities/open](iex/equities/open) | Always open | process, system, distributed |
| Investors Exchange Equities Session | [iex/equities/session](iex/equities/session) | Trading day | process, system, distributed |
| Nse Futures and Options Basic | [nse/fo/20260907/basic](nse/fo/20260907/basic) | Always open | process |
| Nse Futures and Options | [nse/fo/20260907/open](nse/fo/20260907/open) | Always open | process, system, distributed |
| Nse Futures and Options Session | [nse/fo/20260907/session](nse/fo/20260907/session) | Trading day | process, system, distributed |
| Nasdaq Stock Market Basic | [nasdaq/equities/basic](nasdaq/equities/basic) | Always open | process |
| Nasdaq Stock Market Open | [nasdaq/equities/open](nasdaq/equities/open) | Always open | process, system, distributed |
| Nasdaq Stock Market Session | [nasdaq/equities/session](nasdaq/equities/session) | Trading day | process, system, distributed |
| Odx Equities Open | [odx/equities/open](odx/equities/open) | Trading day | process, system, distributed |
| Odx Equities Session | [odx/equities/session](odx/equities/session) | Trading day | process, system, distributed |
| Odx Security Token Open | [odx/securitytoken/open](odx/securitytoken/open) | Trading day | process, system, distributed |
| Odx Security Token Session | [odx/securitytoken/session](odx/securitytoken/session) | Trading day | process, system, distributed |

## Protocols

### Investors Exchange Equities Basic

| Role | Model |
| --- | --- |
| Order Entry | Iex.IexEquities.OrderEntry.Fix.v2.91 |
| Order Entry Session | Iex.IexEquities.Fix |
| Market Data (DeepPlus) | Iex.IexEquities.DeepPlus.IexTp.v1.05 |
| Always Open | Iex.IexEquities.Equities.Basic.TradingSession |
| Internal Messaging | Iex.IexEquities.BasicMatchingEngine.Ipc.v2026 |

### Investors Exchange Equities Open

| Role | Model |
| --- | --- |
| Order Entry | Iex.IexEquities.OrderEntry.Fix.v2.91 |
| Order Entry Session | Iex.IexEquities.Fix |
| Market Data (Tops) | Iex.IexEquities.Tops.IexTp.v1.66 |
| Market Data (Deep) | Iex.IexEquities.Deep.IexTp.v1.08 |
| Market Data (DeepPlus) | Iex.IexEquities.DeepPlus.IexTp.v1.05 |
| Snapshot (Deep) | Iex.IexEquities.Deep.Snap.v1.6 |
| Snapshot (Tops) | Iex.IexEquities.Tops.Snap.v1.6 |
| Snapshot (DeepPlus) | Iex.IexEquities.DeepPlus.Snap.v1.06 |
| Always Open | Iex.IexEquities.Equities.Open.TradingSession |
| Internal Messaging | Iex.IexEquities.MatchingEngine.Ipc.v2026 |

### Investors Exchange Equities Session

| Role | Model |
| --- | --- |
| Order Entry | Iex.IexEquities.OrderEntry.Fix.v2.91 |
| Order Entry Session | Iex.IexEquities.Fix |
| Market Data (Tops) | Iex.IexEquities.Tops.IexTp.v1.66 |
| Market Data (Deep) | Iex.IexEquities.Deep.IexTp.v1.08 |
| Market Data (DeepPlus) | Iex.IexEquities.DeepPlus.IexTp.v1.05 |
| Snapshot (Deep) | Iex.IexEquities.Deep.Snap.v1.6 |
| Snapshot (Tops) | Iex.IexEquities.Tops.Snap.v1.6 |
| Snapshot (DeepPlus) | Iex.IexEquities.DeepPlus.Snap.v1.06 |
| Trading Day | Iex.IexEquities.Equities.Session.TradingSession |
| Internal Messaging | Iex.IexEquities.MatchingEngine.Ipc.v2026 |

### Nse Futures and Options Basic

Exchange version 2026-09-07: the venue as of that day, speaking these protocol versions.

| Role | Model |
| --- | --- |
| Order Entry | Nse.NseFo.OrderEntry.Nnf.v9.50 |
| Order Entry Session | Nse.Nnf |
| Market Data (Mtbt) | Nse.NseFo.Mtbt.Tbt.v7.1 |
| Always Open | Nse.NseFo.FuturesAndOptions.Basic.TradingSession |
| Internal Messaging | Nse.NseFo.BasicMatchingEngine.Ipc.v2026.Basic |

### Nse Futures and Options

Exchange version 2026-09-07: the venue as of that day, speaking these protocol versions.

| Role | Model |
| --- | --- |
| Order Entry | Nse.NseFo.OrderEntry.Nnf.v9.50 |
| Order Entry Session | Nse.Nnf |
| Market Data (Mtbt) | Nse.NseFo.Mtbt.Tbt.v7.1 |
| Always Open | Nse.NseFo.FuturesAndOptions.Open.TradingSession |
| Internal Messaging | Nse.NseFo.MatchingEngine.Ipc.v2026.Open |

### Nse Futures and Options Session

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

### Nasdaq Stock Market Basic

| Role | Model |
| --- | --- |
| Order Entry | Nasdaq.NsmEquities.Orders.Ouch.v5.0 |
| Order Entry Session | Nasdaq.SoupBinTcp |
| Market Data (TotalView) | Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026 |
| Always Open | Nasdaq.NsmEquities.Equities.Basic.TradingSession |
| Internal Messaging | Nasdaq.NsmEquities.BasicMatchingEngine.Ipc.v2026 |

### Nasdaq Stock Market Open

| Role | Model |
| --- | --- |
| Order Entry | Nasdaq.NsmEquities.Orders.Ouch.v5.0 |
| Order Entry Session | Nasdaq.SoupBinTcp |
| Market Data (TotalView) | Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026 |
| Snapshot of TotalView (Glimpse) | Nasdaq.NsmEquities.TotalView.Glimpse.v5.0.2026 |
| Stream of TotalView (TotalViewTcp) | Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026 |
| Always Open | Nasdaq.NsmEquities.Equities.Open.TradingSession |
| Internal Messaging | Nasdaq.NsmEquities.MatchingEngine.Ipc.v2026 |

### Nasdaq Stock Market Session

| Role | Model |
| --- | --- |
| Order Entry | Nasdaq.NsmEquities.Orders.Ouch.v5.0 |
| Order Entry Session | Nasdaq.SoupBinTcp |
| Order Entry (Fix) | Nasdaq.NsmEquities.OrderEntry.Fix.v4.2 |
| Order Entry Session (Fix) | Nasdaq.NsmEquities.Fix |
| Market Data (TotalView) | Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026 |
| Snapshot of TotalView (Glimpse) | Nasdaq.NsmEquities.TotalView.Glimpse.v5.0.2026 |
| Stream of TotalView (TotalViewTcp) | Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026 |
| Trading Day | Nasdaq.NsmEquities.Equities.Session.TradingSession |
| Internal Messaging | Nasdaq.NsmEquities.MatchingEngine.Ipc.v2026 |

### Odx Equities Open

| Role | Model |
| --- | --- |
| Order Entry | Odx.OdxEquities.Pts.Ouch.v2.0 |
| Order Entry Session | Nasdaq.SoupBinTcp |
| Market Data (Itch) | Odx.OdxEquities.Pts.Itch.v2.2 |
| Snapshot of Itch (Glimpse) | Odx.OdxEquities.Pts.Glimpse.v2.0 |
| Stream of Itch (ItchTcp) | Odx.OdxEquities.TcpPts.Itch.v2.2 |
| Trading Day | Odx.OdxEquities.Equities.Open.TradingSession |
| Internal Messaging | Odx.OdxEquities.MatchingEngine.Ipc.v2026 |

### Odx Equities Session

| Role | Model |
| --- | --- |
| Order Entry | Odx.OdxEquities.Pts.Ouch.v2.0 |
| Order Entry Session | Nasdaq.SoupBinTcp |
| Market Data (Itch) | Odx.OdxEquities.Pts.Itch.v2.2 |
| Snapshot of Itch (Glimpse) | Odx.OdxEquities.Pts.Glimpse.v2.0 |
| Stream of Itch (ItchTcp) | Odx.OdxEquities.TcpPts.Itch.v2.2 |
| Trading Day | Odx.OdxEquities.Equities.Session.TradingSession |
| Internal Messaging | Odx.OdxEquities.MatchingEngine.Ipc.v2026 |

### Odx Security Token Open

| Role | Model |
| --- | --- |
| Order Entry | Odx.OdxSecurityToken.OrderEntry.Fix.v1.1 |
| Order Entry Session | Fix.Fix |
| Market Data (Itch) | Odx.OdxSecurityToken.Pts.Itch.v1.2 |
| Stream of Itch (ItchTcp) | Odx.OdxSecurityToken.Pts.Itch.v1.2 |
| Trading Day | Odx.OdxSecurityToken.SecurityToken.Open.TradingSession |
| Internal Messaging | Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 |

### Odx Security Token Session

| Role | Model |
| --- | --- |
| Order Entry | Odx.OdxSecurityToken.OrderEntry.Fix.v1.1 |
| Order Entry Session | Fix.Fix |
| Market Data (Itch) | Odx.OdxSecurityToken.Pts.Itch.v1.2 |
| Stream of Itch (ItchTcp) | Odx.OdxSecurityToken.Pts.Itch.v1.2 |
| Trading Day | Odx.OdxSecurityToken.SecurityToken.Session.TradingSession |
| Internal Messaging | Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 |

## Build

Requirements: C++20, CMake 3.28+, Boost

Everything at once - the root CMakeLists.txt builds each exchange and replay in the build of its
own that the lines after it use:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Or one at a time:

```bash
cmake -S iex/equities/basic -B build/iex/equities/basic -DCMAKE_BUILD_TYPE=Release
cmake --build build/iex/equities/basic --parallel
cmake -S iex/equities/open -B build/iex/equities/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/iex/equities/open --parallel
cmake -S iex/equities/session -B build/iex/equities/session -DCMAKE_BUILD_TYPE=Release
cmake --build build/iex/equities/session --parallel
cmake -S nse/fo/20260907/basic -B build/nse/fo/20260907/basic -DCMAKE_BUILD_TYPE=Release
cmake --build build/nse/fo/20260907/basic --parallel
cmake -S nse/fo/20260907/open -B build/nse/fo/20260907/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/nse/fo/20260907/open --parallel
cmake -S nse/fo/20260907/session -B build/nse/fo/20260907/session -DCMAKE_BUILD_TYPE=Release
cmake --build build/nse/fo/20260907/session --parallel
cmake -S nasdaq/equities/basic -B build/nasdaq/equities/basic -DCMAKE_BUILD_TYPE=Release
cmake --build build/nasdaq/equities/basic --parallel
cmake -S nasdaq/equities/open -B build/nasdaq/equities/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/nasdaq/equities/open --parallel
cmake -S nasdaq/equities/session -B build/nasdaq/equities/session -DCMAKE_BUILD_TYPE=Release
cmake --build build/nasdaq/equities/session --parallel
cmake -S odx/equities/open -B build/odx/equities/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/odx/equities/open --parallel
cmake -S odx/equities/session -B build/odx/equities/session -DCMAKE_BUILD_TYPE=Release
cmake --build build/odx/equities/session --parallel
cmake -S odx/securitytoken/open -B build/odx/securitytoken/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/odx/securitytoken/open --parallel
cmake -S odx/securitytoken/session -B build/odx/securitytoken/session -DCMAKE_BUILD_TYPE=Release
cmake --build build/odx/securitytoken/session --parallel
```

## Run

```bash
./build/iex/equities/basic/iex_simulator    # endpoints from iex/equities/basic/simulator.ini (--config <file> to override)
./build/iex/equities/basic/simulator_tests    # Boost.Test suite
./build/iex/equities/open/iex_simulator    # endpoints from iex/equities/open/simulator.ini (--config <file> to override)
./build/iex/equities/open/simulator_tests    # Boost.Test suite
./build/iex/equities/session/iex_simulator    # endpoints from iex/equities/session/simulator.ini (--config <file> to override)
./build/iex/equities/session/simulator_tests    # Boost.Test suite
./build/nse/fo/20260907/basic/nse_simulator    # endpoints from nse/fo/20260907/basic/simulator.ini (--config <file> to override)
./build/nse/fo/20260907/basic/simulator_tests    # Boost.Test suite
./build/nse/fo/20260907/open/nse_simulator    # endpoints from nse/fo/20260907/open/simulator.ini (--config <file> to override)
./build/nse/fo/20260907/open/simulator_tests    # Boost.Test suite
./build/nse/fo/20260907/session/nse_simulator    # endpoints from nse/fo/20260907/session/simulator.ini (--config <file> to override)
./build/nse/fo/20260907/session/simulator_tests    # Boost.Test suite
./build/nasdaq/equities/basic/nasdaq_simulator    # endpoints from nasdaq/equities/basic/simulator.ini (--config <file> to override)
./build/nasdaq/equities/basic/simulator_tests    # Boost.Test suite
./build/nasdaq/equities/open/nasdaq_simulator    # endpoints from nasdaq/equities/open/simulator.ini (--config <file> to override)
./build/nasdaq/equities/open/simulator_tests    # Boost.Test suite
./build/nasdaq/equities/session/nasdaq_simulator    # endpoints from nasdaq/equities/session/simulator.ini (--config <file> to override)
./build/nasdaq/equities/session/simulator_tests    # Boost.Test suite
./build/odx/equities/open/odx_simulator    # endpoints from odx/equities/open/simulator.ini (--config <file> to override)
./build/odx/equities/open/simulator_tests    # Boost.Test suite
./build/odx/equities/session/odx_simulator    # endpoints from odx/equities/session/simulator.ini (--config <file> to override)
./build/odx/equities/session/simulator_tests    # Boost.Test suite
./build/odx/securitytoken/open/odx_simulator    # endpoints from odx/securitytoken/open/simulator.ini (--config <file> to override)
./build/odx/securitytoken/open/simulator_tests    # Boost.Test suite
./build/odx/securitytoken/session/odx_simulator    # endpoints from odx/securitytoken/session/simulator.ini (--config <file> to override)
./build/odx/securitytoken/session/simulator_tests    # Boost.Test suite
```

Runtime endpoints (IPs/ports for the order-entry gateway, feed multicast groups, and
snapshot servers) are read from each exchange's simulator.ini at process start; edit and
restart to repoint connections, no regeneration required.

## Three ways to run a venue

| Version | Where | What it is |
| --- | --- | --- |
| Single process | `<simulator>/process` | one binary, a thread per component, every link a queue in its own memory. It takes turns and settles between them, so its counts are the same every run - the version a change is measured against. |
| One host | `<simulator>/system` | a process per component, every link a ring in shared memory. `launch.sh` makes the rings and brings the components up; `verify.sh` runs it and checks what they carried. |
| Across machines | `<simulator>/distributed` | a process per component, every link Tcp, the matching engine and recovery each a tier of their own. `compose.yaml` runs it as one container per component. |

Every simulator has the single process; the Deployments column above says which have the others.

## Latency

The latency lab is a repository of its own, `omi-latency-lab`, generated from the same
declarations: it reads a capture of a venue running in containers through the venue's own
address table and framing, and reports the matching engine, the fan out, the feed and each
trader's own turn as percentiles, as plots and on a page. The exchanges carry nothing of it.

Any questions, comments or requests: Open-Markets-Initiative@outlook.com