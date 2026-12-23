# London Stock Exchange Basic Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:16011 (the pool's gateway 1), 16012 (the pool's gateway 2) |
| Gtp feed (Udp multicast) | 239.70.71.11:26011 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
