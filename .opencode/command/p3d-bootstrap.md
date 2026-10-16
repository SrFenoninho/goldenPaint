---
description: Fase 0, verifica o ambiente, extrai o pacote x64 e gera o inventário
agent: p3d-lead
---

Estado do REA neste sistema:

!`npx -y rea-agents@latest doctor --json 2>&1 | head -c 4000`

Existência do pacote:

!`ls -l input/D.zip 2>&1`

Executa a fase 0.

1. Se `input/D.zip` não existir ou o `doctor` indicar provider em falta, pára e diz o que falta e como resolver.
2. Cria `analysis/`, `work/`, `specs/` e `src/` se não existirem, e `analysis/STATE.md` com a fase 0 em curso.
3. Delega ao `p3d-analyst` a skill `p3d-package-recon` para extrair só a pasta x64, calcular hashes e escrever `analysis/inventory.md`.
4. Confronta o inventário com `docs/target-inventory.md` e regista diferenças.
5. Atualiza `analysis/STATE.md` e responde com o estado, as diferenças encontradas e o primeiro passo da fase 1.

$ARGUMENTS
