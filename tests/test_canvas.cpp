#include "golden/brush.h"
#include "golden/canvas.h"

#include <cassert>
#include <iostream>

void testCanvasInitialization() {
    golden::Canvas canvas(100, 50);
    assert(canvas.width() == 100);
    assert(canvas.height() == 50);
    assert(canvas.rawData().size() == 100 * 50 * 4);

    const golden::Color white{255, 255, 255, 255};
    for (int y = 0; y < 50; ++y) {
        for (int x = 0; x < 100; ++x) {
            assert(canvas.pixel(x, y) == white);
            (void)white;
        }
    }

    golden::Color blue{0, 0, 255, 255};
    golden::Canvas canvasBlue(10, 10, blue);
    assert(canvasBlue.pixel(5, 5) == blue);
    (void)blue;
}

void testCanvasBounds() {
    golden::Canvas canvas(20, 20);
    golden::Color red{255, 0, 0, 255};

    canvas.setPixel(-1, 0, red);
    canvas.setPixel(0, -1, red);
    canvas.setPixel(20, 0, red);
    canvas.setPixel(0, 20, red);

    assert((canvas.pixel(-1, 0) == golden::Color{0, 0, 0, 0}));
    assert((canvas.pixel(20, 20) == golden::Color{0, 0, 0, 0}));

    canvas.setPixel(10, 10, red);
    assert(canvas.pixel(10, 10) == red);
}


void testSimpleBrushThickness() {
    golden::Canvas canvas(50, 50, {255, 255, 255, 255});
    golden::Color black{0, 0, 0, 255};
    golden::SimpleBrush brush(black, 4);
    brush.paintPoint(canvas, {25, 25});

    assert(canvas.pixel(25, 25) == black);
    assert(canvas.pixel(27, 25) == black);
    assert((canvas.pixel(28, 25) == golden::Color{255, 255, 255, 255}));
}

void testSimpleBrushLine() {
    golden::Canvas canvas(50, 50, {255, 255, 255, 255});
    golden::Color black{0, 0, 0, 255};
    golden::SimpleBrush brush(black, 1);

    brush.paintLine(canvas, {10, 10}, {20, 10});

    for (int x = 10; x <= 20; ++x) {
        assert(canvas.pixel(x, 10) == black);
    }
    assert((canvas.pixel(9, 10) == golden::Color{255, 255, 255, 255}));
    assert((canvas.pixel(21, 10) == golden::Color{255, 255, 255, 255}));
    assert((canvas.pixel(15, 11) == golden::Color{255, 255, 255, 255}));

    brush.paintLine(canvas, {-5, -5}, {10, 10});
    assert(canvas.pixel(0, 0) == black);
}

int main() {
    testCanvasInitialization();
    testCanvasBounds();
    testSimpleBrushThickness();
    testSimpleBrushLine();
    std::cout << "test_canvas: todos os testes passaram\n";
    return 0;
}
