# Odx Equities Open Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:16011 (MakerBasic), 16012 (TakerBasic), 16013 (Replay) |
| Itch feed (Udp multicast) | 233.54.12.121:26501 |
| Glimpse snapshot (Tcp) | 127.0.0.1:16002 |
| ItchTcp stream (Tcp) | 127.0.0.1:16003 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
