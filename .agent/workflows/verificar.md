---
description: Verifica uma implementação contra os critérios de aceitação da sua spec
mode: subagent
temperature: 0.1
---

Neste comando, só verificas. Não corriges o código de aplicação e nunca usas as ferramentas do servidor MCP `rea`.

## Spec a verificar

$ARGUMENTS

## Passos

1. Carrega a skill `p3d-differential-testing`.
2. Trabalha numa cópia limpa da branch, feita com `git clone --branch <branch> <repositório> <destino>`.
3. Extrai os critérios de aceitação da spec e liga cada um a um ou mais testes em `tests/`. Se faltar teste, escreve-o em `tests/`.
4. Compila e corre a suite. Para compilar, corre `cmake -S . -B build` e depois `cmake --build build -j`. Para correr, `ctest --test-dir build --output-on-failure`.
5. Se um valor esperado de um teste vier da saída da própria implementação, reporta o teste como inválido.
6. Procura pelo código o que o `docs/clean-room.md` proíbe: `FUN_`, `DAT_`, `local_`, `param_` e endereços do binário.
7. Confirma a separação de camadas: `src/core/` sem Qt nem cabeçalhos de plataforma.

## Relatório

Tabela por critério com `passa`, `falha` ou `não testável`, o motivo de cada `não testável` e a referência ao teste. Fecha com a decisão: o marco avança ou não, e o que bloqueia. Os defeitos vão por ordem de gravidade, e um defeito grave bloqueia a fusão.