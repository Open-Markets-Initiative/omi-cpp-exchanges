# iex/equities

Generated, as everything in this repository is: 3 simulators, each a standalone
project in a directory of its own. The repository's ReadMe lists every one, and how to build them.

## Exchanges

| Simulator | Directory | Matching |
| --- | --- | --- |
| Investors Exchange Equities Basic | [basic](basic) | Always open |
| Investors Exchange Equities Open | [open](open) | Always open |
| Investors Exchange Equities Session | [session](session) | Trading day |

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
