# Nasdaq Stock Market Production Checks

## State check

`nasdaq_state_check` holds the engine's priority to a captured day of the venue's own TotalView feed:

```bash
./build/nasdaq_state_check [--port <udp port>] <capture.pcap> ...
zstd -dc day/*.pcap.zst | ./build/nasdaq_state_check -
```

Every order the venue showed is held in its security's engine, placed as the engine places a
shown order, and each execution the venue reported of a resting order is set beside the order
the engine would have traded first on that side: the first at the best price. Where the venue
took another, the report says whether it stood at the best price behind others or at a worse
one. Interest the feed never shows - hidden and reserve size, midpoint pegs, on-open and
on-close orders - trades without an order on it, so the venue's crosses are not checked: the
interest that decides them is not on the feed.

## Book check

`nasdaq_book` holds the book the venue's TotalView feed builds against the engine's own.
The book is generated from the book model Nasdaq.NsmEquities.Equities (`common/book/`), and each feed message
the model binds to an operation is applied to it. Run the venue with its book written as it goes -
`[book] dump = book.csv` and `every = phase`, or a number of milliseconds - then:

```bash
./build/nasdaq_book recordings/marketdata/TotalView.dat book.csv
```

Each time the engine was asked for its book, the feed's recorder marked where in the feed the
answer belongs (`TotalView.dat.books`). At each mark the two books are compared: the same orders,
each on the same side at the same price for what the engine's book shows of it, and at each price
in the order the engine would fill them. What the engine holds and does not show - a hidden
order, the rest of a reserve order - is no part of a book built from the feed, and is not compared.
