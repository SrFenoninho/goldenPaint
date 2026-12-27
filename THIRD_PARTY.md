# Third-Party Attributions & Licenses

Golden Paint 2.0 is licensed under the **GNU General Public License v3.0 or later** (`LICENSE`).

## Krita-Derived Algorithms (`https://github.com/KDE/krita`)
- **Layer Composite Operations** (`src/krita_engine/krita_document.cpp`) — adapted from Krita `libs/pigment/compositeops/KoCompositeOpFunctions.h` (Silvio Heinrich) — `LGPL-2.1-or-later`.
- **Brush Masks, Color Smudge, Spray & Scanline Fill** (`src/krita_engine/krita_brush_engine.cpp`) — adapted from Krita `libs/image/kis_gauss_circle_mask_generator.cpp` (Lukáš Tvrdý, Geoffry Song), `plugins/paintops/colorsmudge/kis_colorsmudgeop.cpp` (Silvio Heinrich), `plugins/paintops/spray/spray_brush.cpp` (Lukáš Tvrdý), and `libs/image/floodfill/kis_scanline_fill.cpp` (Dmitry Kazakov) — `GPL-2.0-or-later`.
- **2D Vector Path Shapes** (`src/krita_engine/krita_shapes.cpp`) — adapted from Krita `plugins/flake/pathshapes/star/StarShape.cpp` (Jan Hambrecht, Thomas Zander) — `LGPL-2.0-or-later`.
- **Gaussian Blur & Unsharp Mask** (`src/krita_engine/krita_filters.cpp`) — adapted from Krita `libs/image/kis_gaussian_kernel.cpp` (Dmitry Kazakov) and `plugins/filters/unsharp/kis_unsharp_filter.cpp` (Cyrille Berger) — `GPL-2.0-or-later`.
- **OpenRaster (`.ora`) I/O** (`src/krita_engine/krita_ora_io.cpp`) — adapted from Krita `plugins/impex/ora` (Cyrille Berger, Carsten Hartenfels) — `GPL-2.0-or-later`.

## Libraries & Assets
- **Qt 6** (`Core`, `Gui`, `Widgets`, `Svg`, `Xml`, `PrintSupport`) — LGPLv3 / GPLv3.
- **libzip** — BSD 3-Clause.
- **Paint 3D-style SVG brush/tab icons** (`assets/icons/`) — original project assets.
