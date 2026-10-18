#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/flood_fill.h"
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

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), stateBefore, stateAfter));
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

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), state0, state1));
    undoStack.undo();
    assert(undoStack.canRedo());

    canvas.setPixel(2, 2, {0, 255, 0, 255});
    const auto state2 = canvas.rawData();
    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), state0, state2));

    assert(!undoStack.canRedo());
}

void testSmallStrokeOnLargeCanvasMemory() {
    golden::Canvas canvas(4000, 4000, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);

    const auto before = canvas.rawData();

    golden::SimpleBrush brush({10, 20, 30, 255}, 4);
    brush.paintLine(canvas, {10, 10}, {20, 20});

    const auto after = canvas.rawData();

    auto cmd = std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), before, after);
    assert(cmd->memorySize() < 1024 * 1024);

    undoStack.push(std::move(cmd));
    assert(undoStack.memoryUsage() < 1024 * 1024);

    undoStack.undo();
    assert((canvas.pixel(15, 15) == golden::Color{255, 255, 255, 255}));

    undoStack.redo();
    assert((canvas.pixel(15, 15) == golden::Color{10, 20, 30, 255}));
}

void testBudgetWithManySteps() {
    golden::Canvas canvas(100, 100, {255, 255, 255, 255});
    const size_t budget = 10 * 1024;
    golden::UndoStack undoStack(canvas, budget);

    for (int i = 0; i < 200; ++i) {
        const auto before = canvas.rawData();
        canvas.setPixel(i % 100, (i * 3) % 100, {static_cast<uint8_t>(i % 256), 0, 0, 255});
        const auto after = canvas.rawData();
        undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), before, after));
        assert(undoStack.memoryUsage() <= undoStack.maxMemoryBytes());
    }

    assert(undoStack.undoCount() > 0);
    assert(undoStack.canUndo());
}

void testSingleStepLargerThanBudgetStaysInHistory() {
    golden::Canvas canvas(100, 100, {255, 255, 255, 255});
    const size_t tinyBudget = 100;
    golden::UndoStack undoStack(canvas, tinyBudget);

    const auto before = canvas.rawData();
    golden::SimpleBrush brush({50, 60, 70, 255}, 10);
    brush.paintLine(canvas, {10, 10}, {50, 50});
    const auto after = canvas.rawData();

    auto cmd = std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), before, after);
    assert(cmd->memorySize() > tinyBudget);

    undoStack.push(std::move(cmd));
    assert(undoStack.undoCount() == 1);
    assert(undoStack.canUndo());

    undoStack.undo();
    assert(canvas.rawData() == before);
}

void testLargeFloodFillUndo() {
    golden::Canvas canvas(1000, 1000, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);

    const auto before = canvas.rawData();
    golden::floodFill(canvas, {500, 500}, {123, 45, 67, 255});
    const auto after = canvas.rawData();

    assert((canvas.pixel(0, 0) == golden::Color{123, 45, 67, 255}));
    assert((canvas.pixel(999, 999) == golden::Color{123, 45, 67, 255}));

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), before, after));
    assert(undoStack.canUndo());

    undoStack.undo();
    assert(canvas.rawData() == before);
    assert((canvas.pixel(0, 0) == golden::Color{255, 255, 255, 255}));

    undoStack.redo();
    assert(canvas.rawData() == after);
}

int main() {
    testUndoRedoByteForByte();
    testNewOperationClearsRedo();
    testSmallStrokeOnLargeCanvasMemory();
    testBudgetWithManySteps();
    testSingleStepLargerThanBudgetStaysInHistory();
    testLargeFloodFillUndo();
    std::cout << "test_undo: todos os testes passaram\n";
    return 0;
}
