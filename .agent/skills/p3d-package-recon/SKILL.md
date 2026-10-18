---
name: p3d-package-recon
description: Inventário e extração do pacote MSIX do Paint 3D (D.zip) em Linux, com hashes, leitura do AppxManifest e classificação de assets. Usar na fase 0 ou sempre que for preciso localizar um ficheiro do pacote.
compatibility: opencode
---

# Reconhecimento do pacote

## Quando usar

Na fase 0, e depois sempre que uma pergunta comece por "onde está" ou "o que contém" no pacote.

## Passos

1. Lista o zip sem extrair tudo: `unzip -l input/D.zip`. O bundle traz as variantes ARM, Win32 e x64. Só interessa a pasta `PaintStudio.View_*_x64/`.
2. Extrai apenas essa pasta para `work/extracted/`: `unzip -q input/D.zip 'Microsoft.MSPaint_*/PaintStudio.View_*_x64/*' -d work/extracted`.
3. Calcula `sha256sum` de todos os ficheiros extraídos e guarda em `analysis/hashes.txt`. Os hashes entram no ledger como identificação do alvo.
4. Lê `AppxManifest.xml` e regista em `analysis/inventory.md`: identidade, dependências, capacidades, executável, ponto de entrada e a tabela `ActivatableClass` para DLL.
5. Compara com `docs/target-inventory.md`. Qualquer diferença é um erro de um dos dois e resolve-se antes de continuar.
6. Classifica os assets em três grupos e escreve a tabela no inventário:
   - fixture local: usado só em testes, fica em `tests/golden/`;
   - substituir: precisa de equivalente próprio (fontes, ícones, stickers, logótipos, vídeos);
   - descartar: fora de âmbito (telemetria, início de sessão, comunidade, experimentação).
7. Para `resources.pri`, `.xbf` e `.winmd`, regista só o que existe e o tamanho. A leitura destes ficheiros pertence a outras skills.

## Ferramentas REA

Lista as tools do MCP `rea` e usa as de inventário de pacotes e recursos para confirmar contagens e digests. Descobre os nomes reais na lista. Se uma tool esperada não existir, regista a lacuna no `STATE.md` e usa `unzip`, `sha256sum` e `strings`.

## Saída

`analysis/inventory.md`, `analysis/hashes.txt` e a primeira entrada `EV` por ficheiro de interesse.

## Armadilhas

- Não instales nem executes o pacote. Os binários são Windows e ficam só para análise estática.
- Não alteres `AppxSignature.p7x` nem `AppxBlockMap.xml`.
- Os nomes de pasta do bundle contêm `_._`. Usa aspas em todos os caminhos.
