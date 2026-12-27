<div align="center">

<img src="assets/GoldenPaint.png" alt="Golden Paint Logo" width="96" height="96" />

# Golden Paint

**The iconic Windows 10 Paint 3D experience — reborn natively in C++20 & Qt 6 for Linux and Windows, with real Layers.**

[![Latest Release](https://img.shields.io/github/v/release/SrFenoninho/goldenPaint?style=flat-square&color=0067B8)](https://github.com/SrFenoninho/goldenPaint/releases/latest)
[![Builds](https://img.shields.io/github/actions/workflow/status/SrFenoninho/goldenPaint/release.yml?branch=master&style=flat-square&label=Cross-Platform%20Builds)](https://github.com/SrFenoninho/goldenPaint/actions/workflows/release.yml)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue?style=flat-square)](LICENSE)
[![C++20 + Qt 6](https://img.shields.io/badge/C%2B%2B20-Qt%206-41CD52?style=flat-square)](CMakeLists.txt)
[![Platforms](https://img.shields.io/badge/Platforms-Windows%20%7C%20Linux-5B3DD6?style=flat-square)](#download--install)
[![Vibe Coded](https://img.shields.io/badge/Built%20with-Vibe%20Coding-FF6B35?style=flat-square)](#vibe-coded--battle-tested)

[Download v2.0.0](https://github.com/SrFenoninho/goldenPaint/releases/latest) · [Features](#features) · [Shortcuts](#keyboard-shortcuts) · [Build from Source](#build-from-source)

</div>

---

<div align="center">
<table>
  <tr>
    <td align="center"><b>Light Mode (Default)</b></td>
    <td align="center"><b>Dark Mode</b></td>
  </tr>
  <tr>
    <td><img src="docs/screenshots/light_en.png" alt="Golden Paint Light Mode" /></td>
    <td><img src="docs/screenshots/dark_en.png" alt="Golden Paint Dark Mode" /></td>
  </tr>
</table>
</div>

## Why Golden Paint?

Microsoft discontinued Paint 3D — leaving a gap between overly barebones paint apps and overwhelming pro suites.

- **Familiar, zero-friction UI:** Sharp Windows 10 Fluent design (`0px` geometry), Paint 3D's exact 10 art tools, 18-color palette, and studio workspace — without the bloat.
- **Layers instead of gimmicks:** Replaces the 3D Shapes tab with a proper **multi-layer engine** (14 blend modes, opacity, merge, flatten, `.ora` projects).
- **Native speed, pixel precision:** Pure **C++20 + Qt 6** — starts instantly, zooms all the way down to **1 single pixel**, and supports both digital painting and crisp pixel art.

---

## Features

| Area | Highlights |
| :--- | :--- |
| **Art Tools (10)** | Marker, Calligraphy, Oil (color smudge), Watercolor, Pixel Pen (`floor()` + integer Bresenham + pixel cursor), Graphite Pencil, Eraser, Crayon, Spray Can, Fill Bucket (tolerance + contiguous), Eyedropper, stylus pressure & 4 material finishes. |
| **Layers** | Unlimited stack (up to 64), 14 blend modes (*Normal, Multiply, Screen, Overlay, Darken, Lighten, Color Dodge, Color Burn, Hard/Soft Light, Difference, Exclusion, Addition, Subtract*), thumbnails, `Delete` key removal, 60-step History scrubber. |
| **2D Shapes & Curves** | 24 closed shapes + 4 interactive Bézier lines/curves, floating resize/rotate/flip handles, crisp solid pixel rasterization on small canvases (`<= 48px`) and smooth anti-aliasing on large canvases. |
| **Selection & Crop** | Rectangular (with live drag preview), Lasso, Magic Select (flood-select), floating move/scale/rotate/flip (crisp nearest-neighbor scaling), interactive Crop with aspect presets (`16:9`, `4:3`, `1:1`, `9:16`, Custom). |
| **Text, Stickers & Effects** | Movable/resizable WYSIWYG 2D Text with custom background fill color, built-in Stickers & procedural Textures, 18 circular color filters + interactive **Light Wheel**, premultiplied Gaussian Blur & Unsharp Mask. |
| **Canvas & I/O** | Dynamic zoom down to 1 single pixel, true 1:1 canvas-pixel transparency checkerboard, native **OpenRaster (`.ora`)** multi-layer save/load, PNG/JPEG/WebP/BMP/TIFF export, Print/PDF, **EN / PT-PT** bilingual UI. |

---

## Download & Install

Grab the latest pre-built package for your OS from the [**GitHub Releases**](https://github.com/SrFenoninho/goldenPaint/releases/latest) page:

| Platform | Package | Quick Install / Run |
| :--- | :--- | :--- |
| **Windows (x64)** | `goldenPaint-*-win64.exe` | Run the installer (`Setup.exe`) |
| **Windows (Portable)** | `goldenPaint-*-win64.zip` | Unzip and launch `bin/goldenPaint.exe` |
| **Linux (Flatpak)** | `goldenPaint-*-x86_64.flatpak` | `flatpak install --user goldenPaint-*.flatpak` |
| **Linux (AppImage)** | `goldenPaint-*-x86_64.AppImage` | `chmod +x goldenPaint-*.AppImage && ./goldenPaint-*.AppImage` |
| **Arch Linux** | `goldenpaint-*.pkg.tar.zst` | `sudo pacman -U goldenpaint-*.pkg.tar.zst` |
| **Debian / Ubuntu** | `goldenpaint_*_amd64.deb` | `sudo apt install ./goldenpaint_*_amd64.deb` |
| **Fedora / RPM** | `goldenpaint-*.x86_64.rpm` | `sudo dnf install ./goldenpaint-*.x86_64.rpm` |

> Language (`English` / `Português`) and Theme (`Light` / `Dark`) can be switched anytime inside **Menu → Settings**.

---

## Vibe Coded & Battle-Tested

Golden Paint 2.0 was **100% vibe-coded with AI** — rapidly iterating from real screenshots, user feedback, and full architectural rewrites until the UX felt genuinely right.

Vibe coding doesn't have to mean fragile code. Every commit is backed by real engineering verification:

- **2-hour continuous ASan + UBSan fuzzing pass:** `12,576` adversarial rounds, **`274,136` invariant checks**, **0 bugs**, **0 memory/UB errors** (run it yourself with [`scripts/run_bug_hunter.py`](scripts/run_bug_hunter.py)).
- **Automated Engine & Offscreen UI Tests:** Full `QtTest` suites verifying brushes, pixel accuracy, layers, `.ora` roundtrips, zoom bounds, layout non-clipping, i18n, and small-canvas (`16×16` / `32×32`) workflows.
- **6-Platform CI/CD:** Automated builds for Windows (`Setup.exe` + `.zip`), Flatpak, AppImage, Arch, `.deb`, and `.rpm` via GitHub Actions.

---

## Keyboard Shortcuts

<details>
<summary><b>Click to expand shortcuts</b></summary>

| Action | Shortcut |
| :--- | :--- |
| Zoom In / Out / Fit / 100%–1600% | `Ctrl++` / `Ctrl+-` / `Ctrl+0` / `1`–`6` |
| Pan Canvas | `Space + Drag` or `Middle Mouse Drag` |
| Marker / Pixel Pen / Eraser / Fill / Eyedropper | `B` / `P` / `E` / `G` / `I` (or `Alt+Click`) |
| Brush Size Decrease / Increase | `[` / `]` |
| Select / Lasso / Crop | `M` / `Q` / `C` |
| Line / Rectangle / Circle / Text | `L` / `U` / `Shift+U` / `T` |
| New Layer / Delete Selected Layer | `Shift+N` / `Delete` (in Layers list) |
| Undo / Redo / History Bar | `Ctrl+Z` / `Ctrl+Y` (`Ctrl+Shift+Z`) / `Ctrl+H` |
| Flip Horizontal / Vertical | `Shift+H` / `Shift+V` |
| Pixel Grid / Toggle Side Panel | `Ctrl+G` / `Tab` |
| Commit / Cancel Text Box | `Ctrl+Enter` / `Escape` |
| New / Open / Save / Save `.ora` / Export / Print | `Ctrl+N` / `Ctrl+O` / `Ctrl+S` / `Ctrl+Shift+S` / `Ctrl+Shift+E` / `Ctrl+P` |

</details>

---

## Build from Source

### Dependencies
- C++20 compiler (GCC, Clang, or MSVC 2022)
- CMake `>= 3.22` & Ninja
- Qt 6 (`Core`, `Gui`, `Widgets`, `Svg`, `Xml`, `PrintSupport`, `Test`)
- `libzip`

### Linux
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure
./build/goldenPaint
```

### Run the Autonomous ASan + UBSan Bug-Hunter
```bash
python3 scripts/run_bug_hunter.py --minutes 10
```

---

## Credits & License

- Core brush masks, compositing math, Gaussian/unsharp filters, and OpenRaster I/O concepts are derived from [Krita](https://krita.org) (see [`THIRD_PARTY.md`](THIRD_PARTY.md)).
- Licensed under the **GNU General Public License v3.0 or later** ([`LICENSE`](LICENSE)).

<div align="center">
<sub>If Golden Paint saved you from missing Paint 3D, consider leaving a ⭐ on the repo!</sub>
</div>
