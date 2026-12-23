# Nasdaq Stock Market Production Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:a port for each of its 8 gateways, below |
| Fix order entry (Tcp) | 127.0.0.1:18117 (FixMaker), 18118 (FixTaker) |
| TotalView feed, line A (Udp multicast) | 233.54.12.112:26479 |
| TotalView feed, line B (Udp multicast) | 233.49.196.112:26480 |
| Glimpse snapshot (Tcp) | 127.0.0.1:18102 |
| TotalViewTcp stream (Tcp) | 127.0.0.1:18103 |
| TotalViewRerequest retransmission (Tcp) | 127.0.0.1:18105 |

The Ouch order entry's gateways, the port each listens on and whose it is:

| Gateway | Port | Whose |
| --- | --- | --- |
| `gatewaymakerbasic` | 18111 | MakerBasic |
| `gatewaytakerbasic` | 18112 | TakerBasic |
| `gatewayreplay` | 18113 | Replay |
| `gatewayrequests` | 18114 | Requests |
| `gatewaymakersecond` | 18115 | MakerSecond |
| `gatewaytakersecond` | 18116 | TakerSecond |
| `gatewayfixmakerorders` | 18119 | FixMakerOrders |
| `gatewayfixtakerorders` | 18120 | FixTakerOrders |

Recording output (order-entry log, market data captures) lands under `recordings/`.

Served (`--serve`), the venue keeps its day as it goes, so that one stopped part way through it,
killed even, carries the day on when it is started again in the same directory. It keeps, each
where the component keeping it runs and named in simulator.ini's `[restart]`:

- `sequencer.journal`: every message its sequencer put in order
- `day.started`: when its day started
- `gateway.inputs`: what each gateway keeping a journal took in
- `trader.numbers`: the session numbers each FIX trader reached
- `outbound.journal`: the order its outbound sequencer passed the engines' events on in
- `outbound.told`: everything its outbound sequencer told the gateways and the feeds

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
