# Funcionalidades do golden_paint (2D)

Inventário de ferramentas, pincéis, efeitos, menus e painéis relevantes para a tela 2D, extraídos de `resources.pri` no pacote original `input/D.zip`, de `specs/api/PaintStudio.ViewModel.md` e de `specs/api/CoreEngine.md`. O 3D está fora de âmbito e não consta desta lista.

## Ordem da barra superior (`TopBar`)

A ordem dos separadores da barra superior foi observada em `GlobalToolsTopBar` e nos identificadores `TopBar_*` em `resources.pri`.

| Funcionalidade | Onde se viu | Estado | Marco | Observações |
| --- | --- | --- | --- | --- |
| Menu principal (Arquivo) | `PART_TopBarLeftFileMenu` em `resources.pri`, `FileMenuHelper` em `ViewModel.md` | OBSERVADO | M1 | Acesso a Novo, Abrir, Guardar, Exportar |
| Pincéis e ferramentas de arte | `TopBar_ArtTools` em `resources.pri`, `DrawingTool` em `ViewModel.md` | OBSERVADO | M1 / M3 | Painel de desenho com traço livre e preenchimento |
| Formas 2D | `TopBar_2DShapes` em `resources.pri`, `FreeHandShapeTool` em `ViewModel.md` | OBSERVADO | M3 | Linhas, curvas e formas geométricas planas |
| Adesivos (Stickers 2D) | `TopBar_Stickers` em `resources.pri`, `PresetStickerToolViewModel` em `ViewModel.md` | OBSERVADO | M3 | Aplicação de imagens e texturas na tela 2D |
| Texto | `TopBar_Text` em `resources.pri`, `TextTool` em `ViewModel.md` | OBSERVADO | M3 | Rasterização de tipografia 2D |
| Efeitos | `TopBar_Effects` em `resources.pri`, `FilterBlock` em `ViewModel.md` | OBSERVADO | M3 | Filtros de cor e tonalidade |
| Tela | `TopBar_CanvasTool` em `resources.pri`, `CanvasToolViewModel` em `ViewModel.md` | OBSERVADO | M1 / M3 | Ajuste de dimensões, rotação, espelhamento e recorte |
| Camadas | Inovação do golden_paint | a confirmar | M2 | Pilha de camadas raster ausente no Paint 3D |

## Ações globais e cabeçalho

| Funcionalidade | Onde se viu | Estado | Marco | Observações |
| --- | --- | --- | --- | --- |
| Desfazer | `Access_Key_Undo`, `Undo.png` em `D.zip`, `Undo` em `CoreEngine.md` | OBSERVADO | M1 | Reverte a última operação na pilha |
| Refazer | `Access_Key_Redo`, `Redo` em `CoreEngine.md` | OBSERVADO | M1 | Reaplica operação desfeita |
| Histórico | `Access_Key_History`, `CompactHistoryToolbarDescription` em `resources.pri` | OBSERVADO | M1 | Barra deslizante temporal de ações |
| Seleção retangular | `BoxSelect` em `CoreEngine.ToolType`, `CreateBoxSelectionTool` em `ViewModel.md` | OBSERVADO | M3 | Delimitação retangular de área |
| Seleção livre | `FreeformSelect` em `CoreEngine.ToolType`, `SelectionTool` em `ViewModel.md` | OBSERVADO | M3 | Laço livre para seleção de contornos arbitrários |
| Seleção mágica | `SmartSelect` em `resources.pri`, `SmartSelectToolViewModel` em `ViewModel.md` | OBSERVADO | M3 | Segmentação de elementos em primeiro plano |
| Recortar tela | `Crop` em `resources.pri`, `CropToolViewModel` em `ViewModel.md` | OBSERVADO | M3 | Redimensiona a tela para a área selecionada |
| Controlo de zoom | `TopBarZoomControl` em `resources.pri`, `PinchZooming` em `ViewModel.md` | OBSERVADO | M1 | Zoom e deslocamento da visualização da tela |

## Ferramentas de arte e pincéis (`ArtTools`)

A lista completa de tipos de pincel do motor foi observada em `CoreEngine.PaintToolType` e `CoreEngine.ToolType`.

| Funcionalidade | Onde se viu | Estado | Marco | Observações |
| --- | --- | --- | --- | --- |
| Pincel simples (básico) | M1 em `docs/marcos.md` | a confirmar | M1 | Pincel sólido inicial para validação do motor |
| Marcador | `Marker` em `CoreEngine.PaintToolType`, `Marker3d` em `resources.pri` | OBSERVADO | M3 | Traço semitransparente com ponta achatada |
| Caneta de caligrafia | `Calligraphy` em `CoreEngine.PaintToolType` | OBSERVADO | M3 | Traço direcional com ângulo de ataque fixo |
| Pincel a óleo | `OilBrush` em `CoreEngine.PaintToolType` | OBSERVADO | M3 | Traço espesso com relevo e rasto de cerdas |
| Aguarela | `Watercolor` em `CoreEngine.PaintToolType` | OBSERVADO | M3 | Traço translúcido com dispersão de pigmento |
| Caneta de píxel | `PixelPen` em `CoreEngine.PaintToolType` | OBSERVADO | M3 | Traço de 1 píxel com aliasing intencional |
| Lápis de grafite | `GraphitePencil` em `CoreEngine.PaintToolType` | OBSERVADO | M3 | Textura granulada proporcional à pressão |
| Giz de cera | `Crayon` em `CoreEngine.PaintToolType`, `Crayon3d` em `resources.pri` | OBSERVADO | M3 | Textura cerosa com cobertura rugosa |
| Aerógrafo (spray) | `SprayCan` em `CoreEngine.PaintToolType` | OBSERVADO | M3 | Partículas dispersas com atenuação radial |
| Borracha | `Eraser` em `CoreEngine.PaintToolType`, `DrawToolInteractorEraser` em `resources.pri` | OBSERVADO | M1 | Limpa pixéis para transparente ou cor de fundo |
| Balde de preenchimento | `Fill` em `CoreEngine.PaintToolType`, `FillClickTool` em `ViewModel.md` | OBSERVADO | M1 | Preenche área conexa por tolerância de cor |
| Conta-gotas | `EyeDropper` em `CoreEngine.PaintToolType`, `ColorPipetteViewModel` em `ViewModel.md` | OBSERVADO | M1 | Amostra a cor sob o ponteiro |
| Ajuste de espessura | `Thickness.png` em `D.zip`, `GetBrushSize` em `CoreEngine.md` | OBSERVADO | M1 | Deslizador de espessura do traço |
| Ajuste de opacidade | `Opacity.png` em `D.zip`, `GetOpacity` em `CoreEngine.md` | OBSERVADO | M1 | Deslizador de nível alfa (0 a 100 %) |
| Ajuste de tolerância | `Tolerance.png` em `D.zip`, `FillBucketType` em `CoreEngine.md` | OBSERVADO | M1 | Tolerância de preenchimento do balde |
| Paleta de cores | `ColorPaletteViewModel` em `ViewModel.md`, `ColorPalette.png` em `D.zip` | OBSERVADO | M1 | Grelha de cores padrão e personalizadas |
| Seletor de cor HSV | `HsvColorPickerViewModel` em `ViewModel.md` | OBSERVADO | M1 | Diálogo para escolha livre de tonalidade e saturação |

## Painel de tela (`CanvasTool`)

| Funcionalidade | Onde se viu | Estado | Marco | Observações |
| --- | --- | --- | --- | --- |
| Visibilidade da tela | `CanvasViewModel` em `ViewModel.md` | OBSERVADO | M1 | Exibe ou oculta a moldura da tela |
| Fundo transparente | `CanvasOptionBlock` em `ViewModel.md` | OBSERVADO | M1 | Alterna entre fundo opaco e canal alfa limpo |
| Redimensionamento (largura/altura) | `CanvasSizeModeViewModel` em `ViewModel.md` | OBSERVADO | M3 | Entrada numérica em píxeis ou percentagem |
| Manter proporções | `AspectRatioCheckBox` em `resources.pri` | OBSERVADO | M3 | Trava razão entre largura e altura |
| Redimensionar imagem com a tela | `AdjustImageWithCanvasCheckBox` em `resources.pri` | OBSERVADO | M3 | Escala os pixéis ao mudar o tamanho |
| Rotação 90° à esquerda/direita | `Rotate.png` em `D.zip` | OBSERVADO | M3 | Gira todos os pixéis do documento |
| Inversão horizontal / vertical | `RotateHorizontally.png`, `RotateVertically.png` em `D.zip` | OBSERVADO | M3 | Espelhamento de eixo |

## Painel de camadas (golden_paint)

| Funcionalidade | Onde se viu | Estado | Marco | Observações |
| --- | --- | --- | --- | --- |
| Pilha de camadas | Arquitetura do produto em `docs/produto.md` | a confirmar | M2 | Lista ordenada de camadas raster |
| Nova camada / Apagar camada | `docs/marcos.md` (M2) | a confirmar | M2 | Gestão do ciclo de vida de cada camada |
| Reordenar camadas | `docs/marcos.md` (M2) | a confirmar | M2 | Elevação ou rebaixamento na composição |
| Visibilidade e opacidade | `docs/marcos.md` (M2) | a confirmar | M2 | Controlo individual por camada |
| Modos de mistura | Especificação OpenRaster (`svg:src-over`, `multiply`, `screen`, `overlay`) | a confirmar | M2 | Fórmulas padrão de mistura de pixéis |
| Fundir camadas | `docs/marcos.md` (M2) | a confirmar | M2 | Junta camada ativa com a camada inferior |

## Menu principal (Arquivo)

| Funcionalidade | Onde se viu | Estado | Marco | Observações |
| --- | --- | --- | --- | --- |
| Novo documento | `FileMenuHelper` em `ViewModel.md` | OBSERVADO | M1 | Inicializa tela em branco |
| Abrir ficheiro (PNG, JPG) | `FileOperationsHelper` em `ViewModel.md` | OBSERVADO | M1 | Carrega imagem para a tela |
| Abrir projeto (.ora) | `docs/produto.md` | a confirmar | M2 | Carrega ficheiro OpenRaster multicamada |
| Guardar / Guardar como (PNG, JPG) | `FileMenuHelper` em `ViewModel.md` | OBSERVADO | M1 | Exportação raster padrão |
| Guardar projeto (.ora) | `docs/produto.md` | a confirmar | M2 | Guarda pilha completa em OpenRaster |
| Inserir imagem | `FileMenuHelper` em `ViewModel.md` | OBSERVADO | M3 | Cola imagem externa na camada ativa |
| Imprimir | `Print` em `resources.pri`, `FileMenuHelper` em `ViewModel.md` | OBSERVADO | Depois | Saída para impressora do sistema |
