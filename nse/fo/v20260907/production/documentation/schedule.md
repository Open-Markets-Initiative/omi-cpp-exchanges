# Nse Futures and Options Production Schedule

## Schedule

The engine runs `NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.TradingSession`. Each change of phase is announced on the internal messaging, and
so is each cross completed, with the price it crossed at and the shares that traded there. The changes the simulator is generated with ([boards](boards.md) gives each board's chart and
what each phase takes):

| Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- |
| PreOpen | 0 | 0 |
| LimitOnly | 3 | 15 |
| EntryClose | 5 | 24 |
| OrderMatching | 6 | 30 |
| Open | 7 | 45 |
| ClosingRangeHalfHour | 15 | 243 |
| ClosingRangeWindow | 16 | 252 |
| LastHalfHour | 17 | 258 |
| ClosingRange | 17 | 261 |
| Close | 18 | 276 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.
