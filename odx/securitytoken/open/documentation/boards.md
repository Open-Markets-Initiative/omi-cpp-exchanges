# Odx Security Token Open Boards

Each phase of a board's day decides whether an order for one of its orderbooks trades, waits for the next
cross, or is refused; the changes between them are the [schedule](schedule.md).

## Venue

| | |
| --- | --- |
| Chart | `Odx.OdxSecurityToken.SecurityToken.Open.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 1 |

Its orderbooks: ST01.

What each phase takes of an order, as the chart answers it:

| Phase | New | Cancel |
| --- | --- | --- |
| Closed | refused | taken |
| Continuous | taken or refused, by condition | taken |
