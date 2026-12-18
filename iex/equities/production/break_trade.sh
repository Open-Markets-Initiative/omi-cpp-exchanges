#!/usr/bin/env bash
# Break a match the Investors Exchange Equities Production venue made, as its supervisor:
#   break_trade.sh <match> <reason> [host] [port]
# <match> is the match's number as the venue told its fills, and <reason> one of
#   R  A Member asked for the review (Rule 11.270(b))
#   M  An Officer acting on his or her own motion (Rule 11.270(f))
#   B  Executed outside the LULD Plan Price Bands (Rule 11.270(g))
#   H  Executed after a regulatory halt, suspension or pause it should not have (Rule 11.270(i))
# The venue's market operations reads its supervisor on the port [supervisor] port of simulator.ini
# gives, none where 0; [port] is that one unless named, and [host] this machine. It sends a Break
# Trade as Iex.IexEquities.Supervisor.Ipc.v2026 frames it - a two-byte little-endian length,
# the type 'B', the match's number in eight bytes little-endian, the reason - and prints the
# answer: asked, or refused and why. It fails unless the break was asked. The engine refuses a
# number it gave no match, or one already broken, and says nothing of it.
set -euo pipefail
usage="usage: break_trade.sh <match> <reason> [host] [port]"
match="${1:?$usage}"
reason="${2:?$usage}"
host="${3:-127.0.0.1}"
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
port="${4:-$(awk -F'=' '/^\[supervisor\]/ { inside = 1; next } /^\[/ { inside = 0 } inside && $1 ~ /^ *port *$/ { gsub(/ /, "", $2); print $2 }' "$here/simulator.ini" 2>/dev/null || true)}"
if [ -z "$port" ] || [ "$port" = 0 ]; then
    echo "no supervisor port: set [supervisor] port in simulator.ini, or name one" >&2
    exit 1
fi
# a match's number is what bash counts in: below 2^63
if ! [[ "$match" =~ ^[0-9]{1,18}$ ]] || [ "${#reason}" -ne 1 ]; then
    echo "$usage: <match> a number, <reason> one character" >&2
    exit 2
fi
# n bytes of a number, little-endian, as printf %b reads them
bytes() { local out="" at; for ((at = 0; at < $2; at++)); do out+=$(printf '\\x%02x' $(( ($1 >> (8 * at)) & 255 ))); done; printf '%s' "$out"; }
exec 3<>"/dev/tcp/$host/$port"
printf '%b' "$(bytes 10 2)$(bytes 66 1)$(bytes "$match" 8)$reason" >&3
# the answer, framed alike: Asked ('A') naming the match, or Refused ('R') naming it and why
read -r -a answer <<< "$(timeout 5 dd bs=64 count=1 status=none <&3 | od -An -tu1 -v | tr -s ' \n' ' ' || true)"
exec 3>&-
case "${answer[2]:-}" in
    65) echo "asked $match"; exit 0 ;;
    82)
        why="no reason given"
        case "${answer[11]:-}" in
        85) why="The message's type is no request market operations takes" ;;
        82) why="The reason is none the venue breaks a match for" ;;
        77) why="The message's length is not its type's" ;;
        67) why="The change named is none the venue's schedule makes, or its Ipc codes none of" ;;
        esac
        echo "refused: $why"; exit 1 ;;
    *) echo "no answer"; exit 1 ;;
esac