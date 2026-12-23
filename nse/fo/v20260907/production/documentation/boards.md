# Nse Futures and Options Production Boards

Each phase of a board's day decides whether an order for one of its orderbooks trades, waits for the next
cross, or is refused; the changes between them are the [schedule](schedule.md).

## Venue

| | |
| --- | --- |
| Chart | `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session`, the venue's |
| Orderbooks | 6 |

Its orderbooks: BANKNIFTY26DEC, NIFTY26DEC, MARUTI26DEC, SUZLON26DEC, BANKNIFTY27JAN, NIFTY27JAN.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Closed | refused | refused | taken |
| PreOpen | taken or refused, by condition | taken or refused, by condition | taken |
| LimitOnly | taken or refused, by condition | taken or refused, by condition | taken |
| EntryClosed | refused | refused | taken |
| Matched | refused | refused | taken |
| Open | taken or refused, by condition | taken or refused, by condition | taken |
