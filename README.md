# Golden Paint

**Golden Paint** is a fast, native, open-source **2D image and pixel art editor** built with **C++20** and **Qt 6 / QML** for **Linux** and **Windows**.

It combines an approachable Fluent-inspired interface (Light & Dark themes) with multi-layer compositing, `libmypaint` artistic brushes, deterministic Pixel Art tools, 2D vector shapes via `PlutoVG`, native OpenRaster (`.ora`) project support, and Aseprite-aligned keyboard shortcuts.

| Light Mode | Dark Mode |
| :---: | :---: |
| ![Golden Paint Light Mode](docs/screenshots/light_en.png) | ![Golden Paint Dark Mode](docs/screenshots/dark_en.png) |

---

## Features

- **Artistic Brushes & Pixel Art (`Brushes`)**
  - 9 brush & drawing tools powered by `libmypaint` (ISC) and deterministic pixel rasterizers: *Marker*, *Calligraphy pen*, *Oil brush*, *Watercolor*, *Pixel pen*, *Graphite pencil*, *Eraser*, *Crayon*, *Spray can*, plus *Fill bucket* (contiguous & global tolerance) and *Eyedropper*.
  - Square / Round pixel tips, **Pixel-Perfect** 1-pixel stroke deduplication, stylus/tablet pressure support, live brush cursor preview, and toggleable high-zoom pixel grid.
- **Multi-Layer Engine (`Layers`)**
  - Up to 64 layers (with a 1 GiB memory safety guard), per-layer opacity, visibility toggle, inline rename, reorder, duplicate, merge down, and 7 blend modes (*Normal*, *Multiply*, *Screen*, *Overlay*, *Darken*, *Lighten*, *Difference*).
- **2D Vector Shapes & Curves (`2D Shapes`)**
  - Lines, 3/4/5-point Bézier curves, arrows, polygons, stars, hearts, lightning, and speech bubbles rasterized via `PlutoVG` (MIT), with outline/fill opacity, Pixel-Perfect toggle, rotation, flip, live drag handles, `Delete`/`Backspace` cancel, and `Ctrl+C` / `Ctrl+X` / `Ctrl+V` shape clipboard support.
- **Selection, Lasso & Crop**
  - Rectangular selection, freehand lasso, floating layer transforms (move, rotate 90°, flip H/V), cut/copy/paste via system clipboard, crop to selection or aspect ratio presets, and canvas resize/resample with Nearest-Neighbor (Pixel Art) or smooth interpolation.
- **Custom Stickers, 2D Text & Non-Destructive Filters**
  - Custom user sticker library supporting PNG, JPG, and SVG imports or direct creation from any active selection, with persistent storage, deletion, opacity, rotation, and flip controls; rich 2D text boxes with system font picker, style, alignment, and rotation; 16 live color filter presets with adjustable intensity.
- **OpenRaster (`.ora`) & Export**
  - Native atomic `.ora` project save/load (compatible with Krita, MyPaint, GIMP) with security hardening against path traversal and decompression bombs.
  - Export to **PNG**, **JPEG**, **WebP**, **BMP**, and **TIFF** with quality, transparency/background flattening, and proportion-locked dimension controls, plus printing & PDF export.
  - Crash recovery via automatic background `.ora` snapshots and customizable defaults.
- **Light & Dark Themes + Bilingual UI (EN / PT-PT)**
  - Reactive Light and Dark modes with WCAG AA (`>= 4.5:1`) contrast across every panel, modal, and uniform Fluent tooltip.
  - **English (`en`)** by default and **European Portuguese (`pt`)** built-in, with a first-launch welcome language selector and instant 1-click Language & Theme toggles in *Settings* (no restart required).

---

## Development Transparency (*Vibe Coding* + Engineering Safeguards)

Golden Paint was built using an AI-assisted (*vibe coding*) workflow guided by human architectural direction and strict automated verification. To keep quality high and prevent regressions, every feature and bug fix in this repository is backed by:

- **50 automated CTest suites** (core C++20 engine, OpenRaster security/fuzz/cross-compatibility tests, offscreen Qt Quick UI interaction tests, WCAG AA contrast audits, and bilingual localization checks).
- **Zero-warning Release builds** (`-Wall -Wextra` on GCC/Clang, clean MSVC builds) and **zero QML/Qt runtime warnings** verified on `--self-test`.
- **AddressSanitizer & UndefinedBehaviorSanitizer** verification across core, I/O, and UI test targets.
- **Strict clean-room & permissive licensing**: 100% MIT project code, zero GPL/LGPL dependencies (`tools/check_no_gpl.sh`), and verified open-licensed third-party components documented in [`THIRD_PARTY`](THIRD_PARTY).

---

## Keyboard Shortcuts (Aseprite-Aligned)

Shortcuts are automatically suspended while typing inside a 2D Text box or when a modal dialog is open.

| Category | Shortcut | Action |
| :--- | :--- | :--- |
| **Tools** | `B` | Pixel pen / Brush |
| | `E` | Eraser |
| | `G` | Fill bucket |
| | `I` (or hold `Alt`) | Eyedropper |
| | `M` | Rectangular selection |
| | `Q` | Freehand lasso |
| | `C` | Crop canvas |
| | `L` | Straight line |
| | `U` / `Shift+U` | Rectangle / Ellipse |
| | `T` | 2D Text |
| | Hold `Space` + Drag | Pan viewport |
| **Brush & Canvas** | `[` / `]` | Decrease / Increase brush or eraser size |
| | `Shift+H` / `Shift+V` | Flip horizontally / vertically (active selection, shape, sticker, or canvas) |
| | `Shift+N` | Add new layer |
| | `Ctrl+'` | Toggle pixel grid |
| **View** | `1` – `6` | Zoom 100%, 200%, 300%, 400%, 800%, 1600% |
| | `+` / `-` | Zoom in / Zoom out |
| | `Ctrl+0` | Fit canvas to window |
| | `Tab` | Show / Hide side panel |
| **Edit & Active Overlays** | `Ctrl+Z` / `Ctrl+Y` | Undo / Redo |
| | `Ctrl+C` / `Ctrl+X` / `Ctrl+V` | Copy / Cut / Paste (selections and active 2D shapes) |
| | `Delete` / `Backspace` | Delete selection, or cancel active 2D shape / sticker |
| | `Enter` / `Escape` | Commit / Cancel active shape, sticker, crop, or floating selection |
| **File** | `Ctrl+N` / `Ctrl+O` | New / Open |
| | `Ctrl+S` / `Ctrl+Shift+S` | Save / Save as |
| | `Ctrl+Shift+E` / `Ctrl+P` | Export image / Print |

---

## Building from Source

### Linux (Debian / Ubuntu)

```bash
sudo apt-get update
sudo apt-get install -y \
  cmake ninja-build g++ pkg-config \
  libzip-dev libglib2.0-dev libjson-c-dev libcups2-dev \
  libqt6svg6-dev qt6-base-dev qt6-declarative-dev qt6-image-formats-plugins \
  qml6-module-qtquick qml6-module-qtquick-controls \
  qml6-module-qtquick-layouts qml6-module-qtquick-templates \
  qml6-module-qtqml-workerscript

cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/src/app/golden_paint
```

### Linux (Arch / Fedora)

Ensure **CMake >= 3.20**, **Ninja**, **GCC/Clang (C++20)**, **Qt 6** (`Base`, `Declarative`, `QuickControls2`, `Svg`, `PrintSupport`, `ImageFormats`), **libzip**, **glib2**, and **json-c** are installed, then run the same `cmake` commands above.

### Running Tests

```bash
QT_QPA_PLATFORM=offscreen ctest --test-dir build -j$(nproc) --output-on-failure
QT_QPA_PLATFORM=offscreen ./build/src/app/golden_paint --self-test
```

### Flatpak (Linux)

```bash
flatpak-builder --user --force-clean --install flatpak-build-dir \
  tools/packaging/flatpak/io.github.golden_paint.GoldenPaint.yml
flatpak run io.github.golden_paint.GoldenPaint
```

### Windows (MSVC + Qt 6 + vcpkg)

```powershell
vcpkg install libzip:x64-windows glib:x64-windows json-c:x64-windows pkgconf:x64-windows

cmake -B build -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_INSTALLATION_ROOT/scripts/buildsystems/vcpkg.cmake" `
  -DCMAKE_PREFIX_PATH="$env:Qt6_DIR"

cmake --build build --config Release
.\build\src\app\Release\golden_paint.exe
```

---

## License

Golden Paint is licensed under the **[MIT License](LICENSE)**.  
Third-party libraries and open-licensed assets (Phosphor Icons, `libmypaint`, `mypaint-brushes`, `PlutoVG`) are listed with their respective licenses in [`THIRD_PARTY`](THIRD_PARTY).
