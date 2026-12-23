#!/usr/bin/env bash
# Halt, or lift a halt in, the Nse Futures and Options Production venue, as its supervisor:
#   market_state.sh halt <symbol> <reason> [host] [port]
#   market_state.sh halt-orderbook <orderbook> <reason> [host] [port]
#   market_state.sh lift <halt> <reason> [host] [port]
# halts a security - every orderbook declaring its symbol - or one orderbook by its number, or lifts
# the halt a decision made, by the Halt Id it was answered with. The venue's trading day decides it
# and tells every board. <reason> is a code of the protocol's:
#   U  "suspension of trading in the underlying securities" (F&O Segment Regulations 3.1.9 (a))
#   I  "for protection of the interests of the investors" (3.1.9 (b))
#   O  "for the purpose of maintaining a fair and orderly market" (3.1.9 (c))
#   -  No reason stated: the grounds are "inter alia", and a revocation states none
# The venue's market operations reads its supervisor on the port [supervisor] port of simulator.ini
# gives, none where 0; [port] is that one unless named, and [host] this machine. It sends a Market
# State as NseIndia.NseFo.Supervisor.Ipc.v2026 frames it - a two-byte little-endian length, the type
# 'H', then its fields in the protocol's order - and prints the answer: decided, naming the
# halt, or refused and why. It fails unless the request was decided.
set -euo pipefail
usage="usage: market_state.sh <halt|halt-orderbook|lift> <symbol|orderbook|halt> <reason> [host] [port]"
asked="${1:?$usage}"
named="${2:?$usage}"
said="${3:?$usage}"
host="${4:-127.0.0.1}"
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
port="${5:-$(awk -F'=' '/^\[supervisor\]/ { inside = 1; next } /^\[/ { inside = 0 } inside && $1 ~ /^ *port *$/ { gsub(/ /, "", $2); print $2 }' "$here/simulator.ini" 2>/dev/null || true)}"
if [ -z "$port" ] || [ "$port" = 0 ]; then
    echo "no supervisor port: set [supervisor] port in simulator.ini, or name one" >&2
    exit 1
fi
symbol=""
orderbook=0
halt=0
case "$asked" in
    halt)
        action=72; scope=83; symbol="$named"
        if [ ${#symbol} -gt 16 ]; then echo "$usage: <symbol> at most 16 characters" >&2; exit 2; fi ;;
    halt-orderbook)
        action=72; scope=79; orderbook="$named"
        if ! [[ "$orderbook" =~ ^[0-9]{1,9}$ ]]; then echo "$usage: <orderbook> a number" >&2; exit 2; fi ;;
    lift)
        action=76; scope=83; halt="$named"
        if ! [[ "$halt" =~ ^[0-9]{1,18}$ ]]; then echo "$usage: <halt> a number" >&2; exit 2; fi ;;
    *) echo "$usage" >&2; exit 2 ;;
esac
case "$said" in
    'U') reason=85 ;;
    'I') reason=73 ;;
    'O') reason=79 ;;
    '-') reason=45 ;;
    *) echo "$usage: <reason> one of the codes above" >&2; exit 2 ;;
esac
# n bytes of a number, little-endian, as printf %b reads them
bytes() { local out="" at; for ((at = 0; at < $2; at++)); do out+=$(printf '\\x%02x' $(( ($1 >> (8 * at)) & 255 ))); done; printf '%s' "$out"; }
exec 3<>"/dev/tcp/$host/$port"
printf '%b' "$(bytes 32 2)$(bytes 72 1)$(bytes "$action" 1)$(bytes "$scope" 1)$(printf '%-16s' "$symbol")$(bytes "$orderbook" 4)$(bytes "$halt" 8)$(bytes "$reason" 1)" >&3
# the answer, framed alike: Decided ('D') naming the halt, or Refused ('R') and why
read -r -a answer <<< "$(timeout 5 dd bs=64 count=1 status=none <&3 | od -An -tu1 -v | tr -s ' \n' ' ' || true)"
exec 3>&-
case "${answer[2]:-}" in
    68)
        decided=0
        for ((at = 8 - 1; at >= 0; at--)); do decided=$(( decided * 256 + ${answer[3 + at]:-0} )); done
        echo "decided: $asked $named, halt $decided"; exit 0 ;;
    82)
        why="no reason given"
        case "${answer[11]:-}" in
        85) why="The message's type is no request market operations takes" ;;
        82) why="The reason is none the venue breaks a match for" ;;
        77) why="The message's length is not its type's" ;;
        83) why="A Market State names a contract the venue lists none of" ;;
        72) why="A revocation names a suspension the trading day holds none of open" ;;
        esac
        echo "refused: $why"; exit 1 ;;
    *) echo "no answer"; exit 1 ;;
esac