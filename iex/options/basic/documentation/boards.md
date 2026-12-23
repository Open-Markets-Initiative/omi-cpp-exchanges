# IEX Options Basic Boards

The simulator makes no change of phase: the phases below are the chart's, as it answers an order in each.

## Venue

| | |
| --- | --- |
| Chart | `Iex.IexOptions.Options.Basic.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Iex.IexOptions.BasicMatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 2 |

Its orderbooks: AAPL  270115C00250000, AAPL  270115P00250000.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Continuous | taken | taken | taken |
