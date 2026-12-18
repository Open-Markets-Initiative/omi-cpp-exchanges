# Nse Futures and Options Basic Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:10901 (MakerBasic), 10902 (TakerBasic), 10903 (10003) |
| NnfDirect order entry (Tcp) | 127.0.0.1: |
| Mtbt feed (Udp multicast) | 239.70.70.61:17761 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
