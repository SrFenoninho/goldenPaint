#include "golden/canvas.h"
#include "golden/undo_stack.h"

#include "check.h"
#include <iostream>

void testResizeLarger() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    canvas.setPixel(5, 5, {255, 0, 0, 255});
    canvas.setPixel(19, 19, {0, 255, 0, 255});

    bool ok = canvas.resize(30, 40, {0, 0, 255, 255});
    CHECK(ok);
    CHECK(canvas.width() == 30);
    CHECK(canvas.height() == 40);
    CHECK(canvas.rawData().size() == 30 * 40 * 4);

    CHECK((canvas.pixel(5, 5) == golden::Color{255, 0, 0, 255}));
    CHECK((canvas.pixel(19, 19) == golden::Color{0, 255, 0, 255}));
    CHECK((canvas.pixel(25, 25) == golden::Color{0, 0, 255, 255}));
    CHECK((canvas.pixel(29, 39) == golden::Color{0, 0, 255, 255}));
}

void testResizeSmaller() {
    golden::Canvas canvas(30, 30, {255, 255, 255, 255});
    canvas.setPixel(2, 2, {12, 34, 56, 255});
    canvas.setPixel(25, 25, {99, 88, 77, 255});

    bool ok = canvas.resize(10, 15);
    CHECK(ok);
    CHECK(canvas.width() == 10);
    CHECK(canvas.height() == 15);
    CHECK(canvas.rawData().size() == 10 * 15 * 4);

    CHECK((canvas.pixel(2, 2) == golden::Color{12, 34, 56, 255}));
    CHECK((canvas.pixel(25, 25) == golden::Color{0, 0, 0, 0}));
}

void testResizeInvalid() {
    golden::Canvas canvas(20, 20, {255, 255, 255, 255});
    canvas.setPixel(1, 1, {100, 100, 100, 255});
    const auto before = canvas.rawData();

    CHECK(!canvas.resize(0, 20));
    CHECK(!canvas.resize(20, 0));
    CHECK(!canvas.resize(-5, -10));

    CHECK(canvas.width() == 20);
    CHECK(canvas.height() == 20);
    CHECK(canvas.rawData() == before);
}

void testCanvasOnePixel() {
    golden::Canvas canvas(1, 1, {200, 150, 100, 255});
    CHECK(canvas.width() == 1);
    CHECK(canvas.height() == 1);
    CHECK((canvas.pixel(0, 0) == golden::Color{200, 150, 100, 255}));

    canvas.setPixel(0, 0, {10, 20, 30, 255});
    CHECK((canvas.pixel(0, 0) == golden::Color{10, 20, 30, 255}));

    bool ok = canvas.resize(2, 2);
    CHECK(ok);
    CHECK(canvas.width() == 2);
    CHECK(canvas.height() == 2);
    CHECK((canvas.pixel(0, 0) == golden::Color{10, 20, 30, 255}));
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
    CHECK(undoStack.canUndo());

    undoStack.undo();
    CHECK(canvas.width() == oldW);
    CHECK(canvas.height() == oldH);
    CHECK(canvas.rawData() == oldData);
    CHECK((canvas.pixel(3, 3) == golden::Color{255, 0, 0, 255}));

    undoStack.redo();
    CHECK(canvas.width() == newW);
    CHECK(canvas.height() == newH);
    CHECK(canvas.rawData() == newData);
}


void testResizeBackgroundColorNonZero() {
    golden::Canvas canvas(10, 10, {255, 255, 255, 255});
    bool ok = canvas.resize(20, 20, {255, 128, 64, 255});
    CHECK(ok);
    CHECK((canvas.pixel(15, 15) == golden::Color{255, 128, 64, 255}));
}

void testCanvasResizeCommandMemorySize() {
    golden::Canvas canvas(10, 10);
    golden::CanvasResizeCommand cmd(10, 10, canvas.rawData(), 20, 20, std::vector<uint8_t>(20 * 20 * 4));
    CHECK(cmd.memorySize() >= sizeof(cmd) + 10 * 10 * 4 + 20 * 20 * 4);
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
