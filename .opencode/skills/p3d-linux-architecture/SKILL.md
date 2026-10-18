# Arquitetura do golden_paint

## Decisão por omissão

Esta é a proposta inicial. Muda-se com uma decisão registada em `specs/adr/NNNN-titulo.md` (contexto, opções, escolha, consequências) quando a análise mostrar que não serve.

- Núcleo `libgolden` em C++20, sem dependência de Qt: camadas, malhas, tinta para malha, histórico de desfazer, transcoders, persistência. Testável sem janela. Namespace `golden`.
- Aplicação em Qt 6 com QML e Qt Quick Controls. A interface do Paint 3D é XAML, e o QML dá o equivalente mais próximo.
- Visualização 3D com Qt Quick 3D e geometria própria (`QQuick3DGeometry`), sobre o RHI do Qt (Vulkan ou OpenGL, conforme o sistema).
- Compilação com CMake, `project(golden_paint)`. Distribuição em Flatpak no Linux e instalador no Windows.
- Entrada de caneta, toque e rato por eventos de ponteiro do Qt, com modelo de traço próprio no núcleo.
- Compilação em Linux e em Windows em integração contínua, desde o início.

## Camadas

O Paint 3D não tem camadas. O golden_paint tem, e é a diferença de produto que mais muda o núcleo.

O documento é uma pilha ordenada de camadas. Cada camada tem visibilidade, opacidade, modo de mistura e ordem. Uma camada é de um de dois tipos:

- **Raster.** Uma tela 2D em mosaicos de 256 pixéis, como no original, com pincel, borracha, balde, conta-gotas, seleção e texto.
- **Cena 3D.** Malhas, materiais e iluminação, importada de GLB e exportada em GLB e 3MF.

As duas misturam-se: uma camada raster pinta por cima de uma cena 3D, e o desfazer desfaz por operação e não por tipo. O resultado de fundir duas camadas é outra camada raster.

O grafo de cena de uma camada 3D vive no núcleo. O Qt Quick 3D só o apresenta.

## Persistência

- **Formato nativo:** OpenRaster (`.ora`), que é um ZIP. As camadas raster e os metadados vão nas pastas que a especificação define, e a cena 3D vai como GLB dentro do ZIP. **A especificação tem de ser confirmada antes de escrever o escritor.** Se a extensão `.ora` não der para a cena 3D sem alterar a convenção, escreve-se um contentor próprio e regista-se em ADR.
- **Exportação:** PNG, JPG, GLB e 3MF.
- **FBX:** depende de uma decisão registada, porque o Paint 3D escreve FBX binário com nós e transformadas e uma implementação nossa disso é grande e de baixo valor.

## Mapeamento UWP para Linux e Windows

| Origem no Paint 3D | Destino |
| --- | --- |
| XAML e XBF | QML |
| `Windows.Storage` e diálogos | `QStandardPaths`, `QFile` e o diálogo de ficheiros do Qt, a verificar no Windows |
| `Windows.Graphics` (imagens) | `QImage` e codecs do Qt |
| Media Foundation (`MFPlat`, `MFReadWrite`) | FFmpeg ou GStreamer, escolha em ADR |
| `DWrite` | texto do Qt (`QTextLayout`, `QPainterPath` para texto 3D) |
| `XmlLite` | `QXmlStreamReader` e `QXmlStreamWriter` |
| `Cabinet.dll` | `libarchive` ou zlib, só se um formato o exigir |
| Janela e ciclo de vida UWP | `QGuiApplication` |
| `TelemetryUWP`, `MSASignIn`, `CommunityInterop`, `OnlineMediaComponent`, experimentação | removidos |
| Contrato `Windows.AI.MachineLearning` | sem modelo no pacote. Magic Select decide-se depois da análise (ADR) |

## Regra de camadas do código

`src/core/` não inclui cabeçalhos de Qt nem de plataforma. `src/app/` depende de `src/core/` e nunca o contrário. `src/core/` expõe interfaces pequenas, uma por spec de `specs/api/` com estatuto `núcleo`.

## Estrutura de `src/`

```
src/core/      camadas, malhas, cena, ferramentas, transcoders, persistência
src/app/       QML, controladores, ligação ao Qt Quick 3D
src/assets/    assets próprios ou com licença aberta
tests/         unitários e de integração
```

## Antes de adicionar uma dependência

Aplica as sete perguntas de `AGENTS.md`. Regista a escolha em ADR quando acrescentares uma biblioteca nova ao núcleo.