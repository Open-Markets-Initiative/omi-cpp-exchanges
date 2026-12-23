#!/usr/bin/env bash
# Generated scenario EngineFailover of the Nasdaq Stock Market Production venue, case 5 of Replay.md.
#
# The primary engine of A dies mid-day and an operator switches its hot standby in: the venue's outputs carry on from the next one, none lost and none repeated.
#
# Usage: bash run.sh <build-directory> [seconds]
#
# Makes the image of the binaries in <build-directory> (../Dockerfile), brings the distributed venue up in containers
# (../../compose.yaml with compose.override.yaml beside this), does what the scenario does at the seconds it says after
# the venue is up, lets the day run to its last change and on (seconds: the last change of [schedule] and 20 more), stops
# the venue in order - what enters first, what tells last - and checks what it kept:
#   - each engine's sequencer's journal whole: places 1, 2, 3 ... none missing, none twice;
#   - the reference replay of those journals (nasdaq_reference) telling what the outbound sequencer told, byte for byte;
#   - no link losing a message, and every component it did not kill stopping cleanly;
#   - what the scenario's own steps say: each switch over made, and who was followed at the end.
# NOT CHECKED: the day's explicit end by its message, and TotalView and the order entries' sequenced messages byte for
# byte (they follow from the told stream). Exits non-zero if anything did not add up; every container it started is
# removed as it ends, and what the run kept is left in the directory it names.
set -u

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exchange="$(cd "$here/../../.." && pwd)"
build="$(cd "${1:?usage: bash run.sh <build-directory> [seconds]}" && pwd)" || exit 2
settings="$exchange/docker/simulator.ini"
last=$(awk -F'=' '/^\[schedule\]/ { inside = 1; next } /^\[/ { inside = 0 } inside && NF == 2 { gsub(/ /, "", $2); if ($2 + 0 > most) most = $2 + 0 } END { print most + 0 }' "$settings")
seconds="${2:-$((last + 20))}"
project="nasdaq-enginefailover"
work="$(mktemp -d)"
case "$work" in /tmp/?*) ;; *) echo "scenario: no scratch directory" >&2; exit 1 ;; esac
pass=0
fail=0
killed=()

ok()  { pass=$((pass + 1)); echo "  ok    $1"; }
bad() { fail=$((fail + 1)); echo "  FAIL  $1"; }
said()  { if grep -q -- "$1" "$work/run.log"; then ok "$2"; else bad "$2 - nothing said '$1'"; fi; }
quiet() { if grep -q -- "$1" "$work/run.log"; then bad "$2 - $(grep -c -- "$1" "$work/run.log") line(s)"; else ok "$2"; fi; }

compose() { docker compose -p "$project" -f "$here/../../compose.yaml" -f "$here/compose.override.yaml" "$@"; }
down() { compose down --remove-orphans --volumes > /dev/null 2>&1; }
# The file a component keeps what the settings' [restart] key names in.
keep() { awk -F'=' -v key="$1" '/^\[restart\]/ { inside = 1; next } /^\[/ { inside = 0 } inside { name = $1; gsub(/ /, "", name); if (name == key) { file = $2; gsub(/ /, "", file); print file } }' "$settings"; }
trap down EXIT

echo "scenario EngineFailover: Nasdaq Stock Market Production, case 5, ${seconds}s, kept in $work"

# The image: the binaries built, the container's settings with the supervisor's port set, and the instruments file in
# /venue/instruments, which its settings name by that whole path: a relative one is read from where the build put the venue.
root="$work/image/rootfs"
mkdir -p "$root/venue/recordings" || exit 1
for component in gatewaymakerbasic gatewaytakerbasic gatewayreplay gatewayrequests gatewaymakersecond gatewaytakersecond gatewayfixmaker gatewayfixtaker gatewayfixmakerorders gatewayfixtakerorders boarda boardb outbound sequencera sequencerb store exchangestate standbya standbyb operations totalview glimpse totalviewtcp totalviewrerequest makerbasic takerbasic replay requests makersecond takersecond fixmaker fixtaker; do
    cp "$build/nasdaq_distributed_$component" "$root/venue/" || exit 1
done
awk -v port=23490 '/^\[supervisor\]/ { inside = 1; print; next } /^\[/ { inside = 0 } inside && /^ *port *=/ { print "port = " port; next } { print }' "$settings" > "$root/venue/simulator.ini"
instruments=$(awk -F'=' '/^\[instruments\]/ { inside = 1; next } /^\[/ { inside = 0 } inside && $1 ~ /^ *file *$/ { gsub(/ /, "", $2); print $2 }' "$settings")
if [ -n "$instruments" ]; then
    mkdir -p "$root/venue/instruments" && cp "$exchange/$instruments" "$root/venue/instruments/" || exit 1
    awk -v file="/venue/instruments/$(basename "$instruments")" '/^\[instruments\]/ { inside = 1; print; next } /^\[/ { inside = 0 } inside && /^ *file *=/ { print "file = " file; next } { print }' "$root/venue/simulator.ini" > "$root/venue/simulator.ini.new" && mv "$root/venue/simulator.ini.new" "$root/venue/simulator.ini" || exit 1
fi
cp "$here/../Dockerfile" "$work/image/Dockerfile" || exit 1
docker build -q -t nasdaq-scenario:latest "$work/image" > "$work/image.log" 2>&1 || { echo "scenario: the image was not made" >&2; cat "$work/image.log" >&2; exit 1; }

# The operator's Switch Over of the engine at a place, sent to market operations as its supervisor, inside its own
# container: a two-byte length, the type, the place; answered Asked or Refused.
switch_over() {
    local answer
    answer=$(compose exec -T operations bash -c "exec 3<>/dev/tcp/127.0.0.1/23490; printf '\\x02\\x00W\\x$(printf '%02x' "$1")' >&3; timeout 5 dd bs=16 count=1 status=none <&3 | od -An -tu1 -v" 2>&1 | tr -s ' \n' ' ')
    echo "scenario: market operations answered: $answer"
    case "$answer" in " 9 0 65 "*) return 0 ;; *) return 1 ;; esac
}

compose up -d --no-build > "$work/up.log" 2>&1 || { echo "scenario: the venue did not come up" >&2; cat "$work/up.log" >&2; exit 1; }
started=$(date +%s)
at()   { while [ "$(date +%s)" -lt $((started + $1)) ]; do sleep 1; done; }
step() { at "$1"; echo "scenario: $(($(date +%s) - started)) s: $2"; }

step 60 "kill boarda" && compose kill -s SIGKILL boarda > /dev/null && killed+=(boarda) || bad "Kill at 60 s was not done"
step 65 "switch over engine 1 (A)" && switch_over 1 || bad "SwitchOver at 65 s was not done"

at "$seconds"
echo "scenario: stopping the venue"
for component in makerbasic takerbasic replay requests makersecond takersecond fixmaker fixtaker gatewaymakerbasic gatewaytakerbasic gatewayreplay gatewayrequests gatewaymakersecond gatewaytakersecond gatewayfixmaker gatewayfixtaker gatewayfixmakerorders gatewayfixtakerorders store operations sequencera sequencerb boarda boardb standbya standbyb outbound exchangestate totalview glimpse totalviewtcp totalviewrerequest; do
    compose stop -t 30 "$component" > /dev/null 2>&1
done
compose logs --no-color > "$work/run.log" 2>&1

# What the run kept, beside each other.
compose cp sequencera:/venue/$(keep journal).sequencera "$work/" > /dev/null 2>&1
compose cp sequencerb:/venue/$(keep journal).sequencerb "$work/" > /dev/null 2>&1
compose cp outbound:/venue/$(keep outbound) "$work/" > /dev/null 2>&1
compose cp outbound:/venue/$(keep told) "$work/" > /dev/null 2>&1

"$build/nasdaq_reference" "$work" --config "$root/venue/simulator.ini" > "$work/reference.log" 2>&1
cat "$work/reference.log" >> "$work/run.log"

echo "scenario: what the run kept"
journals=$(grep -c 'REFERENCE JOURNAL WHOLE' "$work/reference.log")
if [ "$journals" = 2 ]; then ok "every engine's sequencer's journal is whole ($journals)"; else bad "$journals of 2 journals are whole"; fi
told="$work/$(basename "$(keep told)")"
if [ -s "$told" ] && cmp -s "$told" "$work/reference.told"; then
    ok "the reference replay told what the outbound sequencer told, byte for byte ($(stat -c %s "$told") bytes)"
else
    bad "the reference replay told otherwise: run $(stat -c %s "$told" 2>/dev/null || echo none) bytes, reference $(stat -c %s "$work/reference.told" 2>/dev/null || echo none); $(cmp "$told" "$work/reference.told" 2>&1 | head -1)"
fi
quiet "messages were lost" "no link lost a message"
quiet "OUTBOUND HELD\|OUTBOUND NOT CARRIED ON" "the outbound sequencer held nothing back at the end"
for component in gatewaymakerbasic gatewaytakerbasic gatewayreplay gatewayrequests gatewaymakersecond gatewaytakersecond gatewayfixmaker gatewayfixtaker gatewayfixmakerorders gatewayfixtakerorders boarda boardb outbound sequencera sequencerb store exchangestate standbya standbyb operations totalview glimpse totalviewtcp totalviewrerequest makerbasic takerbasic replay requests makersecond takersecond fixmaker fixtaker; do
    case " ${killed[*]} " in *" $component "*) continue ;; esac
    said "nasdaq-$component: stopped" "$component ran and stopped cleanly"
done
said "OUTBOUND SWITCHED: engine 1 " "the outbound sequencer switched engine 1's publisher"
said "OUTBOUND FOLLOWED: engine 1 passed on [0-9]* outputs, from its standby" "engine 1's outputs were passed on from its standby at the end"

echo "scenario EngineFailover: $pass ok, $fail failed (kept in $work)"
[ "$fail" -eq 0 ]