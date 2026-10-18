# Arquitetura do golden_paint

## Decisão por omissão

Esta é a proposta inicial. Muda-se com uma decisão registada em `specs/adr/NNNN-titulo.md` (contexto, opções, escolha, consequências) quando a análise mostrar que não serve.

- Núcleo `libgolden` em C++20, sem dependência de Qt: tela 2D, camadas, mosaicos de 256 pixéis, histórico de desfazer, transcoders (.ora, PNG, JPG), persistência. Testável sem janela. Namespace `golden`.
- Aplicação em Qt 6 com QML e Qt Quick Controls. A interface do Paint 3D é XAML, e o QML dá o equivalente mais próximo.
- Compilação com CMake, `project(golden_paint)`. Distribuição em Flatpak no Linux e instalador no Windows.
- Entrada de caneta, toque e rato por eventos de ponteiro do Qt, com modelo de traço próprio no núcleo.
- Compilação em Linux e em Windows em integração contínua, desde o início.
- O 3D (Qt Quick 3D, cenas 3D, GLB, 3MF, glTF) fica fora de âmbito.

## Camadas

O Paint 3D não tem camadas. O golden_paint tem, e é a diferença de produto que mais muda o núcleo.

O documento é uma pilha ordenada de camadas raster:
- **Mosaicos de 256 pixéis:** cada camada divide o espaço de pixéis em mosaicos de 256 por 256 pixéis, alocados a pedido, permitindo edição eficiente e telas grandes sem desperdício de memória.
- **Propriedades por camada:** cada camada tem nome, visibilidade (visível ou oculta), opacidade (0.0 a 1.0), modo de mistura e ordem na pilha.
- **Modos de mistura:** composição com suporte aos modos padrão do SVG e OpenRaster: Normal (`svg:src-over`), Multiplicar (`svg:multiply`), Ecrã (`svg:screen`), Sobrepor (`svg:overlay`), Escurecer (`svg:darken`), Clarear (`svg:lighten`), Diferença (`svg:difference`), etc.
- **Operações:** criar, apagar, reordenar, alterar visibilidade e opacidade, mudar modo de mistura e fundir camadas adjacentes. Todas cobertas por desfazer e refazer.

## Persistência

- **Formato nativo:** OpenRaster (`.ora`), que é um arquivo ZIP conforme a especificação OpenRaster:
  - `mimetype`: ficheiro não comprimido com a cadeia `image/openraster`.
  - `stack.xml`: descritor XML da pilha com nó `<image w="..." h="...">`, nó `<stack>` e nós `<layer>` com atributos `src` (ex.: `data/layer0.png`), `name`, `x`, `y`, `opacity`, `visibility` e `composite-op`.
  - `data/*.png`: imagens PNG contendo os pixéis de cada camada.
  - `mergedimage.png`: imagem composta pré-renderizada para visualização rápida.
  - `Thumbnails/thumbnail.png`: miniatura do documento.
- **Exportação:** PNG, JPG e `.ora`.
- **Formatos fora de âmbito:** o 3D (GLB, 3MF, glTF, FBX, OBJ, STL, PLY) e os formatos de projeto do Paint 3D ficam fora de âmbito e estão arquivados em `specs/arquivo/`.

## Mapeamento UWP para Linux e Windows

| Origem no Paint 3D | Destino |
| --- | --- |
| XAML e XBF | QML |
| `Windows.Storage` e diálogos | `QStandardPaths`, `QFile` e o diálogo de ficheiros do Qt, a verificar no Windows |
| `Windows.Graphics` (imagens) | `QImage` e codecs do Qt |
| Media Foundation (`MFPlat`, `MFReadWrite`) | fora de âmbito |
| `DWrite` | texto do Qt (`QTextLayout`) |
| `XmlLite` | `QXmlStreamReader` e `QXmlStreamWriter` |
| `Cabinet.dll` | zlib ou libarchive, se necessário |
| Janela e ciclo de vida UWP | `QGuiApplication` |
| `TelemetryUWP`, `MSASignIn`, `CommunityInterop`, `OnlineMediaComponent`, experimentação | removidos |
| Contrato `Windows.AI.MachineLearning` | sem modelo no pacote. Magic Select decide-se depois da análise |

## Regra de camadas do código

`src/core/` não inclui cabeçalhos de Qt nem de plataforma. `src/app/` depende de `src/core/` e nunca o contrário. `src/core/` expõe interfaces pequenas, uma por spec de `specs/api/` com estatuto `núcleo`.

## Estrutura de `src/`

```
src/core/      tela 2D, camadas, mosaicos, ferramentas, transcoders (.ora, PNG, JPG), persistência
src/app/       QML, controladores, interface da aplicação
src/assets/    assets próprios ou com licença aberta
tests/         unitários e de integração
```

## Antes de adicionar uma dependência

Aplica as sete perguntas de `AGENTS.md`. Regista a escolha em ADR quando acrescentares uma biblioteca nova ao núcleo.