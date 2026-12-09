#!/usr/bin/env bash
# Say a trading action of a security the Investors Exchange Equities Production venue trades and another market lists, as an
# operator of that listing market:
#   halt.sh <symbol> <indicator> [reason] [host] [port]
# The listing market reads its operator on the port [listing] port of simulator.ini gives, none where 0;
# [port] is that one unless named, and [host] this machine. It sends one packet of
# Nasdaq.Uqdf.Output.Utp.v4.1.a, Cross Sro Trading Action Message - 81 bytes, as the model lays them out - and prints
# what it sent. The SIP's protocol answers nothing: the listing market prints what the venue made of
# it, and the venue's feeds tell its trading status. The venue takes the indicators
#   H  Halt, for the reason NA
#   P  Halt, for the reason NA
#   T  Resume
# and refuses any other by name.
set -euo pipefail
usage="usage: halt.sh <symbol> <indicator> [reason] [host] [port]"
symbol="${1:?$usage}"
indicator="${2:?$usage}"
reason="${3:-}"
host="${4:-127.0.0.1}"
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
port="${5:-$(awk -F'=' '/^\[listing\]/ { inside = 1; next } /^\[/ { inside = 0 } inside && $1 ~ /^ *port *$/ { gsub(/ /, "", $2); print $2 }' "$here/simulator.ini" 2>/dev/null || true)}"
if [ -z "$port" ] || [ "$port" = 0 ]; then
    echo "no listing port: set [listing] port in simulator.ini, or name one" >&2
    exit 1
fi
if [ "${#indicator}" -ne 1 ]; then
    echo "$usage: <indicator> one character" >&2
    exit 2
fi
now="$(date +%s%N)"
# n bytes of a number, most significant first or last, as printf %b reads them
big() { local out="" at; for ((at = $2 - 1; at >= 0; at--)); do out+=$(printf '\\x%02x' $(( ($1 >> (8 * at)) & 255 ))); done; printf '%s' "$out"; }
little() { local out="" at; for ((at = 0; at < $2; at++)); do out+=$(printf '\\x%02x' $(( ($1 >> (8 * at)) & 255 ))); done; printf '%s' "$out"; }
# a text of n bytes, cut or filled with spaces or with nulls
text() { local out="" at; for ((at = 0; at < $2; at++)); do if (( at < ${#1} )); then out+=$(printf '\\x%02x' "'${1:at:1}"); else out+="$3"; fi; done; printf '%s' "$out"; }
spaced() { text "$1" "$2" '\x20'; }
nulled() { text "$1" "$2" '\x00'; }
packet=""
packet+="$(nulled '' 10)"   # Session
packet+="$(big 1 8)"   # Sequence Number
packet+="$(big 1 2)"   # Message Count
packet+="$(big 59 2)"   # Message Length
packet+="$(spaced '1' 1)"   # Version
packet+="$(spaced 'A' 1)"   # Message Category
packet+="$(spaced 'H' 1)"   # Administrative Message Type
packet+="$(spaced 'Q' 1)"   # Market Center Originator
packet+="$(spaced '' 1)"   # Sub Market Center Id
packet+="$(big "$now" 8)"   # Sip Timestamp
packet+="$(big 0 8)"   # Timestamp 1
packet+="$(big 0 8)"   # Participant Token
packet+="$(spaced "$symbol" 11)"   # Symbol Long
packet+="$(spaced "$indicator" 1)"   # Trading Action State Indicator
packet+="$(big 0 4)"   # Trading Action Sequence Number
packet+="$(big "$now" 8)"   # Action Time
packet+="$(spaced "$reason" 6)"   # Reason For The Trading Action
exec 3<>"/dev/tcp/$host/$port"
printf '%b' "$packet" >&3
exec 3>&-
echo "said $indicator $symbol${reason:+ ($reason)}"