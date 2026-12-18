# Investors Exchange Equities Basic Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:9011 (MakerBasic), 9012 (TakerBasic), 9013 (TESTER) |
| DeepPlus feed (Udp multicast) | 233.54.12.3:10003 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
