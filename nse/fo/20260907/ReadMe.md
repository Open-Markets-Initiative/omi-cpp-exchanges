# nse/fo/20260907

Generated, as everything in this repository is: 3 simulators, each a standalone
project in a directory of its own. The repository's ReadMe lists every one, and how to build them.

Exchange version 2026-09-07: every simulator here is the venue as of that day.

## Exchanges

| Simulator | Directory | Matching |
| --- | --- | --- |
| Nse Futures and Options Basic | [basic](basic) | Always open |
| Nse Futures and Options | [open](open) | Always open |
| Nse Futures and Options Session | [session](session) | Trading day |

## Protocols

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
