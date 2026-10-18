# Prompt principal

Abre o OpenCode na raiz do projeto, escolhe o agente `p3d-lead` e cola o bloco abaixo como primeira mensagem. Se a sessão for interrompida, escreve apenas `retoma a partir de analysis/STATE.md`.

---

## Objetivo

Constrói o `golden_paint`, um editor de imagem 2D com camadas de código aberto para Linux e Windows que reproduza o comportamento da tela 2D do Paint 3D (pacote `Microsoft.MSPaint` 6.2405.19017.0, x64). O 3D fica fora de âmbito. A fonte é o pacote em `input/D.zip`, estudado por engenharia reversa estática com o REA (servidor MCP `rea`). O código novo é escrito de raiz a partir de especificações em prosa. Não copies código decompilado nem assets da Microsoft.

O produto, o que fica fora de âmbito e os marcos estão em `docs/produto.md`. Este prompt é o ponto de entrada do processo, não a definição do produto.

## O que já se sabe

Lê `docs/target-inventory.md`. Em resumo: UWP em C++/CX, x64, com motor em `FreshPaint.Model.CX.dll` (22 MB, RTTI abundante), view models em `PaintStudio.ViewModel.dll`, controlos em `PaintStudio.ViewElements.dll` e a API entre camadas descrita nos `.winmd`. Os formatos 3D e cena do Paint 3D (GLB, 3MF, glTF, FBX, OBJ, STL, PLY) estão fora de âmbito e foram arquivados em `specs/arquivo/`.

## Método

1. Trabalha com quatro agentes. `p3d-analyst` é o único que usa o REA e lê o original. `p3d-builder` só lê `specs/`. `p3d-verifier` corre testes. Tu, `p3d-lead`, coordenas e revês.
2. A única ponte entre análise e código são as specs em `specs/`, escritas em prosa, com evidência `EV-nnnn` e etiquetas `OBSERVADO`, `INFERIDO` ou `DESCONHECIDO`.
3. Cada tarefa começa por uma pergunta pequena e termina com uma spec aprovada, código com testes e relatório do verifier.
4. Regista o progresso em `analysis/STATE.md` no fim de cada tarefa.
5. Aplica a ordem das sete perguntas de `AGENTS.md` antes de qualquer código.

## Fases e critérios de saída

As fases são as do produto, que são os marcos de `docs/produto.md`. Cada marco tem de satisfazer o critério antes de passar ao seguinte.

**M1, tela 2D.** Janela, tela, zoom e deslocamento, pincel simples, borracha, balde, conta-gotas, desfazer e refazer, abrir e guardar PNG e JPG.

**M2, camadas.** Criar, apagar, ordenar, visibilidade, opacidade, modos de mistura, fundir, guardar e abrir `.ora`.

**M3, aspeto e ferramentas do Paint 3D.** Pincéis do original, seleção, recorte e redimensionar tela, texto, stickers 2D com assets próprios, efeitos, interface ao estilo do original.

**M4, empacotamento.** Flatpak e instalador Windows, licença, publicação.

**Depois.** Funcionalidades novas, sem prazo.

**Fases do processo, já feitas.** Fase 0, preparação: pacote extraído, inventário e hashes escritos. Fase 1, API: `specs/api/` como referência (ViewModel para ferramentas). Fase 2, formatos: o 3D e formatos antigos arquivados em `specs/arquivo/`. O 3D (GLB, 3MF, glTF) fica fora de âmbito.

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
