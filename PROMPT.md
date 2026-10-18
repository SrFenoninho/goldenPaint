# Prompt principal

Abre o OpenCode na raiz do projeto, escolhe o agente `p3d-lead` e cola o bloco abaixo como primeira mensagem. Se a sessão for interrompida, escreve apenas `retoma a partir de analysis/STATE.md`.

---

## Objetivo

Constrói o `golden_paint`, um editor de imagem e cenas 3D de código aberto para Linux e Windows que reproduza o comportamento do Paint 3D (pacote `Microsoft.MSPaint` 6.2405.19017.0, x64). A fonte é o pacote em `input/D.zip`, estudado por engenharia reversa estática com o REA (servidor MCP `rea`). O código novo é escrito de raiz a partir de especificações em prosa. Não copies código decompilado nem assets da Microsoft.

O produto, o que fica fora de âmbito e os marcos estão em `docs/produto.md`. Este prompt é o ponto de entrada do processo, não a definição do produto.

## O que já se sabe

Lê `docs/target-inventory.md`. Em resumo: UWP em C++/CX, x64, com motor em `FreshPaint.Model.CX.dll` (22 MB, RTTI abundante, transcoders de OBJ, FBX, 3MF, STL, PLY, GLTF, GLB, textura e BXF), view models em `PaintStudio.ViewModel.dll`, controlos em `PaintStudio.ViewElements.dll` e a API entre camadas descrita nos `.winmd`. Os stickers `.dxt` são DDS DXT5 de 512 por 512.

## Método

1. Trabalha com quatro agentes. `p3d-analyst` é o único que usa o REA e lê o original. `p3d-builder` só lê `specs/`. `p3d-verifier` corre testes. Tu, `p3d-lead`, coordenas e revês.
2. A única ponte entre análise e código são as specs em `specs/`, escritas em prosa, com evidência `EV-nnnn` e etiquetas `OBSERVADO`, `INFERIDO` ou `DESCONHECIDO`.
3. Cada tarefa começa por uma pergunta pequena e termina com uma spec aprovada, código com testes e relatório do verifier.
4. Regista o progresso em `analysis/STATE.md` no fim de cada tarefa.
5. Aplica a ordem das sete perguntas de `AGENTS.md` antes de qualquer código.

## Fases e critérios de saída

As fases são as do produto, que são os marcos de `docs/produto.md`. Cada marco tem de satisfazer o critério antes de passar ao seguinte.

**M1, tela 2D.** A janela abre, a tela mostra, o pincel e a borracha pintam, o balde e o conta-gotas lêem cor, desfazer e refazer funcionam, e abrir e guardar PNG e JPG passa nos testes. Capturas de ecrã em modo offscreen, para comparar com o Windows.

**M2, camadas.** Criar, apagar, ordenar, visibilidade, opacidade, modos de mistura e fundir. O documento guarda e abre em `.ora` com a pilha inteira, e a ida e volta passa nos testes.

**M3, ferramentas 2D.** Os pincéis do original, seleção, Magic Select, texto, stickers 2D e efeitos. Uma spec, uma implementação e um relatório por ferramenta. Para Magic Select, ADR prévio sobre recuperar o algoritmo ou usar alternativa aberta.

**M4, cena 3D.** A cena é uma camada. Importar e exportar GLB e 3MF, câmara orbital, formas, manipulador, stickers 3D, doodle 3D, texto 3D e iluminação. Cada formato tem spec, leitor, escritor e teste de ida e volta.

**M5, entrega.** Flatpak e instalador Windows, licença escolhida, README e lista de assets próprios. O repositório público tem `specs/`, `src/`, `tests/`, `docs/` e `tools/`, nunca `analysis/`, `work/`, `input/` nem `tests/golden/`.

**Fases do processo, já feitas.** Fase 0, preparação: pacote extraído, inventário e hashes escritos. Fase 1, API: `specs/api/` com cada tipo marcado `núcleo`, `UI` ou `fora de âmbito`, e a regra de vtable confirmada numa interface real. Fase 2, formatos: o DDS de sticker está escrito e por fundir, o GLB tem spec, e o glTF e o GLB ficam para o M4.

## Regras que não se negociam

- Não executes os binários do alvo e não contornes assinaturas, licenças ou proteções.
- Nenhuma spec nem ficheiro de `src/` contém saída de decompilador, nomes `FUN_`, `DAT_`, `local_` ou `param_`, nem assets e strings da Microsoft.
- Fora de âmbito: início de sessão Microsoft, comunidade online, telemetria, experimentação e publicação na Store.
- Uma lacuna fica `DESCONHECIDO`. Não preenchas com palpites.
- Os nomes das tools do REA vêm da lista real do MCP.

## Condições de paragem

Pára e pergunta quando faltar uma ferramenta ou licença sem alternativa descrita, quando uma decisão tiver impacto legal ou de licença, quando a evidência não decidir entre duas specs, ou quando uma resposta só puder vir de ficheiros de referência do Paint 3D original.

## Primeiro passo

Lê `analysis/STATE.md` e responde com o estado, os pendentes por ordem e o próximo passo. A ambiente e o pacote já estão preparados, o bootstrap já foi feito.
