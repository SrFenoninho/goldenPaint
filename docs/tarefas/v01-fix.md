# Tarefa v01-fix: Ativação efetiva da libmypaint, traço contínuo, elipse inclinada, ícones Phosphor e CMake Windows

Correção dos quatro defeitos identificados na revisão de `builder/v01` antes do fecho da versão `v0.1`.

## 1. Âmbito da tarefa

1. **Ativação da `libmypaint` por omissão:**
   - `m_useMyPaint` passa a `true` por omissão em `golden::Brush` e `golden::Eraser` (e consequentemente em `GoldenCanvasItem`).
   - A subclasse legada de M1 (`SimpleBrush`) e os testes antigos que validam píxeis fixos do motor geométrico preliminar (`test_brushes.cpp`, `test_brushes_verifier.cpp`, `test_eraser.cpp`) invocam `setUseMyPaint(false)` de forma explícita.
   - Teste automático em `GoldenCanvasItem` desenha um traço real com eventos `QTest` e comprova que o resultado usa a `libmypaint` e diverge do motor legado.
2. **Traço contínuo e geometria completa do carimbo (`golden_surface_draw_dab`):**
   - Implementação de `beginStroke`, `strokeTo` (com `dtime` real medido por `QElapsedTimer` sem reinicializar o pincel com `mypaint_brush_new_stroke` a cada segmento) e `endStroke` em `MyPaintEngine`, `Brush`, `Eraser` e `GoldenCanvasItem`.
   - Implementação em `golden_surface_draw_dab` de `aspect_ratio`, `angle` (em graus, conforme `src/core/libmypaint/mypaint-tiled-surface.c` e `brushmodes.c`), `lock_alpha` e `colorize` (luminância ITU Rec. BT.709 `0.2126 R + 0.7152 G + 0.0722 B` com `ClipColor`), garantindo ponta elíptica inclinada real para Caligrafia e Marcador.
   - Regeneração da folha de contacto `folha_contacto_v01.png` com traço contínuo.
3. **Ícones Phosphor na grelha de ferramentas:**
   - Substituição dos 10 desenhos manuais em `Canvas` nos botões da grelha de `src/app/qml/BrushesPanel.qml` por glifos da fonte `Phosphor.ttf`, usando sequências `\uXXXX` compatíveis com a verificação de caracteres estrangeiros.
   - Alargamento de `tests/test_icons.cpp` para validar os 10 glifos e confirmar a ausência de filhos `QQuickCanvasItem`.
4. **Portabilidade Windows no CMake e integração contínua:**
   - Proteção da ligação à biblioteca matemática em `src/core/CMakeLists.txt` com `$<$<NOT:$<BOOL:${WIN32}>>:m>`.
   - Deteção de `json-c` via `find_package(json-c CONFIG QUIET)` (alvo `json-c::json-c`) com alternativa `PkgConfig`, coerente com `.github/workflows/ci.yml`.

## 2. Critérios de aceitação testáveis

1. (T) `Brush` e `Eraser` têm `useMyPaint() == true` por omissão e `GoldenCanvasItem` pinta com a `libmypaint` em eventos reais de rato.
2. (T) `golden_surface_draw_dab` respeita `aspect_ratio`, `angle` em graus, `lock_alpha` e `colorize`, validados contra cálculos manuais.
3. (T) `BrushesPanel.qml` não contém elementos `Canvas` nos 10 botões de ferramentas e `test_icons` valida os 10 códigos Unicode Phosphor.
4. (T) Toda a suíte de testes compila e aprova nos modos `build` (Debug), `build-rel` (Release) e `build-san` (ASan+UBSan).

