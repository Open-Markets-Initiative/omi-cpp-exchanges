# Odx Equities Complete Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:16111 (MakerBasic), 16112 (TakerBasic), 16113 (Replay) |
| Itch feed (Udp multicast) | 233.54.12.122:26502 |
| Glimpse snapshot (Tcp) | 127.0.0.1:16102 |
| ItchTcp stream (Tcp) | 127.0.0.1:16103 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
