#!/usr/bin/env bash
# Run serially. Concurrent clients would compete for the same GPU.
set -euo pipefail

if [[ $# != 1 || ! -x "$1/Linux/Nachtschicht.sh" ]]; then
    echo "Usage: $0 <packaged Linux development build directory>" >&2
    exit 2
fi

root=$(cd -- "$(dirname -- "$0")/.." && pwd)
mkdir -p "$root/Nachtschicht/Saved/Logs"
out=$(mktemp -d "$root/Nachtschicht/Saved/Logs/BreachLoad.XXXXXXXX")
echo "Logs in $out"

run_breach_load() {
    local name=$1 count=$2
    shift 2
    local log="$out/$name.log"
    echo "Running $name"
    if ! "$launcher" -RenderOffScreen -ResX=1440 -ResY=810 -unattended -nosound -noanalytics \
        -UseFixedTimeStep -fps=60 "-BreachLoad=$count" "$@" -forcelogflush \
        "-abslog=$log" '-ExecCmds=Automation RunTests Nachtschicht.Wall.Breaker;Quit' \
        > "$out/$name.stdout" 2>&1 ||
        ! grep -q 'Result={Success}.*Nachtschicht.Wall.Breaker' "$log"; then
        tail -n 25 "$out/$name.stdout" >&2
        return 1
    fi
    grep 'LogAutomationController: BreachLoad ' "$log"
}

launcher="$1/Linux/Nachtschicht.sh"
run_breach_load overview-0 0
run_breach_load overview-100 100
run_breach_load overview-300 300
run_breach_load follow-100 100 -BreachFollow
