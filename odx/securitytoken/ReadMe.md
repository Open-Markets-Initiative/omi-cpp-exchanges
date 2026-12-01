# odx/securitytoken

Generated, as everything in this repository is: 2 simulators, each a standalone
project in a directory of its own. The repository's ReadMe lists every one, and how to build them.

## Exchanges

| Simulator | Directory | Matching |
| --- | --- | --- |
| Odx Security Token Open | [open](open) | Trading day |
| Odx Security Token Session | [session](session) | Trading day |

## Protocols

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
