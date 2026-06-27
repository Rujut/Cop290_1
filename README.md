# Painter App — COP290

A vector graphics drawing application built with **C++17** and **Qt5**. Draw shapes, edit them, save as SVG, and reload them — all with full undo/redo support.

---

## Features

- **7 drawing tools** — Freehand, Rectangle, Circle, Line, Rounded Rectangle, Hexagon, Text
- **Select, move, and resize** any shape using mouse
- **Stroke and fill color** picker per shape
- **Undo / Redo** — every action (draw, move, resize, recolor) is a separate undoable step
- **Copy / Cut / Paste** with offset on paste
- **Save as SVG** — produces a valid, standards-compliant SVG file
- **Open SVG** — reloads all shapes from a saved file
- **New Window** — opens a fresh independent canvas

---

## Project Structure

```
Cop290_1/
├── CMakeLists.txt
└── src/
    ├── main.cpp                  # Entry point
    ├── mainwindow.h / .cpp       # Top menu bar (File, Edit)
    ├── mainwindow1.cpp           # Left toolbar (tool buttons)
    ├── canvas.h / .cpp           # Drawing canvas, event handling
    ├── canvas1.cpp               # Mouse event implementations
    │
    ├── model/                    # Shape data models
    │   ├── GraphicsObject.h      # Abstract base class for all shapes
    │   ├── Rectangle.h / .cpp
    │   ├── RoundedRectangle.h / .cpp
    │   ├── Circle.h / .cpp
    │   ├── Line.h / .cpp
    │   ├── Hexagon.h / .cpp
    │   ├── Freehand.h / .cpp
    │   └── TextObject.h / .cpp
    │
    ├── tools/                    # Drawing tool logic (press/move/release)
    │   ├── Tool.h                # Abstract base class for tools
    │   ├── FreehandTool.h / .cpp
    │   ├── RectangleTool.h / .cpp
    │   ├── CircleTool.h / .cpp
    │   ├── LineTool.h / .cpp
    │   ├── RoundedRectangleTool.h / .cpp
    │   ├── HexagonTool.h / .cpp
    │   └── TextTool.h / .cpp
    │
    └── svg/                      # Custom SVG read/write (no third-party libs)
        ├── SvgWriter.h / .cpp    # Serialises objects to SVG file
        └── SvgParser.h / .cpp    # Parses SVG file back into objects
```

---

## Architecture Overview

### `GraphicsObject` (abstract base)
Every shape inherits from this class. It defines 7 pure virtual methods every shape must implement:

| Method | Purpose |
|---|---|
| `draw(QPainter&)` | Renders shape onto canvas |
| `toSvg()` | Returns the SVG string for this shape |
| `contains(QPoint)` | Hit-test — is this point inside the shape? |
| `boundingRect()` | Returns bounding box (used for selection highlight) |
| `moveBy(dx, dy)` | Translates the shape |
| `resize(QPoint)` | Updates shape endpoint on drag |
| `clone()` | Deep-copies the shape (used by undo/redo and copy-paste) |

Stroke and fill colors are stored here as `strokeColor_` and `fillColor_` and shared by all shapes.

### `Canvas`
The central widget. Responsibilities:
- Holds `vector<shared_ptr<GraphicsObject>>` — the list of all drawn objects
- Delegates drawing actions to the active `Tool`
- Handles **selection** (right-click), **moving** and **resizing** (left-click drag)
- Manages the **undo/redo history** as a `vector<snapshot>` with a current index

### Undo / Redo — how it works
Uses a **snapshot pattern** with a single `vector` and an integer index:
- Every completed action calls `pushHistory()` which deep-clones all objects and appends the snapshot
- `undo()` decrements the index and restores that snapshot
- `redo()` increments the index
- Any new action while in the middle of history drops all future entries first

### `Tool` (abstract base)
Each tool implements three methods: `onPress`, `onMove`, `onRelease`. The tool holds a temporary preview shape during drawing, and on release adds the finished shape to the canvas's object list.

### SVG Parser / Writer
Written entirely from scratch with no third-party XML libraries:
- **Writer** — iterates objects and calls `toSvg()` on each, wraps in `<svg>` header
- **Parser** — reads the file line by line, detects tags (`<rect>`, `<circle>`, `<line>`, `<polyline>`, `<polygon>`, `<text>`), extracts attributes with `extractAttribute()`, and reconstructs the correct model object

SVG tag → model class mapping:

| SVG tag | Model class | Key attributes read |
|---|---|---|
| `<rect>` (rx=0) | `Rectangle` | x, y, width, height |
| `<rect>` (rx>0) | `RoundedRectangle` | x, y, width, height, rx |
| `<circle>` | `Circle` | cx, cy, r |
| `<line>` | `Line` | x1, y1, x2, y2 |
| `<polyline>` | `Freehand` | points |
| `<polygon>` | `Hexagon` | points (6 vertices → center+edge) |
| `<text>` | `TextObject` | x, y, font-size, text content |

---

## Dependencies

- **Qt5** (Widgets module)
- **CMake** 3.10+
- **C++17** compiler (g++ / clang++)

---

## Build & Run Instructions

### 1. Install Qt5

**Ubuntu / Debian:**
```bash
sudo apt update
sudo apt install qt5-default qtbase5-dev cmake build-essential
```
### 2. Clone / navigate to the project

```bash
cd Cop290_1
```

---

### 3. Build

```bash
mkdir -p build
cd build
cmake ..
make
```

If Qt5 is not found automatically, specify its path:
```bash
cmake .. -DCMAKE_PREFIX_PATH=/path/to/qt5
# Example on Ubuntu: -DCMAKE_PREFIX_PATH=/usr/lib/x86_64-linux-gnu/cmake/Qt5
```

---

### 4. Run

```bash
./painter
```

---

## How to Use

### Drawing a shape
1. Click a tool in the **left toolbar** (e.g. Rectangle)
2. **Left-click and drag** on the canvas to draw
3. Release to finalise the shape

### Selecting a shape
- **Right-click** on a shape to select it — a magenta dashed box appears around it

### Moving a shape
- Right-click to select, then **left-click and drag** anywhere inside the shape

### Resizing a shape
- Right-click to select, then **left-click and drag** on the border zone (within 6px of the edge)

### Changing colors
- Right-click a shape to select it
- Go to **Edit → Stroke Color** or **Edit → Fill Color**
- Pick a color from the dialog

### Undo / Redo
- **Edit → Undo** or `Ctrl+Z`
- **Edit → Redo** or `Ctrl+Y`
- Every draw, move, resize, and recolor is a separate undo step

### Copy / Cut / Paste
- Right-click to select a shape
- **Edit → Copy** (`Ctrl+C`), **Cut** (`Ctrl+X`), **Paste** (`Ctrl+V`)
- Pasted shape appears offset by 10px from the original

### Saving
- **File → Save** — choose a filename, saves as `.svg`
- The SVG file is valid and renders correctly in any browser or SVG viewer

### Opening
- **File → Open** — select a `.svg` file previously saved by this app
- All shapes are restored with their colors and positions

### New Window
- **File → New** — opens a fresh empty canvas in a new independent window

---

## Known Limitations

- SVG files saved by other applications may not load correctly — the parser only handles the specific SVG subset this app writes
- Text resize (drag on border) changes font size rather than repositioning — this is intentional
- Freehand strokes cannot be resized, only moved

---

## Assignment Note

This project implements its own XML/SVG parser and writer from scratch using only C++ standard library (`ifstream`, `stringstream`, string search) — no third-party XML or SVG parsing libraries are used, in compliance with assignment requirements.