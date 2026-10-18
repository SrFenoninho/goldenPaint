#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/undo_stack.h"

#include <cassert>
#include <iostream>

void testUndoRedoByteForByte() {
    golden::Canvas canvas(30, 30, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);

    assert(!undoStack.canUndo());
    assert(!undoStack.canRedo());

    const auto stateBefore = canvas.rawData();

    golden::SimpleBrush brush({0, 0, 0, 255}, 2);
    brush.paintLine(canvas, {5, 5}, {15, 15});

    const auto stateAfter = canvas.rawData();
    assert(stateBefore != stateAfter);

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(stateBefore, stateAfter));
    assert(undoStack.canUndo());
    assert(!undoStack.canRedo());

    undoStack.undo();
    assert(canvas.rawData() == stateBefore);
    assert(!undoStack.canUndo());
    assert(undoStack.canRedo());

    undoStack.redo();
    assert(canvas.rawData() == stateAfter);
    assert(undoStack.canUndo());
    assert(!undoStack.canRedo());
}

void testNewOperationClearsRedo() {
    golden::Canvas canvas(20, 20);
    golden::UndoStack undoStack(canvas);

    const auto state0 = canvas.rawData();
    canvas.setPixel(1, 1, {255, 0, 0, 255});
    const auto state1 = canvas.rawData();

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(state0, state1));
    undoStack.undo();
    assert(undoStack.canRedo());

    canvas.setPixel(2, 2, {0, 255, 0, 255});
    const auto state2 = canvas.rawData();
    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(state0, state2));

    assert(!undoStack.canRedo());
}

int main() {
    testUndoRedoByteForByte();
    testNewOperationClearsRedo();
    std::cout << "test_undo: todos os testes passaram\n";
    return 0;
}
