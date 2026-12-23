# Odx Security Token Complete Boards

Each phase of a board's day decides whether an order for one of its orderbooks trades, waits for the next
cross, or is refused; the changes between them are the [schedule](schedule.md).

## Venue

| | |
| --- | --- |
| Chart | `Odx.OdxSecurityToken.SecurityToken.Complete.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 1 |

Its orderbooks: ST01.

What each phase takes of an order, as the chart answers it:

| Phase | New | Cancel |
| --- | --- | --- |
| Closed | refused | taken |
| Started | refused | taken |
| PreOpen | taken or refused, by condition | taken |
| PreOpenNcp | taken or refused, by condition | taken |
| Break | refused | taken |
| PreClose | taken or refused, by condition | taken |
| PreCloseNcp | taken or refused, by condition | taken |
| PostClose | refused | taken |
