---
description: Fases 0 e 1, verifica o ambiente, extrai o pacote x64 e gera o inventário
mode: primary
temperature: 0.1
---

Neste comando, só executas a preparação do ambiente e não analisas binários. Para a análise, delega ao papel analista.

## Estado do REA neste sistema

Corre o comando `npx -y rea-agents@latest doctor --json` e guarda os primeiros 4000 caracteres. Confirma também se `input/D.zip` existe.

## Passos

1. Se `input/D.zip` não existir, ou se o `doctor` indicar provider em falta, pára e diz o que falta e como resolver.
2. Garante que `analysis/`, `work/`, `specs/`, `src/` e `tests/` existem.
3. Delega ao papel analista a extração do pacote, com a skill `p3d-package-recon`: só a pasta x64, os hashes, e `analysis/inventory.md`.
4. Delega ao papel analista a leitura dos `.winmd`, com a skill `p3d-winrt-metadata`, e as specs de `specs/api/` com cada tipo marcado `núcleo`, `UI` ou `fora de âmbito`.
5. Confirma a regra de vtable numa interface real, com uma `EV`.
6. Atualiza `analysis/STATE.md` e responde com o estado, as diferenças face a `docs/target-inventory.md` e o primeiro passo.

## Nota

Esta fase já foi feita em 2026-10-16. Se `analysis/inventory.md` e as specs de API já existirem, não repitas: lê e diz em que ponto está.

Pergunta: $ARGUMENTS