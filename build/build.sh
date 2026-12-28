#!/bin/bash
set -euo pipefail
if [[ $# -lt 1 || $# -gt 2 ]]; then
  echo "Usage: bash build/build.sh --test | INPUT.asi [OUTPUT.asi]" >&2
  exit 2
fi
if [[ $1 != --test ]]; then
  [[ -f "$1" ]] || { echo 'Missing original 1.1.0 file. See docs/BUILDING.md.' >&2; exit 2; }
  [[ $(sha256sum < "$1" | cut -d' ' -f1) == baab6564fbe0908198356bad6517feda1301213574f1d212e2b0892a417a70cd ]] || { echo 'Input must be the unmodified 1.1.0 ASI.' >&2; exit 2; }
  [[ $(g++ -dumpfullversion) == 14.2.0 && $(ld -v) == *" 2.44" ]] || { echo 'Use GCC 14.2.0 and GNU ld 2.44. See docs/BUILDING.md.' >&2; exit 2; }
fi
unset PYTHONOPTIMIZE
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
python3 -c 'import json; print(json.dumps(open("build/default.ini").read()))' > "$work/defaults.inc"
g++ -std=c++17 -Os -fno-shrink-wrap -fno-shrink-wrap-separate -Wall -Wextra -Werror -ffreestanding -fno-exceptions -fno-rtti -mabi=ms -mno-red-zone -maccumulate-outgoing-args -fno-stack-protector -fpie -fno-strict-aliasing -I"$work" -c source/adapter.cpp -o "$work/adapter.o"
ld -T build/layout.ld "$work/adapter.o" -o "$work/linked"
objcopy -O binary -j .adapter "$work/linked" "$work/code"
nm -S "$work/linked" > "$work/map"
g++ -std=c++17 -O2 tests/policy.cpp -o "$work/policy"
"$work/policy"
g++ -std=c++17 -O2 tests/integration.cpp -o "$work/integration"
args=()
for name in setup activate selectRoute traffic removed; do args+=("$(awk -v n="$name" '$4==n{print $1}' "$work/map")"); done
"$work/integration" "$work/code" "${args[@]}"
if [[ $1 == --test ]]; then exit 0; fi
output=${2:-out/VIAutoDrive.asi}
mkdir -p "$(dirname "$output")"
python3 build/pack.py "$1" "$work" "$work/candidate.asi"
python3 tests/verify.py "$1" "$work/candidate.asi"
python3 - "$work/candidate.asi" "$output" <<'COPY'
import pathlib, sys
source, dest = map(pathlib.Path, sys.argv[1:])
with dest.open("xb") as stream:
    stream.write(source.read_bytes())
COPY
if [[ $# == 1 ]]; then cp -n build/default.ini out/VIAutoDrive.ini; fi
sha256sum "$output"
