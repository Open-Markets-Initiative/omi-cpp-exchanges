# London Stock Exchange Open Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:16111 (the pool's gateway 1), 16112 (the pool's gateway 2) |
| Gtp feed (Udp multicast) | 239.70.71.12:26012 |

Recording output (order-entry log, market data captures) lands under `recordings/`.

Served (`--serve`), the venue keeps its day as it goes, so that one stopped part way through it,
killed even, carries the day on when it is started again in the same directory. It keeps, each
where the component keeping it runs and named in simulator.ini's `[restart]`:

- `sequencer.journal`: every message its sequencer put in order
- `day.started`: when its day started
- `ordercache.inputs`: what the order cache its gateways share took in
- `trader.references`: the references each trader gave its orders

Started on a journal, the sequencer hands the engine that day before anything new, and the
engine, which stamps what it says with its sequencer's time, makes the same day again: the book,
and the feed with its sequence numbers, so a client logging into a stream from where it left off
is served what it missed. A change of the day whose time passed while the venue was down is made
at once. Remove what it keeps to start a new day. The startup run keeps none of it, and
the separated versions' `verify.sh` and the connection test each run a new day of their own,
leaving a day kept beside them as it is.

What a restart does not carry on: a client's order entry session, which logs on again from its
start; and an order resting from before the stop, which stays in the book and trades, but whose
fills reach no session and which cannot be canceled, because the gateway knows it only by the
session that entered it, and that session is gone.
