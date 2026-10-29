#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/flood_fill.h"
#include "golden/layer_stack.h"
#include "golden/undo_stack.h"

#include "check.h"
#include <iostream>

void testUndoRedoByteForByte() {
    golden::Canvas canvas(30, 30, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);

    CHECK(!undoStack.canUndo());
    CHECK(!undoStack.canRedo());

    const auto stateBefore = canvas.rawData();

    golden::SimpleBrush brush({0, 0, 0, 255}, 2);
    brush.paintLine(canvas, {5, 5}, {15, 15});

    const auto stateAfter = canvas.rawData();
    CHECK(stateBefore != stateAfter);

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), stateBefore, stateAfter));
    CHECK(undoStack.canUndo());
    CHECK(!undoStack.canRedo());

    undoStack.undo();
    CHECK(canvas.rawData() == stateBefore);
    CHECK(!undoStack.canUndo());
    CHECK(undoStack.canRedo());

    undoStack.redo();
    CHECK(canvas.rawData() == stateAfter);
    CHECK(undoStack.canUndo());
    CHECK(!undoStack.canRedo());
}

void testNewOperationClearsRedo() {
    golden::Canvas canvas(20, 20);
    golden::UndoStack undoStack(canvas);

    const auto state0 = canvas.rawData();
    canvas.setPixel(1, 1, {255, 0, 0, 255});
    const auto state1 = canvas.rawData();

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), state0, state1));
    undoStack.undo();
    CHECK(undoStack.canRedo());

    canvas.setPixel(2, 2, {0, 255, 0, 255});
    const auto state2 = canvas.rawData();
    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), state0, state2));

    CHECK(!undoStack.canRedo());
}

void testSmallStrokeOnLargeCanvasMemory() {
    golden::Canvas canvas(4000, 4000, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);

    const auto before = canvas.rawData();

    golden::SimpleBrush brush({10, 20, 30, 255}, 4);
    brush.paintLine(canvas, {10, 10}, {20, 20});

    const auto after = canvas.rawData();

    auto cmd = std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), before, after);
    CHECK(cmd->memorySize() < 1024 * 1024);

    undoStack.push(std::move(cmd));
    CHECK(undoStack.memoryUsage() < 1024 * 1024);

    undoStack.undo();
    CHECK((canvas.pixel(15, 15) == golden::Color{255, 255, 255, 255}));

    undoStack.redo();
    CHECK((canvas.pixel(15, 15) == golden::Color{10, 20, 30, 255}));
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
        CHECK(undoStack.memoryUsage() <= undoStack.maxMemoryBytes());
    }

    CHECK(undoStack.undoCount() > 0);
    CHECK(undoStack.canUndo());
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
    CHECK(cmd->memorySize() > tinyBudget);

    undoStack.push(std::move(cmd));
    CHECK(undoStack.undoCount() == 1);
    CHECK(undoStack.canUndo());

    undoStack.undo();
    CHECK(canvas.rawData() == before);
}

void testLargeFloodFillUndo() {
    golden::Canvas canvas(1000, 1000, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas);

    const auto before = canvas.rawData();
    golden::floodFill(canvas, {500, 500}, {123, 45, 67, 255});
    const auto after = canvas.rawData();

    CHECK((canvas.pixel(0, 0) == golden::Color{123, 45, 67, 255}));
    CHECK((canvas.pixel(999, 999) == golden::Color{123, 45, 67, 255}));

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(canvas.width(), canvas.height(), before, after));
    CHECK(undoStack.canUndo());

    undoStack.undo();
    CHECK(canvas.rawData() == before);
    CHECK((canvas.pixel(0, 0) == golden::Color{255, 255, 255, 255}));

    undoStack.redo();
    CHECK(canvas.rawData() == after);
}

void testLayerStackInvalidationOnUndoRedo() {
    golden::LayerStack stack(30, 30);
    // Composicao inicial limpa a regiao suja
    const auto comp0 = stack.composite();
    CHECK(stack.dirtyRect().isEmpty());

    const auto before = stack.activeLayer().canvas().rawData();
    golden::SimpleBrush brush({200, 10, 20, 255}, 2);
    brush.paintLine(stack.activeLayer().canvas(), {2, 2}, {8, 8});
    const auto after = stack.activeLayer().canvas().rawData();
    CHECK(before != after);

    golden::PaintStrokeCommand cmd(stack.width(), stack.height(), before, after, static_cast<size_t>(stack.activeIndex()));

    // Desfazer: deve restaurar os pixeis E invalidar a stack
    cmd.undo(stack);
    CHECK(!stack.dirtyRect().isEmpty());
    const auto compUndo = stack.composite();
    CHECK(compUndo.rawData() == comp0.rawData());
    CHECK(stack.dirtyRect().isEmpty());

    // Refazer: deve reaplicar os pixeis E invalidar a stack
    cmd.redo(stack);
    CHECK(!stack.dirtyRect().isEmpty());
    const auto compRedo = stack.composite();
    CHECK(compRedo.rawData() != comp0.rawData());
}

int main() {
    testUndoRedoByteForByte();
    testNewOperationClearsRedo();
    testSmallStrokeOnLargeCanvasMemory();
    testBudgetWithManySteps();
    testSingleStepLargerThanBudgetStaysInHistory();
    testLargeFloodFillUndo();
    testLayerStackInvalidationOnUndoRedo();
    std::cout << "test_undo: todos os testes passaram\n";
    return 0;
}
