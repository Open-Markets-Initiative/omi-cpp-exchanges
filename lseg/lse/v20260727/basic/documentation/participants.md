# London Stock Exchange Basic Participants

## Clients

The clients the order entry admits, each at every gateway, and the port each logs in at: a port of
its own where the venue runs a gateway for each client, its traders' where it runs one for each
trader - any, for a client no trader logs in as - and the order entry's own where its gateway is
shared:

| Client | Logs in at | Traders |
| --- | --- | --- |
| MAKER1 | Ntgi 16011 | MakerBasic |
| TAKER1 | Ntgi 16012 | TakerBasic |
| TESTER | any gateway | - |
