# Nasdaq Stock Market Production Boards

Each phase of a board's day decides whether an order for one of its orderbooks trades, waits for the next
cross, or is refused; the changes between them are the [schedule](schedule.md).
Each orderbook's facts are in [instruments](instruments.md).

## Venue

| | |
| --- | --- |
| Chart | `Nasdaq.NsmEquities.Equities.Session.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 3 ([instruments](instruments.md#venue)) |

Its orderbooks: ZVZZT, ZWZZT, ZXZZT.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Closed | refused | refused | refused |
| PreOpen | taken or refused, by condition | taken or refused, by condition | taken |
| OpeningLockIn | taken or refused, by condition | taken or refused, by condition | taken |
| OpeningLockOut | taken or refused, by condition | taken or refused, by condition | taken |
| OpeningLate | taken or refused, by condition | taken or refused, by condition | taken |
| Continuous | taken or refused, by condition | taken or refused, by condition | taken |
| Halted | taken or refused, by condition | taken or refused, by condition | taken |
| Quoting | taken or refused, by condition | taken or refused, by condition | taken |
| PreClose | taken or refused, by condition | taken or refused, by condition | taken |
| ClosingLockOut | taken or refused, by condition | taken or refused, by condition | taken |
| ClosingFreeze | taken or refused, by condition | taken or refused, by condition | taken |
| PostMarket | taken or refused, by condition | taken or refused, by condition | taken |
| HaltedPreClose | taken or refused, by condition | taken or refused, by condition | taken |
| HaltedClosingLockOut | taken or refused, by condition | taken or refused, by condition | taken |
| HaltedClosingFreeze | taken or refused, by condition | taken or refused, by condition | taken |
