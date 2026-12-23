# Cme Globex Open Boards

The simulator makes no change of phase: the phases below are the chart's, as it answers an order in each.

## Venue

| | |
| --- | --- |
| Chart | `Cme.Globex.FuturesAndOptions.Open.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Cme.Globex.MatchingEngine.Ipc.v1.0`, the venue's |
| Orderbooks | 35 |

Its orderbooks: ESZ6, ESZ6 C7600, SR3Z6 C9600, SR3Z6, ZQZ6, SR3:AB 01Y Z6, GBUZ6 C13000, LOZ6 C10950, OTNZ6 C1077, FEPOZ6, OZLZ6 C6600, GFF7 C3400, SCVX0Z6, ASRZ26, CPVZ6, CBZ6, AWZ6, G4J7, PRKZ6, HEZ6, SMEZ6 C7260, 1OZZ6, SOZ6 C7325, OGZ6 C3785, HZ5Z601, NNEZ26, CLZ6, NLSZ6, MGEZ6, ZTZ6, 6SH7-6SZ6, 6LZ6, ZYSIZ6, 0EOZ6, ECUNEZ6 C0440.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Open | taken or refused, by condition | taken or refused, by condition | taken |
