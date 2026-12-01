# nasdaq/equities

Generated, as everything in this repository is: 3 simulators, each a standalone
project in a directory of its own. The repository's ReadMe lists every one, and how to build them.

## Exchanges

| Simulator | Directory | Matching |
| --- | --- | --- |
| Nasdaq Stock Market Basic | [basic](basic) | Always open |
| Nasdaq Stock Market Open | [open](open) | Always open |
| Nasdaq Stock Market Session | [session](session) | Trading day |

## Protocols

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
