---
description: Implementa uma spec aprovada em src/ com testes, numa branch builder/
mode: subagent
temperature: 0.2
---

Neste comando, só implementas a partir das specs. Nunca usas as ferramentas do servidor MCP `rea` e nunca lês `analysis/`, `work/`, `input/` nem `tests/golden/`.

## Spec a implementar

$ARGUMENTS

## Passos

1. Lê a spec indicada e as specs de que ela depende.
2. Trabalha na pasta do clone do builder, nunca na raiz. Cria ou actualiza a branch `builder/<tarefa>`, a partir da `master` mais recente.
3. Escreve os testes a partir dos critérios de aceitação da spec, depois a implementação.
4. Compila e corre os testes. Para compilar, corre `cmake -S . -B build` e depois `cmake --build build -j`. Para correr, `ctest --test-dir build --output-on-failure`.
5. Corre também os comandos de gate sobre `src/` e `tests/`: `python3 tools/review_specs.py .`, `python3 tools/check_pt_accents.py .` e `python3 tools/check_no_foreign_chars.py .`.
6. Faz um commit na branch e publica-a no repositório principal, para o papel lead fazer a revisão e a fusão.

## Entrega

Devolve os ficheiros alterados, o nome da branch, o resultado dos testes e as dúvidas sobre a spec, se houver.