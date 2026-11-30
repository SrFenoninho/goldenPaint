#!/usr/bin/env bash
set -euo pipefail

output=$(git grep -nIw -E "GPL|LGPL" -- src ':!*.svg' ':!**/LICENSE' ':!**/NOTICE' || true)

if [ -n "$output" ]; then
    echo "FAIL: GPL/LGPL references found in src:"
    echo "$output"
    exit 1
fi

echo "PASS: Zero GPL/LGPL references in src/."
exit 0
