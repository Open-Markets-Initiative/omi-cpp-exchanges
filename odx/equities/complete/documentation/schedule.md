# Odx Equities Complete Schedule

## Schedule

The engine runs `Odx.OdxEquities.Equities.Complete.TradingSession`. Each change of phase is announced on the internal messaging, and
so is each cross completed, with the price it crossed at and the shares that traded there. The changes the simulator is generated with ([boards](boards.md) gives each board's chart and
what each phase takes):

| Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- |
| Start | 0 | 0 |
| PreOpen | 1 | 10 |
| Open | 4 | 30 |
| Halt | 8 | 120 |
| Resume | 10 | 150 |
| Close | 16 | 270 |
| End | 20 | 300 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.
