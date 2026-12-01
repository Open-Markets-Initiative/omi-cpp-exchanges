# odx/equities

Generated, as everything in this repository is: 2 simulators, each a standalone
project in a directory of its own. The repository's ReadMe lists every one, and how to build them.

## Exchanges

| Simulator | Directory | Matching |
| --- | --- | --- |
| Odx Equities Open | [open](open) | Trading day |
| Odx Equities Session | [session](session) | Trading day |

## Protocols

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
