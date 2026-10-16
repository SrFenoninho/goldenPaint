---
name: p3d-linux-architecture
description: Arquitetura alvo da versão Linux do Paint 3D, com pilha por omissão (C++20, Qt 6 QML, Qt Quick 3D), mapeamento de APIs UWP para Linux e registo de decisões. Usar quando se desenha o núcleo, a UI ou o empacotamento.
compatibility: opencode
---

# Arquitetura Linux

## Decisão por omissão

Esta é a proposta inicial. Muda-se com uma decisão registada em `specs/adr/NNNN-titulo.md` (contexto, opções, escolha, consequências) quando a análise mostrar que não serve.

- Núcleo `libp3d` em C++20, sem dependência de Qt: cena, malhas, tinta para malha, histórico de desfazer, transcoders, persistência. Testável sem janela.
- Aplicação em Qt 6 com QML e Qt Quick Controls. A UI do Paint 3D é XAML, e QML dá o equivalente mais próximo.
- Visualização 3D com Qt Quick 3D e geometria própria (`QQuick3DGeometry`), sobre o RHI do Qt (Vulkan ou OpenGL, conforme o sistema).
- Compilação com CMake. Distribuição em Flatpak.
- Entrada de caneta, toque e rato por eventos de ponteiro do Qt, com modelo de traço próprio no núcleo.

## Mapeamento UWP para Linux

| Origem no Paint 3D | Destino no Linux |
| --- | --- |
| XAML e XBF | QML |
| `Windows.Storage` e diálogos | `QStandardPaths`, `QFile` e diálogo de ficheiros do Qt (verifica o uso do portal no Flatpak) |
| `Windows.Graphics` (imagens) | `QImage` e codecs do Qt |
| Media Foundation (`MFPlat`, `MFReadWrite`) | FFmpeg ou GStreamer, escolha em ADR |
| `DWrite` | texto do Qt (`QTextLayout`, `QPainterPath` para texto 3D) |
| `XmlLite` | `QXmlStreamReader` e `QXmlStreamWriter` |
| `Cabinet.dll` | `libarchive` ou zlib, só se um formato o exigir |
| Janela e ciclo de vida UWP | `QGuiApplication` |
| `TelemetryUWP`, `MSASignIn`, `CommunityInterop`, `OnlineMediaComponent`, experimentação | removidos |
| Contrato `Windows.AI.MachineLearning` | sem modelo no pacote. Magic Select decide-se depois da análise (ADR) |

## Regra de camadas

`src/core/` não inclui cabeçalhos de Qt nem de plataforma. `src/app/` depende de `src/core/` e nunca o contrário. `src/core/` expõe interfaces pequenas, uma por spec de `specs/api/` com estatuto `núcleo`.

## Estrutura de `src/`

```
src/core/      malhas, cena, ferramentas, transcoders, persistência
src/app/       QML, controladores, ligação ao Qt Quick 3D
src/assets/    assets próprios ou com licença aberta
tests/         unitários e de integração
```

## Antes de adicionar uma dependência

Aplica as sete perguntas de `AGENTS.md`. Regista a escolha em ADR quando acrescentares uma biblioteca nova ao núcleo.
