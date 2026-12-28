#!/usr/bin/env bash
# Only package the committed source tree. Never archive the working directory.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
git diff --quiet HEAD -- || { echo 'Commit tracked changes before packaging.' >&2; exit 1; }
python3 scripts/check.py
bash build/build.sh --test
mkdir -p dist
name=VI-Auto-Drive-Community
git archive --format=zip --prefix="$name/" -o "dist/$name.zip" HEAD
(cd dist && sha256sum "$name.zip" > SHA256SUMS)
