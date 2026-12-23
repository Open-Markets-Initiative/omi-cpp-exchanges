#!/usr/bin/env bash
# Generated check of the Cme Globex Complete venue as 129 separate processes, joined by rings in shared memory.
#
# Usage: bash verify.sh [build-directory] [seconds]
#
# Brings the venue up through its own launcher, lets it trade, brings it down, and reads what each
# component said on the way out. Exits non-zero if anything did not add up, so it can be a step in
# a build rather than something someone looks at.
set -u

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
build="${1:-../build}"
seconds="${2:-8}"
out="$(mktemp)"
pass=0
fail=0

ok()   { pass=$((pass + 1)); echo "  ok    $1"; }
bad()  { fail=$((fail + 1)); echo "  FAIL  $1"; }

# Did anything say this? Each component names itself, so this is how one asks whether a particular
# component got as far as stopping cleanly.
said()  { if grep -q -- "$1" "$out"; then ok "$2"; else bad "$2 — nothing said '$1'"; fi; }

# And its opposite, for the things that should never be said at all.
quiet() { if grep -q -- "$1" "$out"; then bad "$2 — $(grep -c -- "$1" "$out") line(s)"; else ok "$2"; fi; }

same()    { if [ -n "$2" ] && [ "$2" = "$3" ]; then ok "$1 ($2)"; else bad "$1 — $2 is not $3"; fi; }
atleast() { if [ -n "$2" ] && [ "$2" -ge "$3" ] 2>/dev/null; then ok "$1 ($2)"; else bad "$1 — $2 is not $3 or more"; fi; }

# The nth number on the line that said something, with the saying itself cut off first so that a
# component whose own name has a digit in it does not count as one.
number() { grep -m1 -- "$1" "$out" | sed "s/.*$1//" | grep -oE '[0-9]+' | sed -n "$2p"; }

# How many of this run's components are still running: by the processes the launcher said it
# started, not by their names, which another run or a build of the same venue may share.
running() {
    local left=0
    for pid in $(sed -n 's/^launch: .* is pid \([0-9][0-9]*\)$/\1/p' "$out"); do
        kill -0 "$pid" 2>/dev/null && left=$((left + 1))
    done
    echo "$left"
}

echo "verify: Cme Globex Complete — system, 129 components, ${seconds}s"

# The venue runs on a copy of its simulator.ini made for the check.
# Its trading day is the startup run's, a second a turn, so a check of seconds sees it open: the
# seconds simulator.ini gives each change are a real day's minutes.
scratch="$(mktemp -d)"
sed -e '/^\[day\]/,/^\[/ s|^# 64.evening.preopen = .*|64.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 54.evening.preopen = .*|54.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 50.evening.preopen = .*|50.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 82.evening.preopen = .*|82.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 52.evening.preopen = .*|52.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 56.evening.preopen = .*|56.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 58.evening.preopen = .*|58.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 60.midnight.preopen = .*|60.midnight.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 62.evening.preopen = .*|62.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 68.evening.preopen = .*|68.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 68.halted.pause = .*|68.halted.pause = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 70.evening.preopen = .*|70.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 70.preopen.preopen = .*|70.preopen.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 72.evening.preopen = .*|72.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 74.evening.preopen = .*|74.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 76.evening.preopen = .*|76.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 78.evening.preopen = .*|78.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 80.evening.preopen = .*|80.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 84.evening.preopen = .*|84.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 88.evening.preopen = .*|88.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 88.halted.pause = .*|88.halted.pause = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 90.evening.preopen = .*|90.evening.preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^# 64.evening.nocancel = .*|64.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 54.evening.nocancel = .*|54.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 50.evening.nocancel = .*|50.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 82.evening.nocancel = .*|82.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 52.evening.nocancel = .*|52.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 56.evening.nocancel = .*|56.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 58.evening.nocancel = .*|58.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 62.evening.nocancel = .*|62.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 68.evening.nocancel = .*|68.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 70.evening.nocancel = .*|70.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 72.evening.nocancel = .*|72.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 74.evening.nocancel = .*|74.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 76.evening.nocancel = .*|76.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 78.evening.nocancel = .*|78.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 80.evening.nocancel = .*|80.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 84.evening.nocancel = .*|84.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 88.evening.nocancel = .*|88.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 90.evening.nocancel = .*|90.evening.nocancel = 3|' \
    -e '/^\[day\]/,/^\[/ s|^# 64.evening.open = .*|64.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 54.evening.open = .*|54.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 50.evening.open = .*|50.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 82.evening.open = .*|82.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 52.evening.open = .*|52.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 56.evening.open = .*|56.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 58.evening.open = .*|58.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 62.evening.open = .*|62.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 68.evening.open = .*|68.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 70.evening.open = .*|70.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 72.evening.open = .*|72.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 74.evening.open = .*|74.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 76.evening.open = .*|76.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 78.evening.open = .*|78.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 80.evening.open = .*|80.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 84.evening.open = .*|84.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 88.evening.open = .*|88.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 90.evening.open = .*|90.evening.open = 4|' \
    -e '/^\[day\]/,/^\[/ s|^# 60.midnight.nocancel = .*|60.midnight.nocancel = 5|' \
    -e '/^\[day\]/,/^\[/ s|^# 60.midnight.open = .*|60.midnight.open = 6|' \
    -e '/^\[day\]/,/^\[/ s|^# 64.evening.close = .*|64.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 54.evening.close = .*|54.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 50.evening.close = .*|50.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 82.evening.close = .*|82.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 52.evening.close = .*|52.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 56.evening.close = .*|56.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 58.evening.close = .*|58.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 60.midnight.close = .*|60.midnight.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 62.evening.close = .*|62.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 68.evening.close = .*|68.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 68.halted.close = .*|68.halted.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 70.evening.close = .*|70.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 72.evening.close = .*|72.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 74.evening.close = .*|74.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 76.evening.close = .*|76.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 78.evening.close = .*|78.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 80.evening.close = .*|80.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 84.evening.close = .*|84.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 88.evening.close = .*|88.evening.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 88.halted.close = .*|88.halted.close = 18|' \
    -e '/^\[day\]/,/^\[/ s|^# 90.evening.close = .*|90.evening.close = 18|' \
    "$here/../simulator.ini" > "$scratch/simulator.ini"

# The rings this check makes are named for it alone, so it counts only its own as left behind.
export SIM_RING_PREFIX="cme_verify_$$_"

bash "$here/launch.sh" "$build" --config "$scratch/simulator.ini" > "$out" 2>&1 &
launcher=$!

# Up: the launcher says so once it has started every component. A loaded machine can take a while,
# so it is given two minutes; one that never says so is a failure of its own, named, not a run of
# seconds that sees nothing.
for _ in $(seq 1 480); do grep -q 'components up' "$out" 2>/dev/null && break; kill -0 $launcher 2>/dev/null || break; sleep 0.25; done

if ! grep -q 'components up' "$out" 2>/dev/null || ! kill -0 $launcher 2>/dev/null; then
    echo "verify: the venue did not come up within 120 s" >&2
    cat "$out" >&2
    kill -TERM $launcher 2>/dev/null
    for _ in $(seq 1 15600); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
    exit 1
fi

sleep "$seconds"

# Whether the venue was still up when it was asked to stop: a component that died on its own takes
# the venue down with it, which the launcher says by name (checked below).
kill -0 $launcher 2>/dev/null && ran=yes || ran=no

# SIGTERM, not SIGINT: a script started as a background job inherits SIGINT ignored, and bash
# cannot trap a signal that was ignored when it started. The launcher waits for each component to
# exit, a minute at most each, so it is waited on for as long as that could take.
kill -TERM $launcher 2>/dev/null

# And asked again once it has begun, as a second Ctrl-C asks it: it still stops every component (checked below).
for _ in $(seq 1 200); do grep -q 'launch: stopping' "$out" 2>/dev/null && break; kill -0 $launcher 2>/dev/null || break; sleep 0.05; done
kill -TERM $launcher 2>/dev/null
for _ in $(seq 1 15600); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
sleep 1

board64_trades=$(number "cme-board64: stopped" 1)
board64_events=$(number "cme-board64: stopped" 2)
board54_trades=$(number "cme-board54: stopped" 1)
board54_events=$(number "cme-board54: stopped" 2)
board50_trades=$(number "cme-board50: stopped" 1)
board50_events=$(number "cme-board50: stopped" 2)
board82_trades=$(number "cme-board82: stopped" 1)
board82_events=$(number "cme-board82: stopped" 2)
board52_trades=$(number "cme-board52: stopped" 1)
board52_events=$(number "cme-board52: stopped" 2)
board56_trades=$(number "cme-board56: stopped" 1)
board56_events=$(number "cme-board56: stopped" 2)
board58_trades=$(number "cme-board58: stopped" 1)
board58_events=$(number "cme-board58: stopped" 2)
board60_trades=$(number "cme-board60: stopped" 1)
board60_events=$(number "cme-board60: stopped" 2)
board61_trades=$(number "cme-board61: stopped" 1)
board61_events=$(number "cme-board61: stopped" 2)
board62_trades=$(number "cme-board62: stopped" 1)
board62_events=$(number "cme-board62: stopped" 2)
board68_trades=$(number "cme-board68: stopped" 1)
board68_events=$(number "cme-board68: stopped" 2)
board70_trades=$(number "cme-board70: stopped" 1)
board70_events=$(number "cme-board70: stopped" 2)
board71_trades=$(number "cme-board71: stopped" 1)
board71_events=$(number "cme-board71: stopped" 2)
board72_trades=$(number "cme-board72: stopped" 1)
board72_events=$(number "cme-board72: stopped" 2)
board74_trades=$(number "cme-board74: stopped" 1)
board74_events=$(number "cme-board74: stopped" 2)
board76_trades=$(number "cme-board76: stopped" 1)
board76_events=$(number "cme-board76: stopped" 2)
board78_trades=$(number "cme-board78: stopped" 1)
board78_events=$(number "cme-board78: stopped" 2)
board80_trades=$(number "cme-board80: stopped" 1)
board80_events=$(number "cme-board80: stopped" 2)
board84_trades=$(number "cme-board84: stopped" 1)
board84_events=$(number "cme-board84: stopped" 2)
board88_trades=$(number "cme-board88: stopped" 1)
board88_events=$(number "cme-board88: stopped" 2)
board90_trades=$(number "cme-board90: stopped" 1)
board90_events=$(number "cme-board90: stopped" 2)
trades=$(( ${board64_trades:-0} + ${board54_trades:-0} + ${board50_trades:-0} + ${board82_trades:-0} + ${board52_trades:-0} + ${board56_trades:-0} + ${board58_trades:-0} + ${board60_trades:-0} + ${board61_trades:-0} + ${board62_trades:-0} + ${board68_trades:-0} + ${board70_trades:-0} + ${board71_trades:-0} + ${board72_trades:-0} + ${board74_trades:-0} + ${board76_trades:-0} + ${board78_trades:-0} + ${board80_trades:-0} + ${board84_trades:-0} + ${board88_trades:-0} + ${board90_trades:-0} ))
events=$(( ${board64_events:-0} + ${board54_events:-0} + ${board50_events:-0} + ${board82_events:-0} + ${board52_events:-0} + ${board56_events:-0} + ${board58_events:-0} + ${board60_events:-0} + ${board61_events:-0} + ${board62_events:-0} + ${board68_events:-0} + ${board70_events:-0} + ${board71_events:-0} + ${board72_events:-0} + ${board74_events:-0} + ${board76_events:-0} + ${board78_events:-0} + ${board80_events:-0} + ${board84_events:-0} + ${board88_events:-0} + ${board90_events:-0} ))
equity_read=$(number "cme-equity: stopped" 1)
equityoptions_read=$(number "cme-equityoptions: stopped" 1)
rates_read=$(number "cme-rates: stopped" 1)
rateoptions_read=$(number "cme-rateoptions: stopped" 1)
fxfutures_read=$(number "cme-fxfutures: stopped" 1)
commodityfutures_read=$(number "cme-commodityfutures: stopped" 1)
equityfutures318_read=$(number "cme-equityfutures318: stopped" 1)
equityoptions319_read=$(number "cme-equityoptions319: stopped" 1)
fxoptions_read=$(number "cme-fxoptions: stopped" 1)
channel324_read=$(number "cme-channel324: stopped" 1)
eventbasedcontracts_read=$(number "cme-eventbasedcontracts: stopped" 1)
eventcontractsii_read=$(number "cme-eventcontractsii: stopped" 1)
cbotcommodityfutures_read=$(number "cme-cbotcommodityfutures: stopped" 1)
cbotcommodityoptions_read=$(number "cme-cbotcommodityoptions: stopped" 1)
cbotinterestratefutures_read=$(number "cme-cbotinterestratefutures: stopped" 1)
cbotinterestrateoptions_read=$(number "cme-cbotinterestrateoptions: stopped" 1)
cbotinterestratefuturesii_read=$(number "cme-cbotinterestratefuturesii: stopped" 1)
channel352_read=$(number "cme-channel352: stopped" 1)
channel353_read=$(number "cme-channel353: stopped" 1)
comexoptions_read=$(number "cme-comexoptions: stopped" 1)
nymexcrudeandcruderefinedfutures_read=$(number "cme-nymexcrudeandcruderefinedfutures: stopped" 1)
nymexcrudeandcruderefinedoptions_read=$(number "cme-nymexcrudeandcruderefinedoptions: stopped" 1)
nymexnatgasandothernoncrudeenergyfutures_read=$(number "cme-nymexnatgasandothernoncrudeenergyfutures: stopped" 1)
bmdfutures_read=$(number "cme-bmdfutures: stopped" 1)
equityoptions323_read=$(number "cme-equityoptions323: stopped" 1)
cbotequityindexfutures_read=$(number "cme-cbotequityindexfutures: stopped" 1)
equity_published=$(number "cme-equity: stopped" 2)
equityoptions_published=$(number "cme-equityoptions: stopped" 2)
rates_published=$(number "cme-rates: stopped" 2)
rateoptions_published=$(number "cme-rateoptions: stopped" 2)
fxfutures_published=$(number "cme-fxfutures: stopped" 2)
commodityfutures_published=$(number "cme-commodityfutures: stopped" 2)
equityfutures318_published=$(number "cme-equityfutures318: stopped" 2)
equityoptions319_published=$(number "cme-equityoptions319: stopped" 2)
fxoptions_published=$(number "cme-fxoptions: stopped" 2)
channel324_published=$(number "cme-channel324: stopped" 2)
eventbasedcontracts_published=$(number "cme-eventbasedcontracts: stopped" 2)
eventcontractsii_published=$(number "cme-eventcontractsii: stopped" 2)
cbotcommodityfutures_published=$(number "cme-cbotcommodityfutures: stopped" 2)
cbotcommodityoptions_published=$(number "cme-cbotcommodityoptions: stopped" 2)
cbotinterestratefutures_published=$(number "cme-cbotinterestratefutures: stopped" 2)
cbotinterestrateoptions_published=$(number "cme-cbotinterestrateoptions: stopped" 2)
cbotinterestratefuturesii_published=$(number "cme-cbotinterestratefuturesii: stopped" 2)
channel352_published=$(number "cme-channel352: stopped" 2)
channel353_published=$(number "cme-channel353: stopped" 2)
comexoptions_published=$(number "cme-comexoptions: stopped" 2)
nymexcrudeandcruderefinedfutures_published=$(number "cme-nymexcrudeandcruderefinedfutures: stopped" 2)
nymexcrudeandcruderefinedoptions_published=$(number "cme-nymexcrudeandcruderefinedoptions: stopped" 2)
nymexnatgasandothernoncrudeenergyfutures_published=$(number "cme-nymexnatgasandothernoncrudeenergyfutures: stopped" 2)
bmdfutures_published=$(number "cme-bmdfutures: stopped" 2)
equityoptions323_published=$(number "cme-equityoptions323: stopped" 2)
cbotequityindexfutures_published=$(number "cme-cbotequityindexfutures: stopped" 2)
makerbasic64_entered=$(number "cme-makerbasic64: stopped" 1)
takerbasic64_entered=$(number "cme-takerbasic64: stopped" 1)
makerbasic54_entered=$(number "cme-makerbasic54: stopped" 1)
takerbasic54_entered=$(number "cme-takerbasic54: stopped" 1)
makerbasic50_entered=$(number "cme-makerbasic50: stopped" 1)
takerbasic50_entered=$(number "cme-takerbasic50: stopped" 1)
makerbasic82_entered=$(number "cme-makerbasic82: stopped" 1)
takerbasic82_entered=$(number "cme-takerbasic82: stopped" 1)
makerbasic52_entered=$(number "cme-makerbasic52: stopped" 1)
takerbasic52_entered=$(number "cme-takerbasic52: stopped" 1)
makerbasic56_entered=$(number "cme-makerbasic56: stopped" 1)
takerbasic56_entered=$(number "cme-takerbasic56: stopped" 1)
makerbasic58_entered=$(number "cme-makerbasic58: stopped" 1)
takerbasic58_entered=$(number "cme-takerbasic58: stopped" 1)
makerbasic60_entered=$(number "cme-makerbasic60: stopped" 1)
takerbasic60_entered=$(number "cme-takerbasic60: stopped" 1)
makerbasic62_entered=$(number "cme-makerbasic62: stopped" 1)
takerbasic62_entered=$(number "cme-takerbasic62: stopped" 1)
makerbasic68_entered=$(number "cme-makerbasic68: stopped" 1)
takerbasic68_entered=$(number "cme-takerbasic68: stopped" 1)
makerbasic70_entered=$(number "cme-makerbasic70: stopped" 1)
takerbasic70_entered=$(number "cme-takerbasic70: stopped" 1)
makerbasic72_entered=$(number "cme-makerbasic72: stopped" 1)
takerbasic72_entered=$(number "cme-takerbasic72: stopped" 1)
makerbasic74_entered=$(number "cme-makerbasic74: stopped" 1)
takerbasic74_entered=$(number "cme-takerbasic74: stopped" 1)
makerbasic76_entered=$(number "cme-makerbasic76: stopped" 1)
takerbasic76_entered=$(number "cme-takerbasic76: stopped" 1)
makerbasic78_entered=$(number "cme-makerbasic78: stopped" 1)
takerbasic78_entered=$(number "cme-takerbasic78: stopped" 1)
makerbasic80_entered=$(number "cme-makerbasic80: stopped" 1)
takerbasic80_entered=$(number "cme-takerbasic80: stopped" 1)
makerbasic84_entered=$(number "cme-makerbasic84: stopped" 1)
takerbasic84_entered=$(number "cme-takerbasic84: stopped" 1)
makerbasic88_entered=$(number "cme-makerbasic88: stopped" 1)
takerbasic88_entered=$(number "cme-takerbasic88: stopped" 1)
makerbasic90_entered=$(number "cme-makerbasic90: stopped" 1)
takerbasic90_entered=$(number "cme-takerbasic90: stopped" 1)
echo "verify: what the venue did"
same "the venue stayed up until it was asked to stop" "$ran" yes
quiet "stopped on its own" "no component stopped on its own"
quiet "launch: killed" "every component stopped when asked, without being killed"
said "launch: down" "the launcher brought it down in order"
said "cme-gateway64: stopped" "gateway64 ran and stopped cleanly"
said "cme-gateway54: stopped" "gateway54 ran and stopped cleanly"
said "cme-gateway50: stopped" "gateway50 ran and stopped cleanly"
said "cme-gateway82: stopped" "gateway82 ran and stopped cleanly"
said "cme-gateway52: stopped" "gateway52 ran and stopped cleanly"
said "cme-gateway56: stopped" "gateway56 ran and stopped cleanly"
said "cme-gateway58: stopped" "gateway58 ran and stopped cleanly"
said "cme-gateway60: stopped" "gateway60 ran and stopped cleanly"
said "cme-gateway61: stopped" "gateway61 ran and stopped cleanly"
said "cme-gateway62: stopped" "gateway62 ran and stopped cleanly"
said "cme-gateway68: stopped" "gateway68 ran and stopped cleanly"
said "cme-gateway70: stopped" "gateway70 ran and stopped cleanly"
said "cme-gateway71: stopped" "gateway71 ran and stopped cleanly"
said "cme-gateway72: stopped" "gateway72 ran and stopped cleanly"
said "cme-gateway74: stopped" "gateway74 ran and stopped cleanly"
said "cme-gateway76: stopped" "gateway76 ran and stopped cleanly"
said "cme-gateway78: stopped" "gateway78 ran and stopped cleanly"
said "cme-gateway80: stopped" "gateway80 ran and stopped cleanly"
said "cme-gateway84: stopped" "gateway84 ran and stopped cleanly"
said "cme-gateway88: stopped" "gateway88 ran and stopped cleanly"
said "cme-gateway90: stopped" "gateway90 ran and stopped cleanly"
said "cme-gatewayconvenience: stopped" "gatewayconvenience ran and stopped cleanly"
said "cme-board64: stopped" "board64 ran and stopped cleanly"
said "cme-board54: stopped" "board54 ran and stopped cleanly"
said "cme-board50: stopped" "board50 ran and stopped cleanly"
said "cme-board82: stopped" "board82 ran and stopped cleanly"
said "cme-board52: stopped" "board52 ran and stopped cleanly"
said "cme-board56: stopped" "board56 ran and stopped cleanly"
said "cme-board58: stopped" "board58 ran and stopped cleanly"
said "cme-board60: stopped" "board60 ran and stopped cleanly"
said "cme-board61: stopped" "board61 ran and stopped cleanly"
said "cme-board62: stopped" "board62 ran and stopped cleanly"
said "cme-board68: stopped" "board68 ran and stopped cleanly"
said "cme-board70: stopped" "board70 ran and stopped cleanly"
said "cme-board71: stopped" "board71 ran and stopped cleanly"
said "cme-board72: stopped" "board72 ran and stopped cleanly"
said "cme-board74: stopped" "board74 ran and stopped cleanly"
said "cme-board76: stopped" "board76 ran and stopped cleanly"
said "cme-board78: stopped" "board78 ran and stopped cleanly"
said "cme-board80: stopped" "board80 ran and stopped cleanly"
said "cme-board84: stopped" "board84 ran and stopped cleanly"
said "cme-board88: stopped" "board88 ran and stopped cleanly"
said "cme-board90: stopped" "board90 ran and stopped cleanly"
said "cme-sequencer64: stopped" "sequencer64 ran and stopped cleanly"
said "cme-sequencer54: stopped" "sequencer54 ran and stopped cleanly"
said "cme-sequencer50: stopped" "sequencer50 ran and stopped cleanly"
said "cme-sequencer82: stopped" "sequencer82 ran and stopped cleanly"
said "cme-sequencer52: stopped" "sequencer52 ran and stopped cleanly"
said "cme-sequencer56: stopped" "sequencer56 ran and stopped cleanly"
said "cme-sequencer58: stopped" "sequencer58 ran and stopped cleanly"
said "cme-sequencer60: stopped" "sequencer60 ran and stopped cleanly"
said "cme-sequencer61: stopped" "sequencer61 ran and stopped cleanly"
said "cme-sequencer62: stopped" "sequencer62 ran and stopped cleanly"
said "cme-sequencer68: stopped" "sequencer68 ran and stopped cleanly"
said "cme-sequencer70: stopped" "sequencer70 ran and stopped cleanly"
said "cme-sequencer71: stopped" "sequencer71 ran and stopped cleanly"
said "cme-sequencer72: stopped" "sequencer72 ran and stopped cleanly"
said "cme-sequencer74: stopped" "sequencer74 ran and stopped cleanly"
said "cme-sequencer76: stopped" "sequencer76 ran and stopped cleanly"
said "cme-sequencer78: stopped" "sequencer78 ran and stopped cleanly"
said "cme-sequencer80: stopped" "sequencer80 ran and stopped cleanly"
said "cme-sequencer84: stopped" "sequencer84 ran and stopped cleanly"
said "cme-sequencer88: stopped" "sequencer88 ran and stopped cleanly"
said "cme-sequencer90: stopped" "sequencer90 ran and stopped cleanly"
said "cme-scheduler: stopped" "scheduler ran and stopped cleanly"
said "cme-equity: stopped" "equity ran and stopped cleanly"
said "cme-equityoptions: stopped" "equityoptions ran and stopped cleanly"
said "cme-rates: stopped" "rates ran and stopped cleanly"
said "cme-rateoptions: stopped" "rateoptions ran and stopped cleanly"
said "cme-fxfutures: stopped" "fxfutures ran and stopped cleanly"
said "cme-commodityfutures: stopped" "commodityfutures ran and stopped cleanly"
said "cme-equityfutures318: stopped" "equityfutures318 ran and stopped cleanly"
said "cme-equityoptions319: stopped" "equityoptions319 ran and stopped cleanly"
said "cme-fxoptions: stopped" "fxoptions ran and stopped cleanly"
said "cme-channel324: stopped" "channel324 ran and stopped cleanly"
said "cme-eventbasedcontracts: stopped" "eventbasedcontracts ran and stopped cleanly"
said "cme-eventcontractsii: stopped" "eventcontractsii ran and stopped cleanly"
said "cme-cbotcommodityfutures: stopped" "cbotcommodityfutures ran and stopped cleanly"
said "cme-cbotcommodityoptions: stopped" "cbotcommodityoptions ran and stopped cleanly"
said "cme-cbotinterestratefutures: stopped" "cbotinterestratefutures ran and stopped cleanly"
said "cme-cbotinterestrateoptions: stopped" "cbotinterestrateoptions ran and stopped cleanly"
said "cme-cbotinterestratefuturesii: stopped" "cbotinterestratefuturesii ran and stopped cleanly"
said "cme-channel352: stopped" "channel352 ran and stopped cleanly"
said "cme-channel353: stopped" "channel353 ran and stopped cleanly"
said "cme-comexoptions: stopped" "comexoptions ran and stopped cleanly"
said "cme-nymexcrudeandcruderefinedfutures: stopped" "nymexcrudeandcruderefinedfutures ran and stopped cleanly"
said "cme-nymexcrudeandcruderefinedoptions: stopped" "nymexcrudeandcruderefinedoptions ran and stopped cleanly"
said "cme-nymexnatgasandothernoncrudeenergyfutures: stopped" "nymexnatgasandothernoncrudeenergyfutures ran and stopped cleanly"
said "cme-bmdfutures: stopped" "bmdfutures ran and stopped cleanly"
said "cme-equityoptions323: stopped" "equityoptions323 ran and stopped cleanly"
said "cme-cbotequityindexfutures: stopped" "cbotequityindexfutures ran and stopped cleanly"
said "cme-makerbasic64: stopped" "makerbasic64 ran and stopped cleanly"
said "cme-takerbasic64: stopped" "takerbasic64 ran and stopped cleanly"
said "cme-makerbasic54: stopped" "makerbasic54 ran and stopped cleanly"
said "cme-takerbasic54: stopped" "takerbasic54 ran and stopped cleanly"
said "cme-makerbasic50: stopped" "makerbasic50 ran and stopped cleanly"
said "cme-takerbasic50: stopped" "takerbasic50 ran and stopped cleanly"
said "cme-makerbasic82: stopped" "makerbasic82 ran and stopped cleanly"
said "cme-takerbasic82: stopped" "takerbasic82 ran and stopped cleanly"
said "cme-makerbasic52: stopped" "makerbasic52 ran and stopped cleanly"
said "cme-takerbasic52: stopped" "takerbasic52 ran and stopped cleanly"
said "cme-makerbasic56: stopped" "makerbasic56 ran and stopped cleanly"
said "cme-takerbasic56: stopped" "takerbasic56 ran and stopped cleanly"
said "cme-makerbasic58: stopped" "makerbasic58 ran and stopped cleanly"
said "cme-takerbasic58: stopped" "takerbasic58 ran and stopped cleanly"
said "cme-makerbasic60: stopped" "makerbasic60 ran and stopped cleanly"
said "cme-takerbasic60: stopped" "takerbasic60 ran and stopped cleanly"
said "cme-makerbasic62: stopped" "makerbasic62 ran and stopped cleanly"
said "cme-takerbasic62: stopped" "takerbasic62 ran and stopped cleanly"
said "cme-makerbasic68: stopped" "makerbasic68 ran and stopped cleanly"
said "cme-takerbasic68: stopped" "takerbasic68 ran and stopped cleanly"
said "cme-makerbasic70: stopped" "makerbasic70 ran and stopped cleanly"
said "cme-takerbasic70: stopped" "takerbasic70 ran and stopped cleanly"
said "cme-makerbasic72: stopped" "makerbasic72 ran and stopped cleanly"
said "cme-takerbasic72: stopped" "takerbasic72 ran and stopped cleanly"
said "cme-makerbasic74: stopped" "makerbasic74 ran and stopped cleanly"
said "cme-takerbasic74: stopped" "takerbasic74 ran and stopped cleanly"
said "cme-makerbasic76: stopped" "makerbasic76 ran and stopped cleanly"
said "cme-takerbasic76: stopped" "takerbasic76 ran and stopped cleanly"
said "cme-makerbasic78: stopped" "makerbasic78 ran and stopped cleanly"
said "cme-takerbasic78: stopped" "takerbasic78 ran and stopped cleanly"
said "cme-makerbasic80: stopped" "makerbasic80 ran and stopped cleanly"
said "cme-takerbasic80: stopped" "takerbasic80 ran and stopped cleanly"
said "cme-makerbasic84: stopped" "makerbasic84 ran and stopped cleanly"
said "cme-takerbasic84: stopped" "takerbasic84 ran and stopped cleanly"
said "cme-makerbasic88: stopped" "makerbasic88 ran and stopped cleanly"
said "cme-takerbasic88: stopped" "takerbasic88 ran and stopped cleanly"
said "cme-makerbasic90: stopped" "makerbasic90 ran and stopped cleanly"
said "cme-takerbasic90: stopped" "takerbasic90 ran and stopped cleanly"
echo "verify: what it carried"
atleast "the engine matched trades" "$trades" 1
atleast "the engine emitted events" "$events" 1
same "equity read what board64 emitted" "$equity_read" "$board64_events"
same "equityoptions read what board54 emitted" "$equityoptions_read" "$board54_events"
same "rates read what board82 emitted" "$rates_read" "$board82_events"
same "rateoptions read what board50 emitted" "$rateoptions_read" "$board50_events"
same "fxfutures read what board88 emitted" "$fxfutures_read" "$board88_events"
same "commodityfutures read what board70 emitted" "$commodityfutures_read" "$board70_events"
same "equityfutures318 read what board68 emitted" "$equityfutures318_read" "$board68_events"
same "equityoptions319 read what board72 emitted" "$equityoptions319_read" "$board72_events"
same "fxoptions read what board52 emitted" "$fxoptions_read" "$board52_events"
same "channel324 read what board62 emitted" "$channel324_read" "$board62_events"
same "eventbasedcontracts read what board74 emitted" "$eventbasedcontracts_read" "$board74_events"
same "eventcontractsii read what board90 emitted" "$eventcontractsii_read" "$board90_events"
same "cbotcommodityfutures read what board70 emitted" "$cbotcommodityfutures_read" "$board70_events"
same "cbotcommodityoptions read what board60 emitted" "$cbotcommodityoptions_read" "$board60_events"
same "cbotinterestratefutures read what board84 emitted" "$cbotinterestratefutures_read" "$board84_events"
same "cbotinterestrateoptions read what board58 emitted" "$cbotinterestrateoptions_read" "$board58_events"
same "cbotinterestratefuturesii read what board82 emitted" "$cbotinterestratefuturesii_read" "$board82_events"
same "channel352 read what board71 emitted" "$channel352_read" "$board71_events"
same "channel353 read what board61 emitted" "$channel353_read" "$board61_events"
same "comexoptions read what board76 emitted" "$comexoptions_read" "$board76_events"
same "nymexcrudeandcruderefinedfutures read what board80 emitted" "$nymexcrudeandcruderefinedfutures_read" "$board80_events"
same "nymexcrudeandcruderefinedoptions read what board56 emitted" "$nymexcrudeandcruderefinedoptions_read" "$board56_events"
same "nymexnatgasandothernoncrudeenergyfutures read what board78 emitted" "$nymexnatgasandothernoncrudeenergyfutures_read" "$board78_events"
same "bmdfutures read what board60 emitted" "$bmdfutures_read" "$board60_events"
same "equityoptions323 read what board54 emitted" "$equityoptions323_read" "$board54_events"
same "cbotequityindexfutures read what board68 emitted" "$cbotequityindexfutures_read" "$board68_events"
atleast "makerbasic64 entered orders" "$makerbasic64_entered" 1
atleast "takerbasic64 entered orders" "$takerbasic64_entered" 1
atleast "makerbasic54 entered orders" "$makerbasic54_entered" 1
atleast "takerbasic54 entered orders" "$takerbasic54_entered" 1
atleast "makerbasic50 entered orders" "$makerbasic50_entered" 1
atleast "takerbasic50 entered orders" "$takerbasic50_entered" 1
atleast "makerbasic82 entered orders" "$makerbasic82_entered" 1
atleast "takerbasic82 entered orders" "$takerbasic82_entered" 1
atleast "makerbasic52 entered orders" "$makerbasic52_entered" 1
atleast "takerbasic52 entered orders" "$takerbasic52_entered" 1
atleast "makerbasic56 entered orders" "$makerbasic56_entered" 1
atleast "takerbasic56 entered orders" "$takerbasic56_entered" 1
atleast "makerbasic58 entered orders" "$makerbasic58_entered" 1
atleast "takerbasic58 entered orders" "$takerbasic58_entered" 1
atleast "makerbasic60 entered orders" "$makerbasic60_entered" 1
atleast "takerbasic60 entered orders" "$takerbasic60_entered" 1
atleast "makerbasic62 entered orders" "$makerbasic62_entered" 1
atleast "takerbasic62 entered orders" "$takerbasic62_entered" 1
atleast "makerbasic68 entered orders" "$makerbasic68_entered" 1
atleast "takerbasic68 entered orders" "$takerbasic68_entered" 1
atleast "makerbasic70 entered orders" "$makerbasic70_entered" 1
atleast "takerbasic70 entered orders" "$takerbasic70_entered" 1
atleast "makerbasic72 entered orders" "$makerbasic72_entered" 1
atleast "takerbasic72 entered orders" "$takerbasic72_entered" 1
atleast "makerbasic74 entered orders" "$makerbasic74_entered" 1
atleast "takerbasic74 entered orders" "$takerbasic74_entered" 1
atleast "makerbasic76 entered orders" "$makerbasic76_entered" 1
atleast "takerbasic76 entered orders" "$takerbasic76_entered" 1
atleast "makerbasic78 entered orders" "$makerbasic78_entered" 1
atleast "takerbasic78 entered orders" "$takerbasic78_entered" 1
atleast "makerbasic80 entered orders" "$makerbasic80_entered" 1
atleast "takerbasic80 entered orders" "$takerbasic80_entered" 1
atleast "makerbasic84 entered orders" "$makerbasic84_entered" 1
atleast "takerbasic84 entered orders" "$takerbasic84_entered" 1
atleast "makerbasic88 entered orders" "$makerbasic88_entered" 1
atleast "takerbasic88 entered orders" "$takerbasic88_entered" 1
atleast "makerbasic90 entered orders" "$makerbasic90_entered" 1
atleast "takerbasic90 entered orders" "$takerbasic90_entered" 1

echo "verify: what it did not lose"
quiet "gap(s) on" "no link reported a gap"
quiet "still on its links" "every component read what was on its way to it before it stopped"
same "components left running" "$(running)" 0
same "rings left in /dev/shm" "$(ls /dev/shm 2>/dev/null | grep -c "^${SIM_RING_PREFIX}" || true)" 0

echo "verify: $pass ok, $fail failed"

# What the venue said is kept where something failed, beside the build, so the failure can be read
# after the run rather than only reasoned about: which component stopped, how, and what it said.
if [ "$fail" -ne 0 ]; then
    kept="$build/verify-system.log"
    cp -- "$out" "$kept" && echo "verify: what the venue said is kept in $kept"
    grep -E 'launch: (killed|.* stopped on its own)|still on its links|: [a-z]+ error|cannot|refus' "$out" | head -20
fi

rm -f "$out"
rm -rf "$scratch"
[ "$fail" -eq 0 ]