# Nse Futures and Options Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:10900 |
| Mtbt feed (Udp multicast) | 239.70.70.61:17761 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
