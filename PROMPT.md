# Prompt principal

Abre o OpenCode na raiz do projeto, escolhe o agente `p3d-lead` e cola o bloco abaixo como primeira mensagem. Se a sessão for interrompida, escreve apenas `retoma a partir de analysis/STATE.md`.

---

## Objetivo

Constrói uma aplicação nativa para Linux que reproduza o comportamento do Paint 3D (pacote `Microsoft.MSPaint` 6.2405.19017.0, x64). A fonte é o pacote em `input/D.zip`, estudado por engenharia reversa estática com o REA (servidor MCP `rea`). O código novo é escrito de raiz a partir de especificações em prosa. Não copies código decompilado nem assets da Microsoft.

## O que já se sabe

Lê `docs/target-inventory.md`. Em resumo: UWP em C++/CX, x64, com motor em `FreshPaint.Model.CX.dll` (22 MB, RTTI abundante, transcoders de OBJ, FBX, 3MF, STL, PLY, GLTF, GLB, textura e BXF), view models em `PaintStudio.ViewModel.dll`, controlos em `PaintStudio.ViewElements.dll` e a API entre camadas descrita nos `.winmd`. Os stickers `.dxt` são DDS DXT5 de 512 por 512.

## Método

1. Trabalha com quatro agentes. `p3d-analyst` é o único que usa o REA e lê o original. `p3d-builder` só lê `specs/`. `p3d-verifier` corre testes. Tu, `p3d-lead`, coordenas e revês.
2. A única ponte entre análise e código são as specs em `specs/`, escritas em prosa, com evidência `EV-nnnn` e etiquetas `OBSERVADO`, `INFERIDO` ou `DESCONHECIDO`.
3. Cada tarefa começa por uma pergunta pequena e termina com uma spec aprovada, código com testes e relatório do verifier.
4. Regista o progresso em `analysis/STATE.md` no fim de cada tarefa.
5. Aplica a ordem das sete perguntas de `AGENTS.md` antes de qualquer código.

## Fases e critérios de saída

Fase 0, preparação. `rea doctor` sem erros para o provider escolhido, pacote x64 extraído em `work/extracted/`, `analysis/inventory.md` e `analysis/hashes.txt` escritos, diferenças face a `docs/target-inventory.md` registadas.

Fase 1, API. Há `specs/api/` para `CoreEngine`, `PaintStudio.ViewModel`, `PaintStudio.ViewElements` e `PaintStudio`, com cada tipo marcado `núcleo`, `UI` ou `fora de âmbito`. A regra de vtable ficou confirmada numa interface real com um `EV`.

Fase 2, formatos. Para DDS de sticker, GLB, glTF, OBJ com MTL, STL, PLY e 3MF existe spec, leitor, escritor e teste de ida e volta que passa. Para FBX há decisão registada (biblioteca ou limitação). `BXF` e o formato de projeto têm spec completa ou um `DESCONHECIDO` com o que se tentou.

Fase 3, núcleo. A aplicação, ainda sem UI final, abre um modelo suportado, orbita a câmara, aplica uma operação com desfazer e refazer, guarda e reabre. Tudo coberto por testes do núcleo.

Fase 4, ferramentas. Uma spec, uma implementação e um relatório por ferramenta, nesta ordem: Unipulator, stickers, doodle 3D (plano e arredondado), texto 3D, iluminação e filtros, Magic Select. Para Magic Select, regista primeiro em ADR se o algoritmo foi recuperado ou se se usa uma alternativa aberta.

Fase 5, interface. Janela principal, menu de ficheiro, painel de ferramentas, dial e centro de saída em QML, com os fluxos descritos nas specs e capturas de ecrã em modo offscreen.

Fase 6, entrega. Exportação de vídeo, empacotamento Flatpak, README do projeto, licença escolhida e lista de assets próprios.

## Regras que não se negociam

- Não executes os binários do alvo e não contornes assinaturas, licenças ou proteções.
- Nenhuma spec nem ficheiro de `src/` contém saída de decompilador, nomes `FUN_`, `DAT_`, `local_` ou `param_`, nem assets e strings da Microsoft.
- Fora de âmbito: início de sessão Microsoft, comunidade online, telemetria, experimentação e publicação na Store.
- Uma lacuna fica `DESCONHECIDO`. Não preenchas com palpites.
- Os nomes das tools do REA vêm da lista real do MCP.

## Condições de paragem

Pára e pergunta quando faltar uma ferramenta ou licença sem alternativa descrita, quando uma decisão tiver impacto legal ou de licença, quando a evidência não decidir entre duas specs, ou quando uma resposta só puder vir de ficheiros de referência do Paint 3D original.

## Primeiro passo

Corre `/p3d-bootstrap` e responde com o estado do ambiente, as diferenças face a `docs/target-inventory.md` e o plano da fase 1.
