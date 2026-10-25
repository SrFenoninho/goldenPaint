# Plano de execução do Marco M3: Aspeto e ferramentas do Paint 3D

Plano detalhado de engenharia e desenho para o marco M3 do `golden_paint`. Divide o trabalho em quatro sub-marcos modulares orientados ao utilizador, com tarefas pequenas, critérios testáveis e estimativa de esforço.

## 1. Estratégia de decomposição em sub-marcos

A ordem de implementação prioriza o valor direto para o desenhador: ferramentas de desenho primeiro, manipulação de tela e seleção em seguida, elementos gráficos estruturados e, por fim, filtros visuais.

```mermaid
graph TD
    M3a["M3a: Pincéis do original (Ferramentas de arte aproximadas)"] --> M3b["M3b: Seleção, recorte e transformações de tela"]
    M3b --> M3c["M3c: Texto, formas 2D e autocolantes"]
    M3c --> M3d["M3d: Filtros cromáticos e polimento final"]
```

### M3a. Pincéis do original (Ferramentas de arte aproximadas)
- **Foco:** dotar a aplicação dos estilos visuais característicos do Paint 3D sem exigir medições físicas micro-métricas.
- **Abordagem de fidelidade aproximada:** cada traço é desenhado para se assemelhar ao ícone respetivo e responder de forma expressiva à espessura (1 a 100 px) e à opacidade (1 % a 100 %).
- **Tarefas:**
  - `m3a-01`: Núcleo dos 8 novos tipos de pincel em `libgolden` (Marcador, Caligrafia, Óleo, Aguarela, Caneta de píxel, Lápis, Giz de cera e Aerógrafo) com testes unitários em `tests/test_brushes.cpp`.
  - `m3a-02`: Interface QML em `BrushesPanel.qml` com grelha de 10 ferramentas, seleção ativa, ajuste dinâmico de traço e testes com eventos reais em `tests/test_ui_tools.cpp`.

### M3b. Seleção, recorte e transformações de tela
- **Foco:** controlo total do espaço de trabalho e manipulação cirúrgica de áreas da tela.
- **Tarefas:**
  - `m3b-01`: Operações geométricas da tela em `libgolden` e `CanvasPanel.qml`: rotação de 90° à esquerda e à direita, espelhamento horizontal e vertical, fundo transparente da tela e redimensionamento proporcional.
  - `m3b-02`: Seleção retangular e laço livre (`BoxSelect` e `FreeformSelect`): máscara delimitadora, movimentação de conteúdo, cortar, copiar, colar e apagar.
  - `m3b-03`: Modo interativo de recorte de documento (`CropTool`): máscara exterior obscurecida, alças de redimensionamento e confirmação com redimensionamento de todas as camadas.

### M3c. Texto, formas 2D e autocolantes
- **Foco:** elementos vetoriais, legendagem e biblioteca gráfica reutilizável.
- **Tarefas:**
  - `m3c-01`: Ferramenta de texto 2D: entrada de texto na tela, escolha de fonte do sistema, tamanho, estilos (negrito, itálico, sublinhado), alinhamento e rasterização na camada ativa com histórico reversível.
  - `m3c-02`: Formas 2D e traçado vetorial: linhas retas, curvas de 3 e 4 pontos, retângulo, círculo, polígonos, setas e balões de diálogo, com contorno e preenchimento sólido.
  - `m3c-03`: Galeria de autocolantes e texturas 2D com licença aberta e colagem de ficheiros externos de imagem via menu Arquivo -> Inserir.

### M3d. Filtros cromáticos e polimento
- **Foco:** finalização estética e validação de conformidade.
- **Tarefas:**
  - `m3d-01`: Painel de efeitos 2D (`EffectsPanel.qml`): matriz de 16 tonalidades de cor e deslizador de intensidade percentual (0 % a 100 %).
  - `m3d-02`: Barra superior de navegação com separadores integrados, transições e validação estrita de ausência de assets da Microsoft.

## 2. O que fica de fora (Não compensa fazer)

1. **Seleção mágica (SmartSelect / Magic Select):** no Paint 3D original dependia de modelos pesados de segmentação por visão computacional compilados em DLL nativa. Para um editor 2D rápido, o custo de engenharia reversa e a sobrecarga de dependências não trazem benefício proporcional face a uma boa seleção livre por laço.
2. **Ambiente 3D, texto 3D e manipulação espacial:** o produto `golden_paint` é exclusivamente bidimensional com suporte integral a camadas raster.
3. **Comunidade Remix 3D:** serviço extinto e desligado pela Microsoft.
4. **Calibração física extrema de pincéis por engenharia reversa:** recriar equações micro-físicas de viscosidade ou dispersão de cerdas adicionaria meses de esforço. A simulação algorítmica aproximada responde a todas as necessidades criativas reais.

## 3. Estimativa de esforço por sub-marco

| Sub-marco | Designação | Tarefas estimadas | Ficheiros principais |
| --- | --- | --- | --- |
| M3a | Pincéis do original | 2 tarefas (`m3a-01`, `m3a-02`) | `src/core/brush.*`, `BrushesPanel.qml` |
| M3b | Seleção, recorte e tela | 3 tarefas (`m3b-01`, `m3b-02`, `m3b-03`) | `src/core/canvas.*`, `CanvasPanel.qml`, `Selection.*` |
| M3c | Texto, formas 2D e autocolantes | 3 tarefas (`m3c-01`, `m3c-02`, `m3c-03`) | `src/core/text.*`, `src/core/shapes.*`, `Stickers.*` |
| M3d | Filtros cromáticos e polimento | 2 tarefas (`m3d-01`, `m3d-02`) | `src/core/effects.*`, `EffectsPanel.qml`, `TopBar.qml` |
| **Total** | **Marco M3 completo** | **10 tarefas** | |
