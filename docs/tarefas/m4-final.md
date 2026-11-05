# Tarefa M4-Final: Paridade determinística de Pixel Art e fecho do Marco M4 (v1.0.0)

Tarefa de conclusão do projeto `golden_paint`, reunindo a especificação e implementação limpa de ferramentas determinísticas de arte de píxeis na `libgolden` e na interface Qt Quick, o empacotamento multiplataforma para Linux (Flatpak) e Windows (instalador NSIS e arquivo portátil ZIP), a automação de lançamento em integração contínua e a oficialização da licença MIT para a versão `1.0.0`.

## 1. Âmbito da tarefa

- **Licenciamento e documentação arquitetural:**
  - Ficheiro `LICENSE` na raiz do repositório com o texto oficial da licença MIT (`Copyright (c) 2026 golden_paint contributors`).
  - Registo de decisão arquitetural `specs/adr/0007-ferramentas-pixel-estilo-aseprite.md` em conformidade estrita com o protocolo de sala limpa.
- **Motor determinístico na `libgolden` (`src/core/`):**
  - `Brush` (`PixelPen`): mistura Porter-Duff `src-over`, máscara de píxeis visitados por traço (`Simple Ink`), filtro `Pixel-Perfect` de remoção de cantos em L em tempo real para espessura 1 px e escolha entre ponta quadrada e circular inteira simétrica.
  - `Eraser`: modo discreto centrado na grelha inteira com reta de Bresenham quando `useMyPaint == false`.
  - `floodFill`: tolerância por canal (`0..255`) segundo a norma do máximo e modos contíguo (4-conexo com máscara `visited`) e global (`contiguous = false`).
  - `rasterizeLassoMask`: quantização binária `{0, 255}` sem meios-tons nas diagonais.
  - `Canvas::resample` e `LayerStack::resample`: opção `nearestNeighbor` por aritmética inteira exata.
  - `shapes`: opção `ShapeParams::pixelPerfect` com primitivas inteiras exatas para reta, retângulo e elipse de ponto médio e limiarização binária para as restantes geometrias.
- **Fluxo interativo na interface (`src/app/`):**
  - Borracha discreta ativa por omissão na aplicação (`m_eraser.setUseMyPaint(false)`).
  - Linha reta desde o último ponto pintado com `Shift+Clique Esquerdo` (`strokeLineFromLast`), conta-gotas instantâneo com `Alt+Clique Esquerdo` (`quickEyedropper`), borracha rápida reversível com `Botão Direito` (`startRightErase`, `continueRightErase`, `endRightErase`) e contorno de pré-visualização de píxel sob o cursor com zoom igual ou superior a `200 %`.
  - Atalhos rápidos de tecla única (`B`, `E`, `G`, `I`, `M`, `Q`, `[`, `]`) inibidos automaticamente durante edição de texto ou janelas modais (`isEditingText`).
  - Controlos dedicados nos painéis `BrushesPanel.qml`, `ShapesPanel.qml` e `CanvasPanel.qml`.
- **Empacotamento e distribuição (Marco M4):**
  - Regras `install()` e configuração `CPack` (NSIS e ZIP) em `CMakeLists.txt` com versão `1.0.0`.
  - Ícone vetorial original, entrada `.desktop`, metadados AppStream `.metainfo.xml` e manifesto Flatpak em `tools/packaging/`.
  - Fluxo `.github/workflows/release.yml` para construir os pacotes Linux Flatpak e Windows NSIS/ZIP a partir de etiquetas `v*` ou execução manual.

## 2. Casos limite obrigatórios

1. **Tolerância do balde sobre a própria cor de preenchimento:** quando `fillColor` dista menos que `tolerance` de `targetColor`, a máscara `visited` impede reprocessamento infinito e termina num único varrimento.
2. **Inversão de sentido num traço semitransparente da `PixelPen`:** passar duas vezes pelo mesmo píxel dentro do mesmo traço aplica a opacidade uma única vez.
3. **Proteção de atalhos de tecla única:** escrever letras como `b`, `e`, `g`, `i`, `m` ou `q` numa caixa de texto ativa ou num diálogo de ficheiro nunca altera a ferramenta selecionada.
4. **Higiene de diretórios de raiz:** todos os artefactos de empacotamento residem dentro de `tools/packaging/`, preservando apenas as pastas públicas autorizadas no topo do repositório.

## 3. Critérios de aceitação testáveis

1. (T) Num traço em escada `(10,10)->(11,10)->(11,11)->(12,11)->(12,12)` com `PixelPen` de 1 px e `pixelPerfect = true`, ficam pintados apenas `(10,10)`, `(11,11)` e `(12,12)`, enquanto `pixelPerfect = false` pinta os 5 píxeis.
2. (T) Um traço contínuo de `PixelPen` com opacidade `50 %` sobre branco que cruza ou inverte sobre píxeis já atingidos deposita valor uniforme (`RGB ~127, alfa 255`) sem escurecimento duplo.
3. (T) A borracha discreta de tamanho 3 centrada em `(50,50)` limpa exatamente os 9 píxeis `3x3` para `alfa = 0` e conserva intactos os 16 vizinhos imediatos com `alfa = 255`.
4. (T) `floodFill` com tolerância 10 respeita barreiras de diferença superior a 10 sem entrar em ciclo quando `fillColor` cai dentro da tolerância, e preenche ilhas desconexas quando `contiguous = false`.
5. (T) `rasterizeLassoMask` produz apenas entradas `0` ou `255`, e mover uma seleção em laço diagonal não deixa píxeis semitransparentes na origem.
6. (T) Reamostrar um padrão `2x2` de 4 cores para `6x6` com `nearestNeighbor = true` gera 4 blocos `3x3` apenas com as 4 cores originais exatas.
7. (T) As formas `Line`, `Rectangle` e `Ellipse` com `pixelPerfect = true` a `100 %` de opacidade não geram meios-tons de suavização e a elipse apresenta simetria nos 4 quadrantes.
8. (T) Eventos reais `QTest` em `Main.qml` validam `Shift+Clique`, `Alt+Clique`, apagamento com botão direito (com desfazer) e atalhos `B`, `E`, `G`, `I`, `M`, `Q`, `[` e `]` (incluindo bloqueio quando `textBoxActive` é verdadeiro).
9. (T) `cmake --install` instala binário, licenças e metadados no prefixo de destino; `LICENSE`, `THIRD_PARTY`, `tools/packaging/` e `.github/workflows/release.yml` são validados automaticamente.
10. (T) Toda a suíte de testes passa em `build`, `build-rel` e `build-san`, a bateria de 27 mutações regista 0 sobreviventes e os 4 scripts de verificação estática terminam com código `0`.

