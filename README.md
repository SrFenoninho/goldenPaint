# golden_paint

Editor de imagem 2D com camadas e arte de píxeis de código aberto para Linux e Windows. Recria a tela 2D do Paint 3D a partir de especificações limpas e integra ferramentas determinísticas de arte de píxeis ao estilo Aseprite, sem copiar código, ícones, fontes ou assets proprietários.

O âmbito do produto e os marcos concluídos estão documentados em `docs/produto.md` e `docs/marcos.md`.

## Funcionalidades principais

- **Pilha de camadas 2D e formato OpenRaster (`.ora`)**: criação, remoção, duplicação, reordenação, fusão, opacidade, visibilidade, sete modos de mistura e exportação/importação em `.ora`, PNG, JPEG, BMP, WebP e TIFF.
- **Pincéis artísticos e procedimentais**: motor `libmypaint` integrado com predefinições `.myb` dedicadas, formas geométricas vetoriais 2D via PlutoVG, texto 2D, autocolantes procedimentais e 16 filtros cromáticos W3C com pré-visualização não destrutiva.
- **Arte de píxeis determinística (estilo Aseprite)**:
  - Caneta de píxeis com filtro `Pixel-Perfect` em tempo real (remoção automática de cantos em L em traços de 1 px), tinta `Simple Ink` sem dupla sobreposição de alfa no mesmo traço e composição Porter-Duff `src-over`.
  - Borracha discreta alinhada à grelha inteira e borracha rápida direta no botão direito do rato.
  - Balde de preenchimento com tolerância por canal (`0..255`) e modos contíguo (4-conexo) e global.
  - Seleção retangular e laço livre estritamente binário (`{0, 255}`) sem píxeis fantasma semitransparentes.
  - Redimensionamento de tela por vizinho mais próximo (`Nearest-Neighbor`) e formas 2D `Pixel-Perfect` (retas de Bresenham, retângulos inteiros e elipses simétricas por ponto médio).

## Atalhos rápidos de teclado e rato

Quando nenhuma caixa de texto ou janela modal está ativa:

| Atalho | Ação |
| --- | --- |
| `B` | Selecionar Caneta de Píxeis |
| `E` | Selecionar Borracha |
| `G` | Selecionar Balde de Preenchimento |
| `I` | Selecionar Conta-gotas |
| `M` | Selecionar Seleção Retangular |
| `Q` | Selecionar Laço Livre |
| `[` / `]` | Diminuir / aumentar espessura da ferramenta em 1 px |
| `Shift + Clique Esquerdo` | Traçar linha reta desde o último ponto pintado |
| `Alt + Clique Esquerdo` | Recolher cor da tela sem mudar a ferramenta ativa |
| `Botão Direito` (clicar/arrastar) | Apagar píxeis diretamente na camada ativa |
| `Espaço + Arrastar` / `Botão do Meio` | Deslocar a vista da tela |
| `Ctrl+Z` / `Ctrl+Y` | Desfazer / Refazer |

## Compilação e testes

### Dependências (Linux)

- CMake >= 3.20, compilador C11/C++20 (GCC ou Clang) e Ninja ou Make.
- Qt 6 (`Core`, `Gui`, `Quick`, `QuickControls2`, `Widgets`, `Svg`, `Test`).
- `libzip`, `glib-2.0`, `gobject-2.0` e `json-c`.

### Compilar e executar

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
./build/src/app/golden_paint
```

### Executar a suíte de testes

```bash
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure
```

## Empacotamento (Marco M4)

### Linux (Flatpak)

O manifesto Flatpak e os metadados Freedesktop encontram-se em `tools/packaging/`:

```bash
flatpak-builder --user --install --force-clean build-flatpak \
  tools/packaging/flatpak/io.github.golden_paint.GoldenPaint.yml
```

### Windows (NSIS e ZIP)

No Windows com Qt 6, vcpkg e NSIS instalados:

```powershell
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
windeployqt --release --qmldir src/app/qml --dir build/windeploy build/src/app/Release/golden_paint.exe
cmake -B build -DGOLDEN_WINDOWS_DEPLOY_DIR="$PWD/build/windeploy"
cpack --config build/CPackConfig.cmake -G "NSIS;ZIP" -C Release
```

O fluxo `.github/workflows/release.yml` automatiza a geração do pacote `.flatpak` em Linux e dos pacotes `.exe` (NSIS) e `.zip` em Windows sempre que uma etiqueta `v*` é publicada.

## Estrutura do repositório

- `specs/`: especificações de interface, formatos e registos de decisão arquitetural (ADR).
- `src/core/`: biblioteca nuclear `libgolden` em C++20/C puro, sem qualquer dependência do Qt.
- `src/app/`: aplicação gráfica Qt 6 / Qt Quick (QML) e entrada/saída de documentos.
- `tests/`: suítes de testes unitários, diferenciais e de interface com eventos reais.
- `docs/`: definição do produto, protocolo clean-room, marcos e especificações de tarefas.
- `tools/`: scripts de verificação, bateria de mutações e manifestos de empacotamento (`tools/packaging/`).

## Licença

Distribuído sob a licença **MIT**. Consulta `LICENSE` para o texto integral e `THIRD_PARTY` para os avisos e licenças permissivas dos componentes integrados (`libmypaint`, `PlutoVG`, `Phosphor Icons` e `Noto Emoji`).
