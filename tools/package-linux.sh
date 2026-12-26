#!/usr/bin/env bash
# Build the standalone development version of the ramp with the installed engine.
set -euo pipefail

root=$(cd -- "$(dirname -- "$0")/.." && pwd)
project="$root/Nachtschicht/Nachtschicht.uproject"
uat="${UE_ROOT:-$HOME/UnrealEngine}/Engine/Build/BatchFiles/RunUAT.sh"

if (( $# > 1 )); then
    echo "Usage: $0 [new-output-directory]" >&2
    exit 2
fi
if [[ ${1:-} == --help ]]; then
    echo "Usage: $0 [new-output-directory]"
    echo "Default: a new timestamped folder in /mnt/data_ssd/Unreal/Builds"
    exit 0
fi
if [[ ! -x "$uat" ]]; then
    echo "Unreal AutomationTool missing. Set UE_ROOT to your Unreal Engine installation." >&2
    exit 1
fi
if (( $# == 0 )); then
    if ! mountpoint -q /mnt/data_ssd; then
        echo "Mount /mnt/data_ssd or pass an output directory." >&2
        exit 1
    fi
    output="/mnt/data_ssd/Unreal/Builds/Nachtschicht-$(date +%Y%m%d-%H%M%S)"
else
    output=$(realpath -m -- "$1")
fi

# UAT may replace files when archiving. Reserve a fresh directory for each run.
mkdir -p -- "$(dirname -- "$output")"
mkdir -- "$output"
"$uat" BuildCookRun -project="$project" -platform=Linux -clientconfig=Development \
    -nop4 -unattended -utf8output -build -cook -map=/Game/Maps/L_Rampe \
    -stage -pak -iostore -nodebuginfo -archive -archivedirectory="$output" \
    -ubtargs="-NoUBA -MaxParallelActions=8"

launcher="$output/Linux/Nachtschicht.sh"
test -f "$launcher"
chmod +x "$launcher"
printf '\nStart with %q\n' "$launcher"
