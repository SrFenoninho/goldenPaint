#include "golden/canvas.h"
#include "golden/flood_fill.h"
#include "golden/undo_stack.h"

#include <cassert>
#include <iostream>

void testFloodFillOutOfBounds() {
    golden::Canvas canvas(10, 10, {255, 255, 255, 255});
    const auto before = canvas.rawData();
    golden::floodFill(canvas, {-1, 0}, {255, 0, 0, 255});
    golden::floodFill(canvas, {10, 5}, {255, 0, 0, 255});
    assert(canvas.rawData() == before);
}

void testFloodFillSameColor() {
    golden::Canvas canvas(10, 10, {255, 255, 255, 255});
    const auto before = canvas.rawData();
    golden::floodFill(canvas, {5, 5}, {255, 255, 255, 255});
    assert(canvas.rawData() == before);
}

void testFloodFillSinglePixel() {
    golden::Canvas canvas(3, 3, {0, 0, 0, 255});
    canvas.setPixel(1, 1, {255, 255, 255, 255});

    golden::floodFill(canvas, {1, 1}, {255, 0, 0, 255});
    assert((canvas.pixel(1, 1) == golden::Color{255, 0, 0, 255}));
    assert((canvas.pixel(0, 1) == golden::Color{0, 0, 0, 255}));
    assert((canvas.pixel(2, 1) == golden::Color{0, 0, 0, 255}));
    assert((canvas.pixel(1, 0) == golden::Color{0, 0, 0, 255}));
    assert((canvas.pixel(1, 2) == golden::Color{0, 0, 0, 255}));
}

void testFloodFillEmptyCanvas() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    golden::floodFill(canvas, {0, 0}, {0, 255, 0, 255});

    const golden::Color green{0, 255, 0, 255};
    for (int y = 0; y < 20; ++y) {
        for (int x = 0; x < 20; ++x) {
            assert(canvas.pixel(x, y) == green);
            (void)green;
        }
    }
}

void testFloodFillEnclosedRegion() {
    golden::Canvas canvas(10, 10, {255, 255, 255, 255});
    const golden::Color black{0, 0, 0, 255};
    const golden::Color red{255, 0, 0, 255};

    for (int i = 2; i <= 6; ++i) {
        canvas.setPixel(i, 2, black);
        canvas.setPixel(i, 6, black);
        canvas.setPixel(2, i, black);
        canvas.setPixel(6, i, black);
    }

    golden::floodFill(canvas, {4, 4}, red);

    assert(canvas.pixel(4, 4) == red);
    assert(canvas.pixel(3, 3) == red);
    assert(canvas.pixel(2, 2) == black);
    assert((canvas.pixel(0, 0) == golden::Color{255, 255, 255, 255}));
    assert((canvas.pixel(8, 8) == golden::Color{255, 255, 255, 255}));
}

void testFloodFillLargeCanvasNonRecursive() {
    golden::Canvas canvas(4000, 4000, {255, 255, 255, 255});
    golden::floodFill(canvas, {2000, 2000}, {100, 150, 200, 255});
    assert((canvas.pixel(0, 0) == golden::Color{100, 150, 200, 255}));
    assert((canvas.pixel(3999, 3999) == golden::Color{100, 150, 200, 255}));
}

void testFloodFillUndoRedo() {
    golden::Canvas canvas(10, 10, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);

    const auto before = canvas.rawData();
    golden::floodFill(canvas, {0, 0}, {255, 0, 0, 255});
    const auto after = canvas.rawData();
    assert(before != after);

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(before, after));
    assert(undoStack.canUndo());

    undoStack.undo();
    assert(canvas.rawData() == before);

    undoStack.redo();
    assert(canvas.rawData() == after);
}

int main() {
    testFloodFillOutOfBounds();
    testFloodFillSameColor();
    testFloodFillSinglePixel();
    testFloodFillEmptyCanvas();
    testFloodFillEnclosedRegion();
    testFloodFillLargeCanvasNonRecursive();
    testFloodFillUndoRedo();
    std::cout << "test_flood_fill: todos os testes passaram\n";
    return 0;
}
