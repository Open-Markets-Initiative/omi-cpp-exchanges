# Odx Security Token Complete Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:17111 (MakerBasic), 17112 (TakerBasic) |
| Itch feed (Udp multicast) | :0 |
| ItchTcp stream (Tcp) | 127.0.0.1:17103 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
