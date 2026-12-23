# London Stock Exchange Open Rules

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement or not built.

`Lseg.Lse.Equities.MatchingEngine`

**AmendPriority** - MIT201, Table 9, Impact of order modification on order priority

- The venue: A decrease of an order's size has "No impact" on its priority.
- The engine: A replace that only lowers an order's quantity, at the price it rests at, keeps its place (Amend.QuantityDecrease, KeepsPlace). Any other is given as a new order.

**AmendsTotal** - MIT203 21.3, 3.2.2.4; MIT801 22.1, 3000

- The venue: "Invalid order quantity (less than filled quantity)" (MIT801 22.1, 3000), and "Clients may not amend orders that are fully filled" (MIT203 21.3, 3.2.2.4).
- The engine: The quantity an amendment states is the order's new total, what it has executed included: the engine takes off it what the order has executed by the time it makes the amendment, a fill made while the amendment was on its way among it, and refuses one the fills have reached or passed (Amend.StatedQuantity, Total).

**SessionStatus** - MIT201 15.9, 4.4, Millennium exchange trading sessions; Business Parameters, Trading Cycles, SETS-L1

- The venue: "Order book instruments generally follow a trading day consisting of an opening auction, regular trading and, where applicable, a closing auction followed by a closing price crossing session." "As an instrument moves from one trading session to another, the Millennium Exchange information system disseminates the new status of that instrument via the instrument status message (GTP)."
- The engine: The day moves through its sessions as it is asked to (Request.Phase), and announces each as it starts (Phase Announced), in every security. The Closing Price Crossing session starts only in a security whose closing auction executed (ClosingPriceCrossing).

**OrderEntryHours** - MIT203 21.3, 10.0, Service availability (p. 83); MIT801 22.1, 9014, 9011 and 9008

- The venue: "Order Deletion 7:50 – 17:15", "Instrument in Pre-Trading session", "Instrument in Post-Close session", "Session is closed".
- The engine: A new order is refused before the opening auction call starts (Not Open) and from Post Close on (Not Allowed); an amendment from Post Close on; a resting order may be cancelled from the opening auction call until Post Close ends.
- Judgement: Decision (2026-12-13): entry from the opening auction call to the end of the Closing Price Crossing session. The documents publish the hours of deletion alone.

**CallAuction** - MIT201 15.9, 7.2, Auctions

- The venue: "but no automated execution occurs"
- The engine: In an auction call an order is entered, amended and cancelled, and rests uncrossed (the chart's Send.Book.Queue); as the call ends what it collected uncrosses at one price (Send.Uncross.Opening, Send.Uncross.Closing), a Trade for each fill, naming its auction.

**AuctionIndication** - MIT201 15.9, 7.2, Auctions (p. 54); GTP002 27.3, 3.11.16, Statistics Update

- The venue: "Throughout the entire period London Stock Exchange disseminates the most up-to-date indicative auction price and uncrossing volume, along with the auction imbalance direction and quantity. This will be updated whenever orders are added, deleted, modified and result in a new auction price/volume."
- The engine: While an opening or closing auction call collects, what it would cross at - its price, the quantity paired there, the side left over and how much - is told as soon as an order entered, amended or cancelled changes it (the matching engine part's Indicated: Immediately), and the feed publishes it as a Statistics Update of type 1, Indicative Auction Uncrossing Data. Where nothing would cross any longer it is told once, as Insufficient Orders for Auction.
- Judgement: A change made by anything but an order - a call starting with orders already in it - is told at the next tick of the venue's clock. Where nothing would cross the price and size told are 0.

**AuctionPrice** - MIT201 15.9, 7.2.4, Uncrossing algorithm

- The venue: "Maximises the executable volume", then "minimises the surplus volume", then "'market pressure' will be adopted", then "the auction price is selected with reference to the Dynamic Reference Price (DRP)": "equal or greater than the highest price, then the highest price", "equal or less than the lowest price, then the lowest price", "in between the two prices, then the DRP".
- The engine: The uncross finds its price by those steps, in that order (the matching engine part's Uncross: Volume, Surplus, MarketPressure, DynamicReference). The Dynamic Reference Price is the last price the security executed at, or its stated reference, the previous close, until it has.
- Judgement: Where the least surplus is left to buyers at some prices and to sellers at others, the two prices the reference is asked between are the highest of the first and the lowest of the second. A Dynamic Reference Price that is no multiple of the tick there is taken as it is: no document says otherwise.

**AuctionExtension** - MIT201 15.9, 7.2.1 and 7.2.3; Business Parameters, Trading Service Breakdown N5 and V5, Sector Breakdown AO, AP, BB, BC and BD, Trading Cycles notes; GTP002 27.3, 3.11.4

- The venue: "A price monitoring extension is triggered when at the end of the call period (or any preceding auction extension period) the indicative auction match price is greater than a configured tolerance away from the dynamic reference price". "The dynamic reference price is the last order book execution price (or previous closing price if more recent)". "Duration of each price monitoring extensions in minutes" 5; "Random period before uncrossing or extension invoked in seconds" 30.
- The engine: An opening or closing auction whose price would be further from the security's dynamic reference price than its instrument's tolerance (OpeningPriceMonitoring; ClosingFirstPriceMonitoring, then ClosingSecondPriceMonitoring) is extended five minutes and a random period of up to thirty seconds (Timer.Extension), once at the opening and at most twice at the close, then uncrosses whatever its price. The Instrument Status says the extension with Session Change Reason 4, Price Outside Range. After an extended closing auction the Closing Price Crossing session runs five minutes from its uncross, and Post Close follows it.
- Judgement: The Closing Price Crossing session after an extended closing auction lasts its scheduled five minutes from the uncross: the workbook says Post Close is "delayed by 5 minutes if 1 extension or by 10 minutes if more than 1 extension". The random period is drawn per extension for each security. The Instrument Status's New End Time, "New time the session will end" (GTP002 27.3, 3.11.4), is the extension's end without the random period, which hides when the call uncrosses.
- Not built: Price monitoring extensions of an AESP or resume auction, which are not built.

**OpeningPrice** - Workbook, Trading Service Breakdown, K5; GTP002 27.3, 3.11.16, Statistics Update

- The venue: Opening price: "First UT / AT". Statistic Type "2 Official Opening Price"; Opening/Closing Price Indicator "A UT", "B AT", "Populated if the Statistic Type is 2 or 3".
- The engine: A security's opening price is the price of its first trade of the day, its opening auction's (UT) or, where that executed nothing, its first automated trade (AT), the day beginning as its opening auction call starts (Send.Book.Begin). The engine says it as an Orderbook Price of type Open with what set it, and the feed publishes it as a Statistics Update of type 2 with that indicator.
- Judgement: The Statistic Size of the opening price's Statistics Update is 0, and the fields the guide gives for Statistic Type 1 are left unset. A security that trades nothing all day states no opening price.

**ClosingPrice** - Workbook, Trading Service Breakdown, L5; GTP002 27.3, 3.11.16, Statistics Update

- The venue: Closing price: the closing auction's, else "Mid best bid-offer immediately before start of closing auction", else the last automated trade, else the previous close. Statistic Type "3 Official Closing Price"; Opening/Closing Price Indicator "A UT", "C Mid of BBO", "D Last AT", "E Last UT", "I Previous Close".
- The engine: As a security's closing auction ends (Send.Book.Close, Window 'Late') its closing price is set: the price its closing auction executed at (UT), else the midpoint of its best bid and offer noted as the closing call started (Send.Book.Window, Marks 'Midpoint'; Mid of BBO), else the last price it traded at that day (Last AT, or Last UT where an uncross made it), else its reference, the previous close. The engine says it as an Orderbook Price of type Close with what set it, and the feed publishes it as a Statistics Update of type 3 with that indicator. The Closing Price Crossing session trades at it.
- Judgement: The midpoint is half a price unit up where the best bid and offer are an odd number of units apart, as Saudi Exchange's midpoint close is. "Last AT" is read as the last price the security traded at, told E Last UT where an uncross made it. The Statistic Size is 0, as the opening price's.
- Not built: F Manual: a closing price set by the venue's market supervision.

**Ticks** - MIT201 15.9, 5.5, Price format code (tick size); Business Parameters, Price Format; MIT801 22.1, 1201

- The venue: "If the price of an order/quote is not a multiple of the tick size on entry it will be rejected." "the tick size in operation is determined with reference to the intended price of the incoming order/quote".
- The engine: An order, or an amendment, whose price is no multiple of the tick of the range it falls in, by its security's Price Tick Table, is refused (Invalid Tick) in every session that collects or crosses orders; the order an amendment named stands as it was.

**PriceBand** - MIT201 15.9, 7.4, Detailed thresholds; Business Parameters, Sector Breakdown BE and BF; MIT801 22.1, 1202

- The venue: "price collars that restrict submission of orders that are more than a prescribed percentage away from the DRP and would otherwise cross the order book". "max price deviation allowed from dynamic reference price where order is more 'marketable' than reference price".
- The engine: The price collar: an order, or an amendment, that would trade with what rests against it, and is priced above the dynamic reference price to buy, or below it to sell, by more than its security's collar (RegularPriceCollar; AuctionPriceCollar in a call) is refused (Past Collar). One that nothing rests against is taken, however far it is.
- Judgement: In an auction call an order would cross where one it could match is already collected. An order exactly at the percentage is taken: the collar refuses "more than" it.

**MaximumOrderValue** - Business Parameters, Trading Service Breakdown Z5; MIT201 15.9, 7.4, Detailed thresholds; MIT801 22.1, 1005

- The venue: "Millennium Exchange also operates a maximum order value limit". "Maximum order value in sterling (or equivalent in trading currency)": "all FTSE 100 securities" 150m pounds, "all other SETS segments" 100m. "the Dynamic Reference price is used for (unpriced) Market Orders and also for sell limit orders where it is greater than the limit price".
- The engine: An order, or an amendment, worth more than its security's orders may be (MaximumOrderValue, in its trading currency) is refused (Past Maximum Value), in every session that collects or crosses orders: its quantity at its limit, or at the dynamic reference price for a Market Order and for a sell priced below it. One worth exactly that much is taken.
- Judgement: No document gives the rate an order's value is turned into sterling at: a security traded in euro or dollars is held to the sterling limit at the rates the Business Parameters publish for deferrals (Exchange Rates). An amendment is valued at its whole Order Qty, what it has executed included.
- Not built: The wider limit of an order whose time in force is for an auction alone (399m and 266m, AA5): none of those times in force is taken.

**MarketOrderSweep** - MIT201 15.9, 5.1, Market Order, and the note to Table 8.1; MIT203 21.3, Order Type

- The venue: "Market Orders cannot persist on the order book during the regular scheduled trading session". "An order that will execute at the best available prices until it is fully filled. Any remainder will be expired."
- The engine: In regular trading a Market Order trades with what rests against it, the best price first, whatever the prices; what is left of it expires and never rests.
- Not built: Its suspension at a price monitoring threshold, and its rest into the auction that follows: regular trading is not monitored yet.

**AuctionMarketOrders** - MIT201 15.9, 4.5, 5.1, Market Order, and 7.2.4, Uncrossing algorithm

- The venue: "A Market Order is un-priced, and therefore not price forming, but has price priority over all priced orders." "Any that remain unexecuted following the completion of the auction will be automatically deleted". "Where there are only Market Orders present on the book at an auction uncrossing, then no execution will occur, and any Market Orders will be expired following the end of the auction process." "During the CPX period, Market Orders and orders priced at the closing auction price are accepted."
- The engine: In an auction call a Market Order waits ahead of every price on its side and gives the auction none of its own; as the auction ends, what it left of its Market Orders is eliminated (Send.Book.Eliminate), whether or not it executed. In the Closing Price Crossing session one stands at the closing price, and its quantity may be amended; one only lowered keeps its place there.

**MarketOrderImbalance** - MIT201 15.9, 7.2.1 and 7.2.2; Business Parameters, Trading Service Breakdown O5, Q5, U5 and V5; GTP002 27.3, 3.11.4

- The venue: "A Market Order extension is triggered when at the end of the call period (or any preceding auction extension period) the indicative auction match price would result in Market Orders (un-priced) remaining unexecuted on the order book." "Duration of Market order extension in minutes" 2; "Maximum possible number of opening auction market order extensions" 1, and of "closing & EDSP auction market order extensions" 1.
- The engine: An opening or closing auction that would leave a Market Order unexecuted is extended two minutes and a random period of up to thirty seconds (Timer.MarketOrderExtension), once, whether before or after a price monitoring extension; the Instrument Status says so with Session Change Reason 3, Market Order Imbalance. It is asked before the price is. After it the auction uncrosses whatever it leaves.
- Judgement: The Market Order check comes first because 7.2.1 lists it first; no document says which extension is had where both would be. After an extended closing auction the Closing Price Crossing session runs its five minutes from the uncross, as it does after a price monitoring extension.

**ImmediateInCalls** - MIT201 15.9, 5.3 (p. 33); MIT801 22.1, 1506

- The venue: "During auction call sessions, any order (including Market Orders) with IOC and FOK TIF will be rejected." "Invalid TIF (IOC & FOK not permitted during auction calls)"
- The engine: An Immediate or Cancel or a Fill or Kill order entered in an auction call is refused for how long it lives (Other), and never rests.

**FillOrKill** - MIT201 15.9, 5.3, Table 7 (p. 32) and Table 8.1 (pp. 34 and 35)

- The venue: "Fill or Kill. Executed in full on entry or immediately expired." Table 8.1: FOK "Allowed" for Market and Limit Orders during regular trading and during the CPX session, "Rejected" during auction calls.
- The engine: A Fill or Kill order trades in full as it arrives in regular trading and in the Closing Price Crossing session - there at the closing price, against what rests at it - or none of it trades and it expires (the time in force Whole); In an auction call it is refused (ImmediateInCalls).
- Judgement: Its expiry is told with no reject code: MIT801 22.1 lists none for a Fill or Kill order that could not fill.

**UntilUncross** - MIT201 15.9, 5.3, Table 7 (p. 32) and Table 8.1 (pp. 34 and 35); MIT801 22.1, 1507

- The venue: "Participates in the opening auction with any remaining volume expired after uncrossing. Order rejected if an instrument does not have a scheduled opening auction or uncrossing has passed that day." "Invalid TIF (OPG not permitted outside opening auction call)".
- The engine: An At the Opening order is taken in the opening auction call and its extensions, collects with the call's other orders, and what the opening auction leaves of it expires as it uncrosses (Send.Book.Expire, Lifetime 'Opening'). In any other session it is refused (Other), which the Native gateway writes as 1507.
- Judgement: Table 8.1 gives "Until OPG uncross" for every auction call; an At the Opening order entered in the closing auction call is refused all the same, its day's opening uncross having passed. Its expiry is told with no reject code: MIT801 22.1 lists none for it.

**Expiring** - MIT201 15.9, 5.3, Table 7 (p. 32) and the notes after it (p. 33); MIT203 21.3, 8.4.1 and 3.7; MIT801 22.1, 1501 and 1502

- The venue: "Good Till Time. Any GTT orders with an expiry time during any auction call phase will not be expired until after uncrossing has completed and are therefore eligible to participate in that uncrossing." "GTT orders timed to expire during CPX trading session will be expired at the prescribed time. Any remaining GTT orders will be expired at the end of trading day." "Subject to above, GTT expiry times can be specified to the nearest second." "Invalid expire time (elapsed)", "Invalid expire time (time is for a future date)".
- The engine: A Good Till Time order is taken in every session that takes orders, carrying its Expire Date Time, and leaves the book once the venue's time reaches it, its owner told. One whose time comes while an auction collects stays in it, takes part in its uncross, and what is left of it leaves the book as it uncrosses (selected: Expire.TimedInAuction, AfterUncross); in the Closing Price Crossing session it leaves at its time. One whose time has come already is refused (Expire Time Elapsed, 1501), and one whose time is on another day (Other, 1502). What is left of one at the end of the day expires with the rest (DayOrders).
- Judgement: The venue's time reaches the engine a tick of its clock at a time, so an order expires up to a tick late. Its expiry is told with no reject code: MIT801 22.1 lists none for it.

**PriceMonitoring** - MIT201 15.9, 7.3 (p. 55) and 5.1 (p. 28); MIT202 p. 20; Workbook, Sector Breakdown, AV and AW

- The venue: "If the price of a potential execution is more than a defined percentage above or below the applicable reference price(s) then no executions at that price will occur. Instead, automatic execution will be temporarily suspended and an auction triggered." "If the automatic execution suspension period is triggered mid-way through the execution of a persistent order, any residual volume is added to the order book." "Non-persistent orders with a Time in Force Fill or Kill (FOK) that would otherwise breach a price monitoring threshold will be expired and no automatic execution suspension period will occur." IOC orders "are able to generate executions up to but not including the first price that breaches a price monitoring threshold. At this point, an automatic execution suspension period is triggered and all remaining volume of the IOC is expired." "The dynamic reference price is the last order book execution price (or previous closing price if more recent) prior to the submission of the incoming order." "The static reference price is the most recent auction price from the current day. Where that auction did not generate an execution, the next automated trade that follows the auction will be adopted instead." Regular Trading Dynamic Price Monitoring % and Static Price Monitoring % of each sector (FE10: 3 and 8).
- The engine: In regular trading an arriving order trades at any price no further from the dynamic reference, the price the security last traded at before the order arrived (the previous close until it trades), than its DynamicPriceMonitoring percentage of it, nor from the static reference, the price the day's last auction executed at, or where it executed nothing the next trade after it, than its StaticPriceMonitoring percentage; at the first price further it stops, and the security enters an AESP auction call (VolatilityAuction). What is left of a Day or Good Till Time order, a Market Order among them, rests in the call; what is left of an Immediate or Cancel order expires. A Fill or Kill order that could not execute in full within both tolerances expires whole and starts no call (selected: ContinuousMatch.PriceMonitoring, Tolerances).
- Judgement: A Market Order that would breach rests into the call it starts, as MIT201 5.1 has it ("Market Order actually triggers an AESP auction call"); MIT202 p. 20 has it "expired at the point of aggressing the order book during the Continuous Trading session". The breach is "more than" the percentage: an execution exactly that far away takes place. The static reference before the day's first auction is none, as no auction has yet executed; no order meets regular trading before the opening auction.
- Not built: The static and dynamic reference prices are not published on the feed (GTP's Statistics Update, Static and Dynamic Reference Price); the automated reference price updates of ETFs, ETCs and ETNs, which this simulator lists none of.

**VolatilityAuction** - MIT201 15.9, 7.2 (p. 54) and 7.3 (p. 55); MIT401 p. 23; GTP002 27.3, 3.11.4; Workbook, Trading Service Breakdown, B51

- The venue: "If a security in regular trading breaches its price monitoring it will enter an auction call period", "to allow the security's price to re-form in an orderly fashion and then be returned to regular trading". "AESP auction duration in minutes". Trading Status e, "AESP Auction Call"; Session Change Reason 5, "AESP Circuit Breaker Tripped"; Auction Type A, "AESP". A security in an AESP when a scheduled auction is due moves into it "without generating an immediate UT".
- The engine: The order stopping at a tolerance (PriceMonitoring) starts an AESP auction call: the security's Instrument Status is AESP Auction Call, reason 5. Orders are taken as in the opening call, an At the Opening order refused. After five minutes and a random period of up to thirty seconds the call uncrosses, its trades of Auction Type A, what it left of its Market Orders is deleted, and the security returns to regular trading (Instrument Status T). A security still in the call when the closing auction call is due moves into it without uncrossing.
- Judgement: No document held gives the AESP call's length, a field of the venue's daily reference data (MIT401 p. 23): five minutes, the length of a price monitoring extension, with the random period MIT201 7.2.1 puts before every uncross.
- Not built: A price monitoring or Market Order extension of the AESP call (AuctionExtension's NotBuilt).

**ClosingPriceCrossing** - MIT201 15.9, 4.5, Auction Volume Discovery & Closing Price Crossing Session, and Table 8; MIT801 22.1, 111201 and 3905

- The venue: "executions can only be executed at the closing auction price". "Orders priced at any other value will be rejected." "The other remaining orders from the closing auction that are priced worse than the closing auction price will remain inactive throughout the CPX unless amended, expired or cancelled." "Inactive orders may be made active by amending limit price to closing auction price. Any other order amendments are rejected." "If there is no closing auction execution due to an uncrossed book".
- The engine: Once the closing auction has executed, an order at its price trades with what rests at that price, and rests (Send.Book.CrossAtClose); an order or an amendment at any other price is refused for it (Not Closing Price); an Immediate or Cancel order is taken, and what it does not execute expires. Where the closing auction executes nothing, the security goes to Post Close at once, and the session is passed over.
- Judgement: The time in force CPX is not taken. Post Close starts at once where the session is passed over: the documents say that it does not occur, and not when the next one starts.

**ClosingPriceOrdersExpire** - MIT201 15.9, 4.5, Auction Volume Discovery & Closing Price Crossing Session

- The venue: "Any orders entered during CPX session will be expired at the transition to the post close session in line with the Time in Force used."
- The engine: As the session ends what rests of each order entered in it expires (Send.Book.Expire, Until 'Phase'), its owner told. One entered before it stands until Post Close ends, amended in the session or not.
- Judgement: Every order entered in the session, a Day order too: "any orders" is read ahead of "in line with the Time in Force used".

**DayOrders** - MIT201 15.9, 5.3 (p. 32); GTP001 17.4, 3.1.3; MIT801 22.1, 1550

- The venue: "Expired at the end of the day on which it was entered". "At market close, all open orders are removed from the order book and a final Delete Order message is disseminated".
- The engine: As Post Close ends every order left in a book expires (the chart's Send.Book.Expire), each told eliminated with the quantity it had open.
- Judgement: At the end of Post Close, 17:15, which is when orders may no longer be deleted: the documents do not give the minute.
