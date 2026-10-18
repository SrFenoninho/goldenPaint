#include "golden/canvas.h"
#include "golden/undo_stack.h"

#include <cassert>
#include <iostream>

void testResizeLarger() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    canvas.setPixel(5, 5, {255, 0, 0, 255});
    canvas.setPixel(19, 19, {0, 255, 0, 255});

    bool ok = canvas.resize(30, 40, {0, 0, 255, 255});
    assert(ok);
    assert(canvas.width() == 30);
    assert(canvas.height() == 40);
    assert(canvas.rawData().size() == 30 * 40 * 4);

    assert((canvas.pixel(5, 5) == golden::Color{255, 0, 0, 255}));
    assert((canvas.pixel(19, 19) == golden::Color{0, 255, 0, 255}));
    assert((canvas.pixel(25, 25) == golden::Color{0, 0, 255, 255}));
    assert((canvas.pixel(29, 39) == golden::Color{0, 0, 255, 255}));
}

void testResizeSmaller() {
    golden::Canvas canvas(30, 30, {255, 255, 255, 255});
    canvas.setPixel(2, 2, {12, 34, 56, 255});
    canvas.setPixel(25, 25, {99, 88, 77, 255});

    bool ok = canvas.resize(10, 15);
    assert(ok);
    assert(canvas.width() == 10);
    assert(canvas.height() == 15);
    assert(canvas.rawData().size() == 10 * 15 * 4);

    assert((canvas.pixel(2, 2) == golden::Color{12, 34, 56, 255}));
    assert((canvas.pixel(25, 25) == golden::Color{0, 0, 0, 0}));
}

void testResizeInvalid() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    canvas.setPixel(1, 1, {100, 100, 100, 255});
    const auto before = canvas.rawData();

    assert(!canvas.resize(0, 20));
    assert(!canvas.resize(20, 0));
    assert(!canvas.resize(-5, -10));

    assert(canvas.width() == 20);
    assert(canvas.height() == 20);
    assert(canvas.rawData() == before);
}

void testCanvasOnePixel() {
    golden::Canvas canvas(1, 1, {200, 150, 100, 255});
    assert(canvas.width() == 1);
    assert(canvas.height() == 1);
    assert((canvas.pixel(0, 0) == golden::Color{200, 150, 100, 255}));

    canvas.setPixel(0, 0, {10, 20, 30, 255});
    assert((canvas.pixel(0, 0) == golden::Color{10, 20, 30, 255}));

    bool ok = canvas.resize(2, 2);
    assert(ok);
    assert(canvas.width() == 2);
    assert(canvas.height() == 2);
    assert((canvas.pixel(0, 0) == golden::Color{10, 20, 30, 255}));
}

void testCanvasResizeUndoRedo() {
    golden::Canvas canvas(15, 15, {255, 255, 255, 255});
    canvas.setPixel(3, 3, {255, 0, 0, 255});
    golden::UndoStack undoStack(canvas);

    const int oldW = canvas.width();
    const int oldH = canvas.height();
    const auto oldData = canvas.rawData();

    canvas.resize(25, 30, {0, 255, 0, 255});
    const int newW = canvas.width();
    const int newH = canvas.height();
    const auto newData = canvas.rawData();

    undoStack.push(std::make_unique<golden::CanvasResizeCommand>(oldW, oldH, oldData, newW, newH, newData));
    assert(undoStack.canUndo());

    undoStack.undo();
    assert(canvas.width() == oldW);
    assert(canvas.height() == oldH);
    assert(canvas.rawData() == oldData);
    assert((canvas.pixel(3, 3) == golden::Color{255, 0, 0, 255}));

    undoStack.redo();
    assert(canvas.width() == newW);
    assert(canvas.height() == newH);
    assert(canvas.rawData() == newData);
}


void testResizeBackgroundColorNonZero() {
    golden::Canvas canvas(10, 10, {255, 255, 255, 255});
    bool ok = canvas.resize(20, 20, {255, 128, 64, 255});
    assert(ok);
    assert((canvas.pixel(15, 15) == golden::Color{255, 128, 64, 255}));
}

void testCanvasResizeCommandMemorySize() {
    golden::Canvas canvas(10, 10);
    golden::CanvasResizeCommand cmd(10, 10, canvas.rawData(), 20, 20, std::vector<uint8_t>(20 * 20 * 4));
    assert(cmd.memorySize() >= sizeof(cmd) + 10 * 10 * 4 + 20 * 20 * 4);
}

int main() {
    testResizeLarger();
    testResizeBackgroundColorNonZero();
    testCanvasResizeCommandMemorySize();
    testResizeSmaller();
    testResizeInvalid();
    testCanvasOnePixel();
    testCanvasResizeUndoRedo();
    std::cout << "test_canvas_resize: todos os testes passaram\n";
    return 0;
}
