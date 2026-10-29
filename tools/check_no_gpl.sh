#!/usr/bin/env bash
set -euo pipefail

output=$(git grep -nIw -E "GPL|LGPL" -- src ':!*.svg' ':!**/LICENSE' ':!**/NOTICE' || true)

if [ -n "$output" ]; then
    echo "FALHA: Ocorrencias de GPL/LGPL encontradas em src:"
    echo "$output"
    exit 1
fi

echo "SUCESSO: Zero ocorrencias de GPL/LGPL em src/."
exit 0
