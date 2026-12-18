# Odx Security Token Complete Rules

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement or not built.

`Odx.OdxSecurityToken.SecurityToken.MatchingEngine`

**Rebase** - セキュリティトークン取引に係る業務規程 (2026-08-21), 第12条2

- The venue: 「基準価格は、原則として、直前営業日の最終価格とする。」
- The engine: As the day ends the base price the next day's itayose is referred to becomes the last price the orderbook traded at that day; where it did not trade, the base price carries over. The Complete exchange's day ends, so it rebases; the always open exchange's day does not, and it keeps its base.
- Not built: The base price of a day whose Session 2 is halted, which 第12条4 takes from Session 1 alone, and the base of a security token's first day (第12条5): START is never halted here, and its one orderbook trades from the declaration's reference. The adjustment of the base on an ex-rights day (権利落日, 業務規程 第2条(20)). And an itayose executing a tick beyond the limits where limit orders stand at them (制度要綱): the uncross crosses only at prices orders stand at, which are within them.

**RebaseUntraded** - セキュリティトークン取引に係る業務規程 (2026-08-21), 第12条2 (1) to (7); 業務規程施行規則, 別表-2

- The venue: 「約定が発生しなかった場合は、次の各号で定まる価格を翌営業日の基準価格とする。なお、以下のいずれの条件にも該当しなかった場合は、当該日の基準価格を翌営業日も引き継ぐこととする。また、第1号から第7号のいずれの場合であっても、当日の基準価格より上下でそれぞれ呼値の単位の100倍を限度とし」
- The engine: Where the day did not trade, the next day's base is worked out from the orders Session 2's itayose leaves, before they expire: (1) limit orders alone on both sides, their midpoint, the price nearer the day's base where two, and whichever of them is nearer where they stand a tick apart; (2) sells alone, market and limit, midway between the lowest limit and the lower price limit, the lower where two, the lowest limit where none; (3) buys alone, market and limit, midway between the highest limit and the upper price limit, the higher where two, the highest limit where none; (4) sell limits alone, the lowest; (5) buy limits alone, the highest; (6) market sells alone, midway between the base and the lower price limit, the lower where two; (7) market buys alone, midway between the base and the upper price limit, the higher where two. Otherwise the base carries over. The move is held within 100 ticks of the tick at the day's base. The price limits are the base plus and minus the width of 別表-2's band the base is in, the lower never below the lowest price there is, 1.00 yen. Every number is the declaration's: its LimitTable, which the orderbook's Listing names, and its Rebase Cap.
- Judgement: A midpoint is a price on the tick strictly between the two, or the two either side of the middle where it is none (「当該価格が複数ある場合」); where two are as near the base in (1), the lower. 「複数の指値注文」 and 「複数の成行…注文」 in (4) to (7) are taken to be one order or more. The tick of the cap is the one at the day's base. The orders weighed are those the day leaves after Session 2's itayose, before Session 2 expires them.
