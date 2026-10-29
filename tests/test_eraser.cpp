#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/undo_stack.h"

#include "check.h"
#include <iostream>


void testEraserSizeOne() {
    golden::Canvas canvas(10, 10, {255, 0, 0, 255});
    golden::Eraser eraser(1, {0, 0, 0, 0});
    eraser.setUseMyPaint(false);
    eraser.paintPoint(canvas, {5, 5});
    CHECK((canvas.pixel(5, 5) == golden::Color{0, 0, 0, 0}));
}

void testEraserBasic() {
    golden::Canvas canvas(20, 20, {255, 0, 0, 255});
    golden::Eraser eraser(2, {0, 0, 0, 0});
    eraser.setUseMyPaint(false);

    eraser.paintPoint(canvas, {10, 10});
    CHECK((canvas.pixel(10, 10) == golden::Color{0, 0, 0, 0}));
}

void testEraserBounds() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    golden::Eraser eraser(4, {0, 0, 0, 0});
    eraser.setUseMyPaint(false);

    eraser.paintLine(canvas, {-5, -5}, {0, 0});
    CHECK((canvas.pixel(0, 0) == golden::Color{0, 0, 0, 0}));

    eraser.paintLine(canvas, {19, 19}, {25, 25});
    CHECK((canvas.pixel(19, 19) == golden::Color{0, 0, 0, 0}));
}

void testEraserUndoRedo() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);
    golden::Eraser eraser(2, {0, 0, 0, 0});
    eraser.setUseMyPaint(false);

    const auto before = canvas.rawData();
    eraser.paintLine(canvas, {5, 5}, {10, 5});
    const auto after = canvas.rawData();
    CHECK(before != after);

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(before, after));
    CHECK(undoStack.canUndo());

    undoStack.undo();
    CHECK(canvas.rawData() == before);

    undoStack.redo();
    CHECK(canvas.rawData() == after);
}

int main() {
    testEraserSizeOne();
    testEraserBasic();
    testEraserBounds();
    testEraserUndoRedo();
    std::cout << "test_eraser: todos os testes passaram\n";
    return 0;
}
