# Odx Equities Open Boards

Each phase of a board's day decides whether an order for one of its orderbooks trades, waits for the next
cross, or is refused; the changes between them are the [schedule](schedule.md).

## Venue

| | |
| --- | --- |
| Chart | `Odx.OdxEquities.Equities.Open.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Odx.OdxEquities.MatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 1 |

Its orderbooks: 9999.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Closed | refused | refused | taken |
| Continuous | taken or refused, by condition | taken | taken |
