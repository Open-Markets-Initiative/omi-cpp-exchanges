# Cme Globex Complete Components

Each component is a process of its own where the components run apart. Its heading leads to its directory.
What one reads and writes is as its part states it, in the part's own model; a component naming no part is not a
part of its own yet, so nothing states what it reads and writes.

## Gateways

### [`gateway50`](../system/gateways/gateway50)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway50/`](../system/gateways/gateway50) and [`distributed/gateways/gateway50/`](../distributed/gateways/gateway50), on machine `entry`.

### [`gateway52`](../system/gateways/gateway52)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway52/`](../system/gateways/gateway52) and [`distributed/gateways/gateway52/`](../distributed/gateways/gateway52), on machine `entry`.

### [`gateway54`](../system/gateways/gateway54)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway54/`](../system/gateways/gateway54) and [`distributed/gateways/gateway54/`](../distributed/gateways/gateway54), on machine `entry`.

### [`gateway56`](../system/gateways/gateway56)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway56/`](../system/gateways/gateway56) and [`distributed/gateways/gateway56/`](../distributed/gateways/gateway56), on machine `entry`.

### [`gateway58`](../system/gateways/gateway58)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway58/`](../system/gateways/gateway58) and [`distributed/gateways/gateway58/`](../distributed/gateways/gateway58), on machine `entry`.

### [`gateway60`](../system/gateways/gateway60)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway60/`](../system/gateways/gateway60) and [`distributed/gateways/gateway60/`](../distributed/gateways/gateway60), on machine `entry`.

### [`gateway61`](../system/gateways/gateway61)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway61/`](../system/gateways/gateway61) and [`distributed/gateways/gateway61/`](../distributed/gateways/gateway61), on machine `entry`.

### [`gateway62`](../system/gateways/gateway62)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway62/`](../system/gateways/gateway62) and [`distributed/gateways/gateway62/`](../distributed/gateways/gateway62), on machine `entry`.

### [`gateway64`](../system/gateways/gateway64)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway64/`](../system/gateways/gateway64) and [`distributed/gateways/gateway64/`](../distributed/gateways/gateway64), on machine `entry`.

### [`gateway68`](../system/gateways/gateway68)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway68/`](../system/gateways/gateway68) and [`distributed/gateways/gateway68/`](../distributed/gateways/gateway68), on machine `entry`.

### [`gateway70`](../system/gateways/gateway70)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway70/`](../system/gateways/gateway70) and [`distributed/gateways/gateway70/`](../distributed/gateways/gateway70), on machine `entry`.

### [`gateway71`](../system/gateways/gateway71)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway71/`](../system/gateways/gateway71) and [`distributed/gateways/gateway71/`](../distributed/gateways/gateway71), on machine `entry`.

### [`gateway72`](../system/gateways/gateway72)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway72/`](../system/gateways/gateway72) and [`distributed/gateways/gateway72/`](../distributed/gateways/gateway72), on machine `entry`.

### [`gateway74`](../system/gateways/gateway74)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway74/`](../system/gateways/gateway74) and [`distributed/gateways/gateway74/`](../distributed/gateways/gateway74), on machine `entry`.

### [`gateway76`](../system/gateways/gateway76)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway76/`](../system/gateways/gateway76) and [`distributed/gateways/gateway76/`](../distributed/gateways/gateway76), on machine `entry`.

### [`gateway78`](../system/gateways/gateway78)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway78/`](../system/gateways/gateway78) and [`distributed/gateways/gateway78/`](../distributed/gateways/gateway78), on machine `entry`.

### [`gateway80`](../system/gateways/gateway80)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway80/`](../system/gateways/gateway80) and [`distributed/gateways/gateway80/`](../distributed/gateways/gateway80), on machine `entry`.

### [`gateway82`](../system/gateways/gateway82)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway82/`](../system/gateways/gateway82) and [`distributed/gateways/gateway82/`](../distributed/gateways/gateway82), on machine `entry`.

### [`gateway84`](../system/gateways/gateway84)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway84/`](../system/gateways/gateway84) and [`distributed/gateways/gateway84/`](../distributed/gateways/gateway84), on machine `entry`.

### [`gateway88`](../system/gateways/gateway88)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway88/`](../system/gateways/gateway88) and [`distributed/gateways/gateway88/`](../distributed/gateways/gateway88), on machine `entry`.

### [`gateway90`](../system/gateways/gateway90)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gateway90/`](../system/gateways/gateway90) and [`distributed/gateways/gateway90/`](../distributed/gateways/gateway90), on machine `entry`.

### [`gatewayconvenience`](../system/gateways/gatewayconvenience)

A Market Segment Gateway of CME Globex's iLink 3 order entry, made for each market segment's engine by the exchange's Gateways: it admits a client's New Order - Single and Order Cancel Request, writes each to its own segment's engine alone, and answers the client from that engine's events in Execution Reports. CME: "One iLink MSGW provides connectivity to a single market segment" (iLink Architecture). A new order for a contract its segment does not trade it answers itself with an Execution Report - Reject, 2047 Order contract is unknown (a JUDGEMENT: CME does not say what a segment gateway sends then; see CmeGlobex.Ipc.Transforms.xml). The Convenience Gateway the exchange declares beside them speaks it too, and reaches every segment's engine, writing each order to the engine of its contract's segment: "Convenience Gateway (CGW) - provides a connection to any CGW session, which manages routing for all order entry messages to all market segments" (iLink Architecture). A new order for a contract no segment trades it answers the same way.

Part: `Cme.Globex.FuturesAndOptions.Complete.Sbe.Gateway`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request
- `Cme.Globex.MatchingEngine.Ipc.v1.0`: order_accepted_message, order_canceled_message, order_eliminated_message, order_refused_message, trade_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message
- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

In [`system/gateways/gatewayconvenience/`](../system/gateways/gatewayconvenience) and [`distributed/gateways/gatewayconvenience/`](../distributed/gateways/gatewayconvenience), on machine `entry`.

## Boards

### [`board50`](../system/boards/50)

Market Segment 50's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/50/`](../system/boards/50) and [`distributed/boards/50/`](../distributed/boards/50), on machine `matching50`.

### [`board52`](../system/boards/52)

Market Segment 52's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/52/`](../system/boards/52) and [`distributed/boards/52/`](../distributed/boards/52), on machine `matching52`.

### [`board54`](../system/boards/54)

Market Segment 54's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/54/`](../system/boards/54) and [`distributed/boards/54/`](../distributed/boards/54), on machine `matching54`.

### [`board56`](../system/boards/56)

Market Segment 56's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/56/`](../system/boards/56) and [`distributed/boards/56/`](../distributed/boards/56), on machine `matching56`.

### [`board58`](../system/boards/58)

Market Segment 58's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/58/`](../system/boards/58) and [`distributed/boards/58/`](../distributed/boards/58), on machine `matching58`.

### [`board60`](../system/boards/60)

Market Segment 60's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/60/`](../system/boards/60) and [`distributed/boards/60/`](../distributed/boards/60), on machine `matching60`.

### [`board61`](../system/boards/61)

Market Segment 61's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/61/`](../system/boards/61) and [`distributed/boards/61/`](../distributed/boards/61), on machine `matching61`.

### [`board62`](../system/boards/62)

Market Segment 62's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/62/`](../system/boards/62) and [`distributed/boards/62/`](../distributed/boards/62), on machine `matching62`.

### [`board64`](../system/boards/64)

Market Segment 64's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/64/`](../system/boards/64) and [`distributed/boards/64/`](../distributed/boards/64), on machine `matching64`.

### [`board68`](../system/boards/68)

Market Segment 68's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/68/`](../system/boards/68) and [`distributed/boards/68/`](../distributed/boards/68), on machine `matching68`.

### [`board70`](../system/boards/70)

Market Segment 70's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/70/`](../system/boards/70) and [`distributed/boards/70/`](../distributed/boards/70), on machine `matching70`.

### [`board71`](../system/boards/71)

Market Segment 71's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/71/`](../system/boards/71) and [`distributed/boards/71/`](../distributed/boards/71), on machine `matching71`.

### [`board72`](../system/boards/72)

Market Segment 72's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/72/`](../system/boards/72) and [`distributed/boards/72/`](../distributed/boards/72), on machine `matching72`.

### [`board74`](../system/boards/74)

Market Segment 74's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/74/`](../system/boards/74) and [`distributed/boards/74/`](../distributed/boards/74), on machine `matching74`.

### [`board76`](../system/boards/76)

Market Segment 76's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/76/`](../system/boards/76) and [`distributed/boards/76/`](../distributed/boards/76), on machine `matching76`.

### [`board78`](../system/boards/78)

Market Segment 78's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/78/`](../system/boards/78) and [`distributed/boards/78/`](../distributed/boards/78), on machine `matching78`.

### [`board80`](../system/boards/80)

Market Segment 80's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/80/`](../system/boards/80) and [`distributed/boards/80/`](../distributed/boards/80), on machine `matching80`.

### [`board82`](../system/boards/82)

Market Segment 82's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/82/`](../system/boards/82) and [`distributed/boards/82/`](../distributed/boards/82), on machine `matching82`.

### [`board84`](../system/boards/84)

Market Segment 84's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/84/`](../system/boards/84) and [`distributed/boards/84/`](../distributed/boards/84), on machine `matching84`.

### [`board88`](../system/boards/88)

Market Segment 88's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/88/`](../system/boards/88) and [`distributed/boards/88/`](../distributed/boards/88), on machine `matching88`.

### [`board90`](../system/boards/90)

Market Segment 90's books: it matches what the gateway routes to it and emits what happened.

In [`system/boards/90/`](../system/boards/90) and [`distributed/boards/90/`](../distributed/boards/90), on machine `matching90`.

## Operations

### [`sequencer50`](../system/operations/sequencer50)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer50/`](../system/operations/sequencer50) and [`distributed/operations/sequencer50/`](../distributed/operations/sequencer50), on machine `matching50`.

### [`sequencer52`](../system/operations/sequencer52)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer52/`](../system/operations/sequencer52) and [`distributed/operations/sequencer52/`](../distributed/operations/sequencer52), on machine `matching52`.

### [`sequencer54`](../system/operations/sequencer54)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer54/`](../system/operations/sequencer54) and [`distributed/operations/sequencer54/`](../distributed/operations/sequencer54), on machine `matching54`.

### [`sequencer56`](../system/operations/sequencer56)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer56/`](../system/operations/sequencer56) and [`distributed/operations/sequencer56/`](../distributed/operations/sequencer56), on machine `matching56`.

### [`sequencer58`](../system/operations/sequencer58)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer58/`](../system/operations/sequencer58) and [`distributed/operations/sequencer58/`](../distributed/operations/sequencer58), on machine `matching58`.

### [`sequencer60`](../system/operations/sequencer60)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer60/`](../system/operations/sequencer60) and [`distributed/operations/sequencer60/`](../distributed/operations/sequencer60), on machine `matching60`.

### [`sequencer61`](../system/operations/sequencer61)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer61/`](../system/operations/sequencer61) and [`distributed/operations/sequencer61/`](../distributed/operations/sequencer61), on machine `matching61`.

### [`sequencer62`](../system/operations/sequencer62)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer62/`](../system/operations/sequencer62) and [`distributed/operations/sequencer62/`](../distributed/operations/sequencer62), on machine `matching62`.

### [`sequencer64`](../system/operations/sequencer64)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer64/`](../system/operations/sequencer64) and [`distributed/operations/sequencer64/`](../distributed/operations/sequencer64), on machine `matching64`.

### [`sequencer68`](../system/operations/sequencer68)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer68/`](../system/operations/sequencer68) and [`distributed/operations/sequencer68/`](../distributed/operations/sequencer68), on machine `matching68`.

### [`sequencer70`](../system/operations/sequencer70)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer70/`](../system/operations/sequencer70) and [`distributed/operations/sequencer70/`](../distributed/operations/sequencer70), on machine `matching70`.

### [`sequencer71`](../system/operations/sequencer71)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer71/`](../system/operations/sequencer71) and [`distributed/operations/sequencer71/`](../distributed/operations/sequencer71), on machine `matching71`.

### [`sequencer72`](../system/operations/sequencer72)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer72/`](../system/operations/sequencer72) and [`distributed/operations/sequencer72/`](../distributed/operations/sequencer72), on machine `matching72`.

### [`sequencer74`](../system/operations/sequencer74)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer74/`](../system/operations/sequencer74) and [`distributed/operations/sequencer74/`](../distributed/operations/sequencer74), on machine `matching74`.

### [`sequencer76`](../system/operations/sequencer76)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer76/`](../system/operations/sequencer76) and [`distributed/operations/sequencer76/`](../distributed/operations/sequencer76), on machine `matching76`.

### [`sequencer78`](../system/operations/sequencer78)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer78/`](../system/operations/sequencer78) and [`distributed/operations/sequencer78/`](../distributed/operations/sequencer78), on machine `matching78`.

### [`sequencer80`](../system/operations/sequencer80)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer80/`](../system/operations/sequencer80) and [`distributed/operations/sequencer80/`](../distributed/operations/sequencer80), on machine `matching80`.

### [`sequencer82`](../system/operations/sequencer82)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer82/`](../system/operations/sequencer82) and [`distributed/operations/sequencer82/`](../distributed/operations/sequencer82), on machine `matching82`.

### [`sequencer84`](../system/operations/sequencer84)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer84/`](../system/operations/sequencer84) and [`distributed/operations/sequencer84/`](../distributed/operations/sequencer84), on machine `matching84`.

### [`sequencer88`](../system/operations/sequencer88)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer88/`](../system/operations/sequencer88) and [`distributed/operations/sequencer88/`](../distributed/operations/sequencer88), on machine `matching88`.

### [`sequencer90`](../system/operations/sequencer90)

The sequencer in front of each market segment's matching engine, one made for every engine: everything bound for that engine - its gateway's orders and cancels, and the trading day's requests where the version runs a day - put in one order, each message stamped with its place in that order and the time it was put there, and handed on. That CME runs one for each engine is the user's statement; CME's documents held do not describe it.

Part: `Cme.Globex.FuturesAndOptions.Complete.Inbound.Sequencer`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

Writes:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: new_order_message, cancel_order_message, phase_request_message, indicative_opening_request_message

In [`system/operations/sequencer90/`](../system/operations/sequencer90) and [`distributed/operations/sequencer90/`](../distributed/operations/sequencer90), on machine `matching90`.

### [`scheduler`](../system/operations/scheduler)

The trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at.

In [`system/operations/scheduler/`](../system/operations/scheduler) and [`distributed/operations/scheduler/`](../distributed/operations/scheduler), on machine `scheduler`.

### [`equity`](../system/operations/equity)

CME Globex MDP 3.0 channel 310's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.Equity.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/equity/`](../system/operations/equity) and [`distributed/operations/equity/`](../distributed/operations/equity), on machine `data`.

### [`equityoptions`](../system/operations/equityoptions)

CME Globex MDP 3.0 channel 311's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.EquityOptions.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/equityoptions/`](../system/operations/equityoptions) and [`distributed/operations/equityoptions/`](../distributed/operations/equityoptions), on machine `data`.

### [`rates`](../system/operations/rates)

CME Globex MDP 3.0 channel 312's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.Rates.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future, md_instrument_definition_spread

In [`system/operations/rates/`](../system/operations/rates) and [`distributed/operations/rates/`](../distributed/operations/rates), on machine `data`.

### [`rateoptions`](../system/operations/rateoptions)

CME Globex MDP 3.0 channel 313's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.RateOptions.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/rateoptions/`](../system/operations/rateoptions) and [`distributed/operations/rateoptions/`](../distributed/operations/rateoptions), on machine `data`.

### [`fxfutures`](../system/operations/fxfutures)

CME Globex MDP 3.0 channel 314's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.FxFutures.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future, md_instrument_definition_spread

In [`system/operations/fxfutures/`](../system/operations/fxfutures) and [`distributed/operations/fxfutures/`](../distributed/operations/fxfutures), on machine `data`.

### [`commodityfutures`](../system/operations/commodityfutures)

CME Globex MDP 3.0 channel 316's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.CommodityFutures.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/commodityfutures/`](../system/operations/commodityfutures) and [`distributed/operations/commodityfutures/`](../distributed/operations/commodityfutures), on machine `data`.

### [`equityfutures318`](../system/operations/equityfutures318)

CME Globex MDP 3.0 channel 318's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.EquityFutures318.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/equityfutures318/`](../system/operations/equityfutures318) and [`distributed/operations/equityfutures318/`](../distributed/operations/equityfutures318), on machine `data`.

### [`equityoptions319`](../system/operations/equityoptions319)

CME Globex MDP 3.0 channel 319's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.EquityOptions319.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/equityoptions319/`](../system/operations/equityoptions319) and [`distributed/operations/equityoptions319/`](../distributed/operations/equityoptions319), on machine `data`.

### [`fxoptions`](../system/operations/fxoptions)

CME Globex MDP 3.0 channel 321's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.FxOptions.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/fxoptions/`](../system/operations/fxoptions) and [`distributed/operations/fxoptions/`](../distributed/operations/fxoptions), on machine `data`.

### [`channel324`](../system/operations/channel324)

CME Globex MDP 3.0 channel 324's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.Channel324.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/channel324/`](../system/operations/channel324) and [`distributed/operations/channel324/`](../distributed/operations/channel324), on machine `data`.

### [`eventbasedcontracts`](../system/operations/eventbasedcontracts)

CME Globex MDP 3.0 channel 329's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.EventBasedContracts.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/eventbasedcontracts/`](../system/operations/eventbasedcontracts) and [`distributed/operations/eventbasedcontracts/`](../distributed/operations/eventbasedcontracts), on machine `data`.

### [`eventcontractsii`](../system/operations/eventcontractsii)

CME Globex MDP 3.0 channel 333's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.EventContractsIi.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future, md_instrument_definition_option

In [`system/operations/eventcontractsii/`](../system/operations/eventcontractsii) and [`distributed/operations/eventcontractsii/`](../distributed/operations/eventcontractsii), on machine `data`.

### [`cbotcommodityfutures`](../system/operations/cbotcommodityfutures)

CME Globex MDP 3.0 channel 340's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.CbotCommodityFutures.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/cbotcommodityfutures/`](../system/operations/cbotcommodityfutures) and [`distributed/operations/cbotcommodityfutures/`](../distributed/operations/cbotcommodityfutures), on machine `data`.

### [`cbotcommodityoptions`](../system/operations/cbotcommodityoptions)

CME Globex MDP 3.0 channel 341's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.CbotCommodityOptions.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/cbotcommodityoptions/`](../system/operations/cbotcommodityoptions) and [`distributed/operations/cbotcommodityoptions/`](../distributed/operations/cbotcommodityoptions), on machine `data`.

### [`cbotinterestratefutures`](../system/operations/cbotinterestratefutures)

CME Globex MDP 3.0 channel 344's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.CbotInterestRateFutures.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/cbotinterestratefutures/`](../system/operations/cbotinterestratefutures) and [`distributed/operations/cbotinterestratefutures/`](../distributed/operations/cbotinterestratefutures), on machine `data`.

### [`cbotinterestrateoptions`](../system/operations/cbotinterestrateoptions)

CME Globex MDP 3.0 channel 345's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.CbotInterestRateOptions.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/cbotinterestrateoptions/`](../system/operations/cbotinterestrateoptions) and [`distributed/operations/cbotinterestrateoptions/`](../distributed/operations/cbotinterestrateoptions), on machine `data`.

### [`cbotinterestratefuturesii`](../system/operations/cbotinterestratefuturesii)

CME Globex MDP 3.0 channel 348's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.CbotInterestRateFuturesIi.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/cbotinterestratefuturesii/`](../system/operations/cbotinterestratefuturesii) and [`distributed/operations/cbotinterestratefuturesii/`](../distributed/operations/cbotinterestratefuturesii), on machine `data`.

### [`channel352`](../system/operations/channel352)

CME Globex MDP 3.0 channel 352's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.Channel352.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/channel352/`](../system/operations/channel352) and [`distributed/operations/channel352/`](../distributed/operations/channel352), on machine `data`.

### [`channel353`](../system/operations/channel353)

CME Globex MDP 3.0 channel 353's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.Channel353.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/channel353/`](../system/operations/channel353) and [`distributed/operations/channel353/`](../distributed/operations/channel353), on machine `data`.

### [`comexoptions`](../system/operations/comexoptions)

CME Globex MDP 3.0 channel 361's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.ComexOptions.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/comexoptions/`](../system/operations/comexoptions) and [`distributed/operations/comexoptions/`](../distributed/operations/comexoptions), on machine `data`.

### [`nymexcrudeandcruderefinedfutures`](../system/operations/nymexcrudeandcruderefinedfutures)

CME Globex MDP 3.0 channel 382's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.NymexCrudeAndCrudeRefinedFutures.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/nymexcrudeandcruderefinedfutures/`](../system/operations/nymexcrudeandcruderefinedfutures) and [`distributed/operations/nymexcrudeandcruderefinedfutures/`](../distributed/operations/nymexcrudeandcruderefinedfutures), on machine `data`.

### [`nymexcrudeandcruderefinedoptions`](../system/operations/nymexcrudeandcruderefinedoptions)

CME Globex MDP 3.0 channel 383's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.NymexCrudeAndCrudeRefinedOptions.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/nymexcrudeandcruderefinedoptions/`](../system/operations/nymexcrudeandcruderefinedoptions) and [`distributed/operations/nymexcrudeandcruderefinedoptions/`](../distributed/operations/nymexcrudeandcruderefinedoptions), on machine `data`.

### [`nymexnatgasandothernoncrudeenergyfutures`](../system/operations/nymexnatgasandothernoncrudeenergyfutures)

CME Globex MDP 3.0 channel 386's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.NymexNatGasAndOtherNonCrudeEnergyFutures.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/nymexnatgasandothernoncrudeenergyfutures/`](../system/operations/nymexnatgasandothernoncrudeenergyfutures) and [`distributed/operations/nymexnatgasandothernoncrudeenergyfutures/`](../distributed/operations/nymexnatgasandothernoncrudeenergyfutures), on machine `data`.

### [`bmdfutures`](../system/operations/bmdfutures)

CME Globex MDP 3.0 channel 430's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.BmdFutures.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/bmdfutures/`](../system/operations/bmdfutures) and [`distributed/operations/bmdfutures/`](../distributed/operations/bmdfutures), on machine `data`.

### [`equityoptions323`](../system/operations/equityoptions323)

CME Globex MDP 3.0 channel 323's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.EquityOptions323.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_option

In [`system/operations/equityoptions323/`](../system/operations/equityoptions323) and [`distributed/operations/equityoptions323/`](../distributed/operations/equityoptions323), on machine `data`.

### [`cbotequityindexfutures`](../system/operations/cbotequityindexfutures)

CME Globex MDP 3.0 channel 342's incremental feed, published by CME's own MDP 3.0 emitter rather than by transforms: each instrument's book by price (its top ten levels) and by order, its trades, electronic volume and session statistics, written as incremental refreshes as each of the engine's events leaves the book, in the order the publication chart Cme.Globex.Mdp3 gives, the event's last message marked End Of Event; and the channel's instrument definitions at startup. Its Instrument Replay and its Snapshot loops are recovery services of their own, as CME's connectivity model publishes each as a line of its own.

Part: `Cme.Globex.FuturesAndOptions.Complete.CbotEquityIndexFutures.Feed`

Reads:

- `Cme.Globex.MatchingEngine.Ipc.v1.0`: trade_message, order_rested_message, order_canceled_message

Writes:

- `Cme.Globex.Mdp3.Sbe.v1.13`: md_incremental_refresh_trade_summary, md_incremental_refresh_volume, md_incremental_refresh_book, md_incremental_refresh_order_book, md_incremental_refresh_session_statistics, md_instrument_definition_future

In [`system/operations/cbotequityindexfutures/`](../system/operations/cbotequityindexfutures) and [`distributed/operations/cbotequityindexfutures/`](../distributed/operations/cbotequityindexfutures), on machine `data`.

### [`rings`](../system/operations/rings)

Makes the links in shared memory, and removes them: run by `launch.sh`, not by hand.

## Participants

### [`makerbasic50`](../system/participants/makerbasic50)

The trader MakerBasic50, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading SR3Z6 C9600, logged in as M50.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic50/`](../system/participants/makerbasic50) and [`distributed/participants/makerbasic50/`](../distributed/participants/makerbasic50), on machine `participants`.

### [`takerbasic50`](../system/participants/takerbasic50)

The trader TakerBasic50, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading SR3Z6 C9600, logged in as T50.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic50/`](../system/participants/takerbasic50) and [`distributed/participants/takerbasic50/`](../distributed/participants/takerbasic50), on machine `participants`.

### [`makerbasic52`](../system/participants/makerbasic52)

The trader MakerBasic52, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading GBUZ6 C13000, logged in as M52.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic52/`](../system/participants/makerbasic52) and [`distributed/participants/makerbasic52/`](../distributed/participants/makerbasic52), on machine `participants`.

### [`takerbasic52`](../system/participants/takerbasic52)

The trader TakerBasic52, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading GBUZ6 C13000, logged in as T52.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic52/`](../system/participants/takerbasic52) and [`distributed/participants/takerbasic52/`](../distributed/participants/takerbasic52), on machine `participants`.

### [`makerbasic54`](../system/participants/makerbasic54)

The trader MakerBasic54, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading ESZ6 C7600, logged in as M54.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic54/`](../system/participants/makerbasic54) and [`distributed/participants/makerbasic54/`](../distributed/participants/makerbasic54), on machine `participants`.

### [`takerbasic54`](../system/participants/takerbasic54)

The trader TakerBasic54, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading ESZ6 C7600, logged in as T54.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic54/`](../system/participants/takerbasic54) and [`distributed/participants/takerbasic54/`](../distributed/participants/takerbasic54), on machine `participants`.

### [`makerbasic56`](../system/participants/makerbasic56)

The trader MakerBasic56, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading LOZ6 C10950, logged in as M56.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic56/`](../system/participants/makerbasic56) and [`distributed/participants/makerbasic56/`](../distributed/participants/makerbasic56), on machine `participants`.

### [`takerbasic56`](../system/participants/takerbasic56)

The trader TakerBasic56, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading LOZ6 C10950, logged in as T56.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic56/`](../system/participants/takerbasic56) and [`distributed/participants/takerbasic56/`](../distributed/participants/takerbasic56), on machine `participants`.

### [`makerbasic58`](../system/participants/makerbasic58)

The trader MakerBasic58, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading OTNZ6 C1077, logged in as M58.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic58/`](../system/participants/makerbasic58) and [`distributed/participants/makerbasic58/`](../distributed/participants/makerbasic58), on machine `participants`.

### [`takerbasic58`](../system/participants/takerbasic58)

The trader TakerBasic58, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading OTNZ6 C1077, logged in as T58.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic58/`](../system/participants/takerbasic58) and [`distributed/participants/takerbasic58/`](../distributed/participants/takerbasic58), on machine `participants`.

### [`makerbasic60`](../system/participants/makerbasic60)

The trader MakerBasic60, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading OZLZ6 C6600, logged in as M60.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic60/`](../system/participants/makerbasic60) and [`distributed/participants/makerbasic60/`](../distributed/participants/makerbasic60), on machine `participants`.

### [`takerbasic60`](../system/participants/takerbasic60)

The trader TakerBasic60, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading OZLZ6 C6600, logged in as T60.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic60/`](../system/participants/takerbasic60) and [`distributed/participants/takerbasic60/`](../distributed/participants/takerbasic60), on machine `participants`.

### [`makerbasic62`](../system/participants/makerbasic62)

The trader MakerBasic62, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading SCVX0Z6, logged in as M62.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic62/`](../system/participants/makerbasic62) and [`distributed/participants/makerbasic62/`](../distributed/participants/makerbasic62), on machine `participants`.

### [`takerbasic62`](../system/participants/takerbasic62)

The trader TakerBasic62, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading SCVX0Z6, logged in as T62.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic62/`](../system/participants/takerbasic62) and [`distributed/participants/takerbasic62/`](../distributed/participants/takerbasic62), on machine `participants`.

### [`makerbasic64`](../system/participants/makerbasic64)

The trader MakerBasic64, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading ESZ6, logged in as M64.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic64/`](../system/participants/makerbasic64) and [`distributed/participants/makerbasic64/`](../distributed/participants/makerbasic64), on machine `participants`.

### [`takerbasic64`](../system/participants/takerbasic64)

The trader TakerBasic64, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading ESZ6, logged in as T64.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic64/`](../system/participants/takerbasic64) and [`distributed/participants/takerbasic64/`](../distributed/participants/takerbasic64), on machine `participants`.

### [`makerbasic68`](../system/participants/makerbasic68)

The trader MakerBasic68, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading NQZ6, logged in as M68.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic68/`](../system/participants/makerbasic68) and [`distributed/participants/makerbasic68/`](../distributed/participants/makerbasic68), on machine `participants`.

### [`takerbasic68`](../system/participants/takerbasic68)

The trader TakerBasic68, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading NQZ6, logged in as T68.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic68/`](../system/participants/takerbasic68) and [`distributed/participants/takerbasic68/`](../distributed/participants/takerbasic68), on machine `participants`.

### [`makerbasic70`](../system/participants/makerbasic70)

The trader MakerBasic70, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading CBZ6, logged in as M70.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic70/`](../system/participants/makerbasic70) and [`distributed/participants/makerbasic70/`](../distributed/participants/makerbasic70), on machine `participants`.

### [`takerbasic70`](../system/participants/takerbasic70)

The trader TakerBasic70, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading CBZ6, logged in as T70.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic70/`](../system/participants/takerbasic70) and [`distributed/participants/takerbasic70/`](../distributed/participants/takerbasic70), on machine `participants`.

### [`makerbasic72`](../system/participants/makerbasic72)

The trader MakerBasic72, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading SMEZ6 C7260, logged in as M72.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic72/`](../system/participants/makerbasic72) and [`distributed/participants/makerbasic72/`](../distributed/participants/makerbasic72), on machine `participants`.

### [`takerbasic72`](../system/participants/takerbasic72)

The trader TakerBasic72, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading SMEZ6 C7260, logged in as T72.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic72/`](../system/participants/takerbasic72) and [`distributed/participants/takerbasic72/`](../distributed/participants/takerbasic72), on machine `participants`.

### [`makerbasic74`](../system/participants/makerbasic74)

The trader MakerBasic74, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading 1OZZ6, logged in as M74.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic74/`](../system/participants/makerbasic74) and [`distributed/participants/makerbasic74/`](../distributed/participants/makerbasic74), on machine `participants`.

### [`takerbasic74`](../system/participants/takerbasic74)

The trader TakerBasic74, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading 1OZZ6, logged in as T74.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic74/`](../system/participants/takerbasic74) and [`distributed/participants/takerbasic74/`](../distributed/participants/takerbasic74), on machine `participants`.

### [`makerbasic76`](../system/participants/makerbasic76)

The trader MakerBasic76, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading SOZ6 C7325, logged in as M76.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic76/`](../system/participants/makerbasic76) and [`distributed/participants/makerbasic76/`](../distributed/participants/makerbasic76), on machine `participants`.

### [`takerbasic76`](../system/participants/takerbasic76)

The trader TakerBasic76, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading SOZ6 C7325, logged in as T76.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic76/`](../system/participants/takerbasic76) and [`distributed/participants/takerbasic76/`](../distributed/participants/takerbasic76), on machine `participants`.

### [`makerbasic78`](../system/participants/makerbasic78)

The trader MakerBasic78, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading HZ5Z601, logged in as M78.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic78/`](../system/participants/makerbasic78) and [`distributed/participants/makerbasic78/`](../distributed/participants/makerbasic78), on machine `participants`.

### [`takerbasic78`](../system/participants/takerbasic78)

The trader TakerBasic78, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading HZ5Z601, logged in as T78.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic78/`](../system/participants/takerbasic78) and [`distributed/participants/takerbasic78/`](../distributed/participants/takerbasic78), on machine `participants`.

### [`makerbasic80`](../system/participants/makerbasic80)

The trader MakerBasic80, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading CLZ6, logged in as M80.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic80/`](../system/participants/makerbasic80) and [`distributed/participants/makerbasic80/`](../distributed/participants/makerbasic80), on machine `participants`.

### [`takerbasic80`](../system/participants/takerbasic80)

The trader TakerBasic80, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading CLZ6, logged in as T80.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic80/`](../system/participants/takerbasic80) and [`distributed/participants/takerbasic80/`](../distributed/participants/takerbasic80), on machine `participants`.

### [`makerbasic82`](../system/participants/makerbasic82)

The trader MakerBasic82, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading SR3Z6, logged in as M82.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic82/`](../system/participants/makerbasic82) and [`distributed/participants/makerbasic82/`](../distributed/participants/makerbasic82), on machine `participants`.

### [`takerbasic82`](../system/participants/takerbasic82)

The trader TakerBasic82, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading SR3Z6, logged in as T82.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic82/`](../system/participants/takerbasic82) and [`distributed/participants/takerbasic82/`](../distributed/participants/takerbasic82), on machine `participants`.

### [`makerbasic84`](../system/participants/makerbasic84)

The trader MakerBasic84, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading MGEZ6, logged in as M84.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic84/`](../system/participants/makerbasic84) and [`distributed/participants/makerbasic84/`](../distributed/participants/makerbasic84), on machine `participants`.

### [`takerbasic84`](../system/participants/takerbasic84)

The trader TakerBasic84, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading MGEZ6, logged in as T84.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic84/`](../system/participants/takerbasic84) and [`distributed/participants/takerbasic84/`](../distributed/participants/takerbasic84), on machine `participants`.

### [`makerbasic88`](../system/participants/makerbasic88)

The trader MakerBasic88, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading 6SH7-6SZ6, logged in as M88.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic88/`](../system/participants/makerbasic88) and [`distributed/participants/makerbasic88/`](../distributed/participants/makerbasic88), on machine `participants`.

### [`takerbasic88`](../system/participants/takerbasic88)

The trader TakerBasic88, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading 6SH7-6SZ6, logged in as T88.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic88/`](../system/participants/takerbasic88) and [`distributed/participants/takerbasic88/`](../distributed/participants/takerbasic88), on machine `participants`.

### [`makerbasic90`](../system/participants/makerbasic90)

The trader MakerBasic90, a makerbasic trading through the venue's own order entry.

Strategy MakerBasic, trading 0EOZ6, logged in as M90.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/makerbasic90/`](../system/participants/makerbasic90) and [`distributed/participants/makerbasic90/`](../distributed/participants/makerbasic90), on machine `participants`.

### [`takerbasic90`](../system/participants/takerbasic90)

The trader TakerBasic90, a takerbasic trading through the venue's own order entry.

Strategy TakerBasic, trading 0EOZ6, logged in as T90.

Part: `Cme.Globex.FuturesAndOptions.Complete.Participants`

Reads:

- `Cme.Globex.iLink3.Sbe.v8.9`: execution_report_new, execution_report_cancel, execution_report_elimination, execution_report_reject, execution_report_trade_outright

Writes:

- `Cme.Globex.iLink3.Sbe.v8.9`: new_order_single, order_cancel_request

In [`system/participants/takerbasic90/`](../system/participants/takerbasic90) and [`distributed/participants/takerbasic90/`](../distributed/participants/takerbasic90), on machine `participants`.
