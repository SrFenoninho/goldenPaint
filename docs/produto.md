# Golden Paint

Open-source native **2D image and pixel art editor** with layers for Linux and Windows, built with **C++20**, **Qt 6 / QML**, and **CMake**.

All source code, icons, fonts, stickers, and UI copy are original or permissively licensed (MIT, ISC, Apache-2.0, CC0). No proprietary third-party code or assets are used.

## Architecture

- **Core (`libgolden`, namespace `golden`)**: Pure C++20 raster, layer stack, blend modes, undo/redo, selection, flood fill, color filters, `libmypaint` brush engine, and `PlutoVG` 2D vector shape rasterizer, completely decoupled from Qt.
- **Desktop App (`golden_paint`)**: Qt 6 / QML Fluent-inspired UI with reactive Light & Dark themes, EN / PT-PT bilingual interface, OpenRaster (`.ora`) atomic project I/O, PNG/JPEG/WebP/BMP/TIFF export, crash auto-save recovery, and Aseprite-aligned keyboard shortcuts.
- **2D & Pixel Art Focus**: 3D workflows, proprietary `.paint` files, online services, and telemetry are explicitly out of scope.

## Public Repository Scope

The public repository contains `src/`, `tests/`, `docs/`, `specs/`, and `tools/`. Local scratch folders (`analysis/`, `work/`, `input/`, `tests/golden`, `build*/`) are excluded via `.gitignore`.
