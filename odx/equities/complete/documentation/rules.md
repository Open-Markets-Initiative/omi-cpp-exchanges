# Odx Equities Complete Rules

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement or not built.

`Odx.OdxEquities.Equities.MatchingEngine`

**MinimumQuantity** - ODX PTS OUCH 2.0, 6.1 Enter Order Message, Minimum Quantity

- The venue: "Specifies the minimum acceptable quantity to execute. Non zero values are only supported for immediate orders."
- The engine: An Immediate order names the fewest shares it trades: it executes as it arrives only where at least that many rest within its price, and otherwise trades nothing and is accepted Dead. A Day order naming a minimum is rejected N, Invalid minimum quantity, by the gateway.
- Judgement: OUCH 2.0 says neither whether the minimum is met against several resting orders together or against each, nor what an Immediate order whose minimum is not met is told: the first is taken, and it is told as one that found nothing to trade with, accepted Dead (7.2).
- Not built: A replace naming a minimum for a Day order, which OUCH 2.0 has canceled with reason N (6.2, 7.4 Table 2): the replacement is taken with its minimum.
