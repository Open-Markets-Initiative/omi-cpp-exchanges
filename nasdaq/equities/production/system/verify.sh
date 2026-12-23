#!/usr/bin/env bash
# Generated check of the Nasdaq Stock Market Production venue as 30 separate processes, joined by rings in shared memory.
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

echo "verify: Nasdaq Stock Market Production — system, 30 components, ${seconds}s"

# The venue runs on a copy of its simulator.ini made for the check.
# Its trading day is the startup run's, a second a turn, so a check of seconds sees it open: the
# seconds simulator.ini gives each change are a real day's minutes.
# It carries on a day it kept, and this is a check of a new one: its [restart] files are in a
# scratch directory of the check's own, so a day kept where it runs is left as it is.
# Its exchange state ([exchange-state]) is kept in that scratch directory too: the check is a first day, and
# an exchange state kept where it runs is neither taken back nor added to.
scratch="$(mktemp -d)"
sed -e '/^\[schedule\]/,/^\[/ s|^preopen = .*|preopen = 0|' \
    -e '/^\[schedule\]/,/^\[/ s|^halt-zxzzt = .*|halt-zxzzt = 0|' \
    -e '/^\[schedule\]/,/^\[/ s|^openinglockin = .*|openinglockin = 2|' \
    -e '/^\[schedule\]/,/^\[/ s|^openinglockout = .*|openinglockout = 3|' \
    -e '/^\[schedule\]/,/^\[/ s|^openinglate = .*|openinglate = 4|' \
    -e '/^\[schedule\]/,/^\[/ s|^open = .*|open = 4|' \
    -e '/^\[schedule\]/,/^\[/ s|^postpone-zxzzt = .*|postpone-zxzzt = 5|' \
    -e '/^\[schedule\]/,/^\[/ s|^halt-zwzzt = .*|halt-zwzzt = 5|' \
    -e '/^\[schedule\]/,/^\[/ s|^resume-zwzzt = .*|resume-zwzzt = 7|' \
    -e '/^\[schedule\]/,/^\[/ s|^quote-zxzzt = .*|quote-zxzzt = 7|' \
    -e '/^\[schedule\]/,/^\[/ s|^resume-zxzzt = .*|resume-zxzzt = 8|' \
    -e '/^\[schedule\]/,/^\[/ s|^halt = .*|halt = 8|' \
    -e '/^\[schedule\]/,/^\[/ s|^quote = .*|quote = 9|' \
    -e '/^\[schedule\]/,/^\[/ s|^resume = .*|resume = 10|' \
    -e '/^\[schedule\]/,/^\[/ s|^preclose = .*|preclose = 14|' \
    -e '/^\[schedule\]/,/^\[/ s|^closinglockout = .*|closinglockout = 16|' \
    -e '/^\[schedule\]/,/^\[/ s|^closingfreeze = .*|closingfreeze = 17|' \
    -e '/^\[schedule\]/,/^\[/ s|^close = .*|close = 18|' \
    -e '/^\[schedule\]/,/^\[/ s|^extendedtradingcloseend = .*|extendedtradingcloseend = 19|' \
    -e '/^\[schedule\]/,/^\[/ s|^end = .*|end = 20|' \
    -e '/^\[restart\]/,/^\[/ s|^\([a-z]*\) = .*|\1 = '"$scratch"'/\1|' \
    -e '/^\[exchange-state\]/,/^\[/ s|^directory = .*|directory = '"$scratch"'/exchange-state|' \
    "$here/../simulator.ini" > "$scratch/simulator.ini"

# The rings this check makes are named for it alone, so it counts only its own as left behind.
export SIM_RING_PREFIX="nasdaq_verify_$$_"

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
    for _ in $(seq 1 3720); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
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
for _ in $(seq 1 3720); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
sleep 1

boarda_trades=$(number "nasdaq-boarda: stopped" 1)
boarda_events=$(number "nasdaq-boarda: stopped" 2)
boardb_trades=$(number "nasdaq-boardb: stopped" 1)
boardb_events=$(number "nasdaq-boardb: stopped" 2)
trades=$(( ${boarda_trades:-0} + ${boardb_trades:-0} ))
events=$(( ${boarda_events:-0} + ${boardb_events:-0} ))
outbound_passed=$(number "nasdaq-outbound: stopped" 1)
outbound_told=$(number "nasdaq-outbound: stopped" 2)
totalview_told=$(number "nasdaq-outbound: wrote to totalview" 1)
totalview_read=$(number "nasdaq-totalview: stopped" 1)
totalview_published=$(number "nasdaq-totalview: stopped" 2)
glimpse_held=$(number "nasdaq-glimpse: stopped" 1)
totalviewtcp_held=$(number "nasdaq-totalviewtcp: stopped" 1)
totalviewrerequest_held=$(number "nasdaq-totalviewrerequest: stopped" 1)
makerbasic_entered=$(number "nasdaq-makerbasic: stopped" 1)
takerbasic_entered=$(number "nasdaq-takerbasic: stopped" 1)
makersecond_entered=$(number "nasdaq-makersecond: stopped" 1)
takersecond_entered=$(number "nasdaq-takersecond: stopped" 1)
fixmaker_entered=$(number "nasdaq-fixmaker: stopped" 1)
fixtaker_entered=$(number "nasdaq-fixtaker: stopped" 1)
echo "verify: what the venue did"
same "the venue stayed up until it was asked to stop" "$ran" yes
quiet "stopped on its own" "no component stopped on its own"
quiet "launch: killed" "every component stopped when asked, without being killed"
said "launch: down" "the launcher brought it down in order"
said "nasdaq-gatewaymakerbasic: stopped" "gatewaymakerbasic ran and stopped cleanly"
said "nasdaq-gatewaytakerbasic: stopped" "gatewaytakerbasic ran and stopped cleanly"
said "nasdaq-gatewayreplay: stopped" "gatewayreplay ran and stopped cleanly"
said "nasdaq-gatewayrequests: stopped" "gatewayrequests ran and stopped cleanly"
said "nasdaq-gatewaymakersecond: stopped" "gatewaymakersecond ran and stopped cleanly"
said "nasdaq-gatewaytakersecond: stopped" "gatewaytakersecond ran and stopped cleanly"
said "nasdaq-gatewayfixmaker: stopped" "gatewayfixmaker ran and stopped cleanly"
said "nasdaq-gatewayfixtaker: stopped" "gatewayfixtaker ran and stopped cleanly"
said "nasdaq-gatewayfixmakerorders: stopped" "gatewayfixmakerorders ran and stopped cleanly"
said "nasdaq-gatewayfixtakerorders: stopped" "gatewayfixtakerorders ran and stopped cleanly"
said "nasdaq-boarda: stopped" "boarda ran and stopped cleanly"
said "nasdaq-boardb: stopped" "boardb ran and stopped cleanly"
said "nasdaq-outbound: stopped" "outbound ran and stopped cleanly"
said "nasdaq-sequencera: stopped" "sequencera ran and stopped cleanly"
said "nasdaq-sequencerb: stopped" "sequencerb ran and stopped cleanly"
said "nasdaq-store: stopped" "store ran and stopped cleanly"
said "nasdaq-exchangestate: stopped" "exchangestate ran and stopped cleanly"
said "nasdaq-operations: stopped" "operations ran and stopped cleanly"
said "nasdaq-totalview: stopped" "totalview ran and stopped cleanly"
said "nasdaq-glimpse: stopped" "glimpse ran and stopped cleanly"
said "nasdaq-totalviewtcp: stopped" "totalviewtcp ran and stopped cleanly"
said "nasdaq-totalviewrerequest: stopped" "totalviewrerequest ran and stopped cleanly"
said "nasdaq-makerbasic: stopped" "makerbasic ran and stopped cleanly"
said "nasdaq-takerbasic: stopped" "takerbasic ran and stopped cleanly"
said "nasdaq-replay: stopped" "replay ran and stopped cleanly"
said "nasdaq-requests: stopped" "requests ran and stopped cleanly"
said "nasdaq-makersecond: stopped" "makersecond ran and stopped cleanly"
said "nasdaq-takersecond: stopped" "takersecond ran and stopped cleanly"
said "nasdaq-fixmaker: stopped" "fixmaker ran and stopped cleanly"
said "nasdaq-fixtaker: stopped" "fixtaker ran and stopped cleanly"
echo "verify: what it carried"
atleast "the engine matched trades" "$trades" 1
atleast "the engine emitted events" "$events" 1
echo "verify: boarda matched ${boarda_trades:-0} trades, emitted ${boarda_events:-0} events"
echo "verify: boardb matched ${boardb_trades:-0} trades, emitted ${boardb_events:-0} events"
same "the outbound sequencer passed on what the engines emitted" "$outbound_passed" "$events"
same "totalview read what the outbound sequencer wrote to it" "$totalview_read" "$totalview_told"
same "glimpse holds what totalview published" "$glimpse_held" "$totalview_published"
same "totalviewtcp holds what totalview published" "$totalviewtcp_held" "$totalview_published"
same "totalviewrerequest holds what totalview published" "$totalviewrerequest_held" "$totalview_published"
atleast "makerbasic entered orders" "$makerbasic_entered" 1
atleast "takerbasic entered orders" "$takerbasic_entered" 1
atleast "makersecond entered orders" "$makersecond_entered" 1
atleast "takersecond entered orders" "$takersecond_entered" 1
atleast "fixmaker entered orders" "$fixmaker_entered" 1
atleast "fixtaker entered orders" "$fixtaker_entered" 1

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