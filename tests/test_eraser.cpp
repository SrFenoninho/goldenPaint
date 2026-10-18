#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/undo_stack.h"

#include <cassert>
#include <iostream>


void testEraserSizeOne() {
    golden::Canvas canvas(10, 10, {255, 0, 0, 255});
    golden::Eraser eraser(1, {0, 0, 0, 0});
    eraser.paintPoint(canvas, {5, 5});
    assert((canvas.pixel(5, 5) == golden::Color{0, 0, 0, 0}));
}

void testEraserBasic() {
    golden::Canvas canvas(20, 20, {255, 0, 0, 255});
    golden::Eraser eraser(2, {0, 0, 0, 0});

    eraser.paintPoint(canvas, {10, 10});
    assert((canvas.pixel(10, 10) == golden::Color{0, 0, 0, 0}));
}

void testEraserBounds() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    golden::Eraser eraser(4, {0, 0, 0, 0});

    eraser.paintLine(canvas, {-5, -5}, {0, 0});
    assert((canvas.pixel(0, 0) == golden::Color{0, 0, 0, 0}));

    eraser.paintLine(canvas, {19, 19}, {25, 25});
    assert((canvas.pixel(19, 19) == golden::Color{0, 0, 0, 0}));
}

void testEraserUndoRedo() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);
    golden::Eraser eraser(2, {0, 0, 0, 0});

    const auto before = canvas.rawData();
    eraser.paintLine(canvas, {5, 5}, {10, 5});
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
    testEraserSizeOne();
    testEraserBasic();
    testEraserBounds();
    testEraserUndoRedo();
    std::cout << "test_eraser: todos os testes passaram\n";
    return 0;
}
