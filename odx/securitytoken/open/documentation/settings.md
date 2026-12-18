# Odx Security Token Open Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:17011 (MakerBasic), 17012 (TakerBasic) |
| Itch feed (Udp multicast) | :0 |
| ItchTcp stream (Tcp) | 127.0.0.1:17003 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
