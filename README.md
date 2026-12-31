# PixelForge

**PixelForge** is a lightweight, fast desktop pixel-art editor and sprite creator written in **C++17** using **raylib**, designed for clean pixel-level drawing, project saving, and transparent PNG sprite export.

Created by **Abdullah Tariq** as a Semester 1 Fundamentals of Computer Programming project.

---

## Features

- **Multiple Canvas Sizes:** Create `16x16`, `32x32`, `64x64`, or `128x128` pixel canvases.
- **Brush & Eraser with Custom Sprite Cursors:** Paint and erase smoothly with zero gaps (Bresenham line interpolation) in `1 px`, `2 px`, `4 px`, and `8 px` brush sizes, featuring custom Brush and Eraser cursor sprites.
- **Shape Tools with Live Preview:** Draw **Lines**, **Rectangles**, and **Ellipses** (outline or filled) with instant preview and `Esc` cancellation.
- **Flood Fill & Color Picker:** Non-recursive queue-based flood fill (`Fill`) and on-canvas color sampling (`Picker`).
- **Color Controls:** Primary & Secondary colors (left/right mouse buttons), one-click swap, a 16-color palette, and live **RGBA** sliders with alpha transparency preview.
- **History:** Up to **50-step Undo / Redo** and **Clear** across all drawing tools.
- **Viewport & Interface:** Studio gradient workspace with subtle dot grid, whole-number sharp pixel zooming (`TEXTURE_FILTER_POINT`), panning (Arrow keys, `Space + Drag`, or Middle Mouse), auto-fit (`0`), toggleable pixel grid (`G`), hover pixel outline, and live status bar.
- **Save, Open & PNG Export:** Custom validated binary `.pxf` project files (`saves/`) and true-size transparent `.png` export (`exports/`).
- **Unsaved-Work Protection:** Warns before discarding unsaved edits on **New**, **Open**, or closing the window.

---

## Download & Run (Windows)

1. Download **`PixelArtEditor-Windows.zip`** from the [Releases](../../releases) page.
2. Extract the entire zip folder (keep `PixelForge.exe`, all `.dll` files, and `assets/` together in the same folder).
3. Double-click **`PixelForge.exe`**.

---

## Controls & Keyboard Shortcuts

### Mouse / Touchpad
| Input | Action |
|---|---|
| **Left Click / Drag** | Draw with Primary color (or pick Primary color) |
| **Right Click / Drag** | Draw with Secondary color (or pick Secondary color) |
| **Scroll Wheel / Two-Finger Scroll** | Zoom in/out around cursor |
| **Middle Click Drag / Space + Left Drag** | Pan the canvas |

### Keyboard
| Shortcut | Action |
|---|---|
| `B` or `P` | Brush tool |
| `E` | Eraser tool |
| `L` | Line tool |
| `R` | Rectangle tool |
| `O` | Ellipse tool |
| `F` | Flood Fill tool |
| `I` | Color Picker (Eyedropper) |
| `[` / `]` | Decrease / Increase brush size (`1, 2, 4, 8`) |
| `T` | Toggle shape Outline / Filled mode |
| `X` | Swap Primary and Secondary colors |
| `G` | Toggle Pixel Grid overlay |
| `=` / `-` | Zoom in / out (laptop friendly) |
| `Arrow Keys` | Pan canvas (laptop friendly) |
| `0` | Fit & center canvas in window |
| `Ctrl + Z` / `Ctrl + Y` | Undo / Redo |
| `Ctrl + N` | New canvas |
| `Ctrl + O` | Open `.pxf` project |
| `Ctrl + S` / `Ctrl + Shift + S` | Save / Save As `.pxf` |
| `Ctrl + E` | Export transparent `.png` |
| `Esc` | Cancel active shape drag or close dialog |

---

## Building from Source (Windows MSYS2 UCRT64)

### Prerequisites
Install the MSYS2 UCRT64 toolchain and raylib:

```bash
pacman -S --needed \
  git \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-raylib
```

### Compile & Run
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/PixelForge.exe
```

### Package Standalone `PixelArtEditor-Windows.zip`
```bash
mkdir -p dist/assets
cp build/PixelForge.exe dist/
cp -r build/assets/. dist/assets/
ldd build/PixelForge.exe | grep /ucrt64/bin/ | awk '{print $3}' | xargs -I{} cp {} dist/
```

---

## Project Structure

```text
PixelForge/
  CMakeLists.txt      Build configuration (C++17 + raylib)
  LICENSE             MIT License
  README.md           Project documentation
  assets/             Custom Brush & Eraser UI/cursor sprites
  src/
    main.cpp          Window setup & application entry point
    app.h / app.cpp   Layout, shortcuts, viewport, grid & cursors
    canvas.h / .cpp   Bounds-safe pixel buffer (vector<Color>)
    tools.h / .cpp    Brush, Bresenham line, shapes, flood fill, picker
    editor.h / .cpp   Active state, zoom/pan math, shape preview
    history.h / .cpp  50-step snapshot Undo / Redo
    fileio.h / .cpp   Binary .pxf serialization & PNG export
    dialogs.h / .cpp  Modal dialogs & unsaved-work protection
    ui.h / ui.cpp     Panels, swatches, RGBA sliders, font & sprites
    theme.h           Layout dimensions, palette, and theme colors
```

---

## License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.  
Copyright (c) 2026 **Abdullah Tariq**.
