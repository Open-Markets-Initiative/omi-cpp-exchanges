#!/usr/bin/env bash
# Adjust the Nasdaq Stock Market Production venue's schedule, as its supervisor:
#   adjust_schedule.sh <change> <seconds|suspend> <symbol|all> [host] [port]
# moves a change of the day not yet made to <seconds> after the day starts, or holds it, not made
# until it is adjusted again, where it says suspend (IEX Rule 11.350(h): the Exchange "may adjust
# the timing of or suspend the auctions"). <change> is named as [schedule] of simulator.ini names it:
#   preopen
#   halt-zxzzt
#   openinglockin
#   openinglockout
#   openinglate
#   open
#   postpone-zxzzt
#   halt-zwzzt
#   resume-zwzzt
#   quote-zxzzt
#   resume-zxzzt
#   halt
#   quote
#   resume
#   preclose
#   closinglockout
#   closingfreeze
#   close
#   extendedtradingcloseend
#   end
# <symbol> names the security whose change it moves, all the change made in every security's day.
# The venue's market operations reads its supervisor on the port [supervisor] port of simulator.ini
# gives, none where 0; [port] is that one unless named, and [host] this machine. It sends an Adjust
# Schedule as Nasdaq.NsmEquities.Supervisor.Ipc.v2026 frames it - a two-byte little-endian length, the
# type 'S', the change's code in the venue's Ipc, the seconds in four bytes little-endian (4294967295 holds
# it) - and prints the answer: asked, or refused and why. It fails unless the adjustment was asked.
# Each engine's sequencer prints what its schedule made of it: a change already made is not moved.
set -euo pipefail
usage="usage: adjust_schedule.sh <change> <seconds|suspend> <symbol|all> [host] [port]"
change="${1:?$usage}"
due="${2:?$usage}"
symbol="${3:?$usage}"
host="${4:-127.0.0.1}"
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
port="${5:-$(awk -F'=' '/^\[supervisor\]/ { inside = 1; next } /^\[/ { inside = 0 } inside && $1 ~ /^ *port *$/ { gsub(/ /, "", $2); print $2 }' "$here/simulator.ini" 2>/dev/null || true)}"
if [ -z "$port" ] || [ "$port" = 0 ]; then
    echo "no supervisor port: set [supervisor] port in simulator.ini, or name one" >&2
    exit 1
fi
case "$change" in
    preopen) code=80 ;;
    halt-zxzzt) code=72 ;;
    openinglockin) code=73 ;;
    openinglockout) code=75 ;;
    openinglate) code=74 ;;
    open) code=79 ;;
    postpone-zxzzt) code=87 ;;
    halt-zwzzt) code=72 ;;
    resume-zwzzt) code=82 ;;
    quote-zxzzt) code=81 ;;
    resume-zxzzt) code=82 ;;
    halt) code=72 ;;
    quote) code=81 ;;
    resume) code=82 ;;
    preclose) code=76 ;;
    closinglockout) code=88 ;;
    closingfreeze) code=70 ;;
    close) code=67 ;;
    extendedtradingcloseend) code=65 ;;
    end) code=69 ;;
    *) echo "$usage: <change> one of preopen halt-zxzzt openinglockin openinglockout openinglate open postpone-zxzzt halt-zwzzt resume-zwzzt quote-zxzzt resume-zxzzt halt quote resume preclose closinglockout closingfreeze close extendedtradingcloseend end" >&2; exit 2 ;;
esac
if [ "$due" = suspend ]; then
    due=4294967295
elif ! [[ "$due" =~ ^[0-9]{1,9}$ ]]; then
    echo "$usage: <seconds> a number, or suspend" >&2
    exit 2
fi
if [ "$symbol" = all ]; then symbol=""; fi
if [ ${#symbol} -gt 8 ]; then echo "$usage: <symbol> at most 8 characters" >&2; exit 2; fi
# n bytes of a number, little-endian, as printf %b reads them
bytes() { local out="" at; for ((at = 0; at < $2; at++)); do out+=$(printf '\\x%02x' $(( ($1 >> (8 * at)) & 255 ))); done; printf '%s' "$out"; }
exec 3<>"/dev/tcp/$host/$port"
printf '%b' "$(bytes 14 2)$(bytes 83 1)$(bytes "$code" 1)$(bytes "$due" 4)$(printf '%-8s' "$symbol")" >&3
# the answer, framed alike: Asked ('A') naming no match, or Refused ('R') and why
read -r -a answer <<< "$(timeout 5 dd bs=64 count=1 status=none <&3 | od -An -tu1 -v | tr -s ' \n' ' ' || true)"
exec 3>&-
case "${answer[2]:-}" in
    65) echo "asked $change $2"; exit 0 ;;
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