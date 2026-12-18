# Investors Exchange Equities Production Instruments

## The Instruments File

The instrument store reads the venue's instruments file as it starts, from the path the settings name
(`[instruments] file` in simulator.ini, relative to the simulator's directory: `../../instruments/...`), and
lists the instruments the settings select, in the file's order. Each instrument is an `[[instrument]]` table:

| Field | What it states |
| --- | --- |
| `Symbol` | The instrument's symbol. Required. |
| `Board` | The board it is listed on (see [boards](boards.md)); none on a venue's unnamed board. |
| `Locate` | Its orderbook number, which every message names it by. Required. |
| `Reference` | Its reference price, in whole units of its price decimals. |
| `Decimals` | The decimals its prices are written with. |
| `Group` | The group it is in. |
| `Suspended` | Whether it starts the day suspended. |
| any other | A fact of its listing, by the name the store reads it by (its tick table, lot, limits, dates). |

A fact the file does not state is none; where the venue's Instrument Message holds that fact and cannot leave
it unstated, the store refuses the instrument, by name, as it starts.

## Changing an Instrument

The store reads the file each time the simulator starts, and refuses an instrument the settings select that the
file does not list, or that the engine keeps no book of. Adding or removing an instrument is not yet taken from
the file alone: the engine, the gateways and the traders are generated for the instruments the simulator ships
with, so the simulator is generated again for a new one.

## Shipped Instruments

The entries the simulator ships with, by board:

### IexListed

| Symbol | Orderbook | Group | Tick table | Lot | Price decimals | Reference | Listed |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ZEXIT | 0 | - | - | - | 4 | 100000 | - |
| ZIEXT | 0 | - | - | - | 4 | 10000 | - |
| ZXIET | 0 | - | - | - | 4 | 1000000 | - |

### NonIexListed

| Symbol | Orderbook | Group | Tick table | Lot | Price decimals | Reference | Listed |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ZJZZT | 0 | - | - | - | - | 0 | - |
