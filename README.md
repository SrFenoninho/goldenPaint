# Golden Paint 2.0 (Krita Engine + Paint 3D Fluent UI)

**Golden Paint** is a fast, clean, native **C++20 / Qt 6** 2D image and digital painting editor built on **Krita-derived core algorithms** (GPLv3) and styled faithfully after **Microsoft Paint 3D**, replacing the 3D Shapes tab with **Krita's multi-layer engine**.

## Features

- **Krita Multi-Layer Engine (`Camadas` / `Layers`)**: 14 Krita `KoCompositeOps` blend modes (*Normal, Multiply, Screen, Overlay, Darken, Lighten, Color Dodge, Color Burn, Hard Light, Soft Light, Difference, Exclusion, Addition, Subtract*), live thumbnails, visibility toggle, rename, reorder, duplicate, merge down, flatten, and 60-step **History** scrubber.
- **Krita Artistic Brushes (`Pincéis` / `Brushes`)**: All 10 Paint 3D art tools — *Marker* (Krita `erf()` Gaussian mask), *Calligraphy*, *Oil brush* (Krita `KisColorSmudgeOp` pigment smudging), *Watercolor*, *Pixel pen*, *Graphite pencil*, *Eraser*, *Crayon*, *Spray can* (Krita Gaussian polar spray), and *Fill bucket* (Krita `KisScanlineFill`), with stylus pressure support, Paint 3D material finish (*Matte, Gloss, Dull metal, Polished metal*), HSV Color Picker modal, and Paint 3D's 18-color palette.
- **Krita 2D Vector Shapes (`Formas 2D` / `2D shapes`)**: 4 interactive lines/curves (Line, 3/4/5-point Bézier curves with draggable handles) + 24 shapes with floating resize/rotation handles, fill/outline colors, and flip/rotate controls.
- **Stickers & Textures (`Autocolantes` / `Stickers`)**: 3-tab library (*Stickers*, *Textures*, *Custom*), PNG/JPG/SVG import, *Make sticker* from selection, and floating stamp/rotate/opacity placement.
- **2D Text (`Texto` / `Text`)**: Live on-canvas editable text box with system font picker, size, color, Bold/Italic/Underline, alignment, and background fill.
- **Effects & Light Wheel (`Efeitos` / `Effects`)**: 18 Paint 3D circular color filters + interactive directional **Light Wheel** (*Roda de luzes*) + Krita **Gaussian Blur** (`KisGaussianKernel`) and **Sharpen** (`KisUnsharpFilter`).
- **Canvas, Selection & Crop (`Tela` / `Canvas`)**: Interactive crop with aspect ratios (`16:9, 5:3, 3:2, 4:3, 1:1, 9:16, Custom`), rectangular/lasso/magic selection with floating transforms, canvas resize/resample, rotate 90°, flip H/V, and pixel grid.
- **OpenRaster (`.ora`) & Export**: Native multi-layer `.ora` compatible with Krita, plus PNG/JPEG/WebP/BMP/TIFF export and Print/PDF.
- **Bilingual (`PT-PT` / `EN`) + Light & Dark Themes** with 1-click switch.

## Build & Run

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure
./build/goldenPaint
```

## License

Licensed under **GNU General Public License v3 (GPL-3.0-or-later)** — see [`LICENSE`](LICENSE) and [`THIRD_PARTY.md`](THIRD_PARTY.md).
