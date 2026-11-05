# Marcos do golden_paint

Cada critério é testável por um teste automático (T) ou por uma verificação manual com passos fixos (M). Um valor que dependa do Paint 3D fica "a confirmar" até haver spec com EV ou captura em `docs/capturas.md`.

## M1. Tela e ferramentas básicas

1. (M) A aplicação abre uma janela com uma tela branca em Linux e em Windows, compilada pela integração contínua nos dois.
2. (T) Uma tela nova tem as dimensões por omissão. Valor: a confirmar.
3. (T) O zoom muda a escala de visualização sem alterar os pixéis do documento. Limites mínimo e máximo e passo: a confirmar.
4. (M) O deslocamento move a vista com a roda, com barras e com arrasto. O documento não muda.
5. (T) Um traço do pincel simples entre dois pontos pinta os pixéis do segmento com a cor e a espessura escolhidas, e não pinta fora da envolvente do traço.
6. (T) A borracha repõe os pixéis na cor de fundo da tela (a limpeza para transparente com alfa 0 transita para o M2 com as camadas).
7. (T) O balde preenche a região conexa de cor igual à do ponto clicado, com vizinhança e tolerância a confirmar, e não passa fronteiras de outra cor.
8. (T) O conta-gotas devolve a cor RGBA exata do pixel clicado e torna-a a cor ativa.
9. (T) Desfazer repõe o documento, byte a byte, no estado anterior a cada operação. Refazer volta ao estado seguinte. Uma operação nova limpa o refazer. Profundidade: a confirmar.
10. (T) Abrir e guardar PNG preserva os pixéis e a alfa em ida e volta.
11. (T) Guardar JPG produz um ficheiro que um descodificador externo abre com as mesmas dimensões. Abrir JPG dá as mesmas dimensões e cores dentro da tolerância de compressão.
12. (T) `libgolden` compila e passa os testes sem Qt instalado.

## M2. Camadas (Fechado)

Marco concluído e validado em 2026-10-25 com a etiqueta `m2`. Todos os critérios automatizados com 100 % de aprovação em compilações de depuração e de lançamento.

| Critério | Descrição | Estado | Teste de cobertura |
| --- | --- | --- | --- |
| 1 | Criar camada acima da ativa, transparente, teto de 1 GiB e limite de 64 camadas | Fechado (T) | `tests/test_layers.cpp` |
| 2 | Apagar remove camada ativa; documento mantém sempre pelo menos uma camada | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 3 | Reordenar altera ordem de composição e resultado composto | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 4 | Camada invisível não contribui para o resultado composto | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 5 | Opacidade multiplica canal alfa na composição (0 a 100 %) | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 6 | Seis modos de mistura suportados conformes com fórmulas de referência | Fechado (T) | `tests/test_layers.cpp` |
| 7 | Fundir camada com a inferior preserva resultado composto anterior | Fechado (T) | `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 8 | Guardar e abrir .ora preserva atributos, píxeis e mimetype não comprimido | Fechado (T) | `tests/test_ora_io.cpp`, `tests/test_app_offscreen.cpp` |
| 9 | Validador independente Python valida conformidade formal e leitura externa | Fechado (T) | `tests/test_ora_cross.cpp`, `tests/test_ora_hostile.cpp`, `tools/ora_check.py`, `tools/ora_make.py` |
| 10 | Desfazer e refazer cobrem todas as operações de camada | Fechado (T) | `tests/test_undo.cpp`, `tests/test_layers.cpp`, `tests/test_ui_layers.cpp` |
| 11 | Borracha apaga para transparente (alfa 0); primeira camada é branca e opaca | Fechado (T) | `tests/test_eraser.cpp`, `tests/test_layers.cpp` |
| 12 | Balde preenche camada ativa e conta-gotas recolhe da composição visível | Fechado (T) | `tests/test_flood_fill.cpp`, `tests/test_eyedropper.cpp` |
| 13 | Testes automatizados com macro CHECK e eventos reais, 100 % aprovados | Fechado (T) | 16 suítes em `tests/`, eventos reais em interface |
| 14 | Composição em cache atualiza incrementalmente por região | Fechado (T) | `tests/test_layers.cpp` |

Critérios em falta transferidos para M3: nenhum.

## M3. Aspeto e ferramentas do Paint 3D (Fechado)

Marco concluído e validado em 2026-10-29 com a etiqueta `m3`. Todos os critérios automatizados com 100 % de aprovação nas 28 suítes de testes em compilações Debug, Release e Sanitizers (ASan/UBSan com `-j2`), 0 sobreviventes na bateria de 27 mutações integrais e auditoria clean-room sem assets da Microsoft ou referências GPL em `src/`.

| Critério | Descrição | Estado | Teste de cobertura |
| --- | --- | --- | --- |
| 1 | 8 tipos de pincéis do original com libmypaint e motores procedimentais | Fechado (T) | `tests/test_brushes.cpp`, `tests/test_mypaint_brushes.cpp`, `tests/test_brushes_verifier.cpp` |
| 2 | Grelha de ferramentas de arte, parâmetros de espessura e opacidade | Fechado (T) | `tests/test_ui_tools.cpp`, `tests/test_icons.cpp` |
| 3 | Transformações da tela: rotações de 90 graus, inversões e fundo transparente | Fechado (T) | `tests/test_canvas_transform.cpp`, `tests/test_crop_resample.cpp` |
| 4 | Seleção retangular e laço livre com máscara de polígono PlutoVG | Fechado (T) | `tests/test_selection.cpp`, `tests/test_shapes_lasso.cpp` |
| 5 | Recorte interativo de tela com 8 alças e reamostragem bilinear | Fechado (T) | `tests/test_crop_resample.cpp` |
| 6 | Texto 2D com quebra automática, fontes do sistema, estilos e fundo opaco | Fechado (T) | `tests/test_text_tool.cpp` |
| 7 | Formas 2D com PlutoVG (retas, curvas, círculos, polígonos) e preenchimento | Fechado (T) | `tests/test_shapes_lasso.cpp` |
| 8 | Autocolantes 2D, 6 texturas procedimentais e inserção de imagem (PNG/JPG/SVG) | Fechado (T) | `tests/test_stickers.cpp` |
| 9 | 16 filtros cromáticos 2D W3C com intensidade e pré-visualização não destrutiva | Fechado (T) | `tests/test_effects_topbar.cpp` |
| 10 | Navegação superior completa com 7 separadores e barra de 64 px | Fechado (T) | `tests/test_effects_topbar.cpp`, `tests/test_icons.cpp` |
| 11 | Suíte de testes com 28 executáveis 100 % verdes em Debug, Release e Sanitizers | Fechado (T) | 28 suítes completas em `tests/` |
| 12 | Bateria de 27 mutações completas com 0 sobreviventes | Fechado (T) | `tools/run_mutations_m3_complete.py` |
| 13 | Interoperabilidade .ora e integridade contra ficheiros hostis | Fechado (T) | `tests/test_ora_io.cpp`, `tests/test_ora_cross.cpp`, `tests/test_ora_hostile.cpp`, `tools/ora_check.py` |

Critérios em falta transferidos para M4: nenhum.

## M4. Empacotamento (Fechado)

Marco concluído e validado em 2026-11-05 com as etiquetas `m4` e `v1.0.0`. Inclui empacotamento completo para Linux (Flatpak) e Windows (NSIS e ZIP), licenciamento MIT oficial e paridade determinística de arte de píxeis ao estilo Aseprite na `libgolden` e na interface Qt Quick, com 100 % de aprovação nas 31 suítes de testes (Debug, Release e Sanitizers) e 27 mutações mortas.

| Critério | Descrição | Estado | Teste e artefacto de cobertura |
| --- | --- | --- | --- |
| 1 | Pacote Flatpak com manifesto completo (`org.kde.Platform` 6.7), ícone SVG, entrada Desktop e metadados AppStream | Fechado (T) | `tools/packaging/flatpak/io.github.golden_paint.GoldenPaint.yml`, `tools/packaging/linux/`, `tests/test_aseprite_parity.cpp` |
| 2 | Instalador Windows NSIS com desinstalador, atalho no menu Iniciar e arquivo portátil ZIP via CPack e `windeployqt` | Fechado (T) | `CMakeLists.txt`, `.github/workflows/release.yml`, `tests/test_aseprite_parity.cpp` |
| 3 | Licença MIT oficial na raiz e instalada nos pacotes ao lado de `THIRD_PARTY` | Fechado (T) | `LICENSE`, `THIRD_PARTY`, `CMakeLists.txt`, `tests/test_aseprite_parity.cpp` |
| 4 | Repositório público restrito às pastas `specs/`, `src/`, `tests/`, `docs/` e `tools/` sem assets do alvo | Fechado (T) | `tools/check_no_assets_committed.py`, `tools/check_no_gpl.sh` |
| 5 | Integração contínua de lançamento produz Flatpak Linux e pacotes Windows a partir de etiquetas `v*` | Fechado (T) | `.github/workflows/release.yml`, `tests/test_aseprite_parity.cpp` |
| 6 | Paridade determinística de arte de píxeis (filtro Pixel-Perfect em L, Simple Ink sem dupla sobreposição, borracha inteira, balde com tolerância e modo global, laço binário, escala por vizinho mais próximo, formas inteiras e atalhos rápidos) | Fechado (T) | `specs/adr/0007-ferramentas-pixel-estilo-aseprite.md`, `docs/tarefas/m4-final.md`, `tests/test_aseprite_parity.cpp`, `tests/test_mega_verifier.cpp` |

Critérios em falta: nenhum.

## Depois

Funcionalidades novas, sem prazo. Cada uma entra com critérios próprios antes de ser implementada.
