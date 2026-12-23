# IEX Options Basic Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:9611 (MakerBasic), 9612 (TakerBasic), 9613 (TESTER) |
| Deep feed (Udp multicast) | 233.54.12.41:10041 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
