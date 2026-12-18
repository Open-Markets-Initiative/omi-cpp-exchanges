# Nasdaq Stock Market Basic Boards

The simulator makes no change of phase: the phases below are the chart's, as it answers an order in each.

## Venue

| | |
| --- | --- |
| Chart | `Nasdaq.NsmEquities.Equities.Basic.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Nasdaq.NsmEquities.BasicMatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 1 |

Its orderbooks: ZVZZT.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Continuous | taken | taken | taken |
