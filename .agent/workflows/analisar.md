---
description: Faz uma pergunta de análise ao papel analista e produz uma spec
mode: subagent
temperature: 0.1
---

Neste comando, só analisas o original e escreves evidência. Não escreves código da aplicação.

## Pergunta

$ARGUMENTS

## Passos

1. Carrega a skill que corresponde ao tema: `p3d-package-recon`, `p3d-winrt-metadata`, `p3d-native-analysis`, `p3d-format-recovery` ou `p3d-differential-testing`.
2. Uma pergunta só, formulada numa frase.
3. Todo o comando bash que use o REA começa por `source tools/rea-env.sh`.
4. Lista as ferramentas do MCP `rea` e usa os nomes reais. Não inventes nomes.
5. Cada facto vai para o ledger com o modelo de `docs/evidence-template.md`. A saída bruta vai para `analysis/raw/EV-nnnn.txt`, e o campo aponta para o ficheiro próprio.
6. A spec vai para `specs/` e cumpre a lista de `docs/clean-room.md`.
7. O que não conseguires medir fica `DESCONHECIDO`, com o que tentaste.
8. Corre os comandos de gate antes de devolver: `python3 tools/review_specs.py .`, `python3 tools/check_pt_accents.py .`, `python3 tools/check_no_foreign_chars.py .` e `python3 tools/check_evidence_selftests.py .`.

## Entrega

Responde com o caminho da spec, os `EV` criados e as perguntas que ficaram em aberto. Nada de excertos de decompilação na resposta. No máximo 15 linhas.