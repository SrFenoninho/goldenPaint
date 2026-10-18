#include "golden/canvas.h"
#include "golden/eyedropper.h"

#include <cassert>
#include <iostream>

void testEyeDropperExactColor() {
    golden::Canvas canvas(10, 10, {255, 255, 255, 255});
    canvas.setPixel(4, 5, {12, 34, 56, 78});

    const auto color = golden::sampleColor(canvas, {4, 5});
    assert((color == golden::Color{12, 34, 56, 78}));
    (void)color;
}

void testEyeDropperOutOfBounds() {
    golden::Canvas canvas(10, 10, {255, 255, 255, 255});
    const golden::Color fallback{99, 88, 77, 66};

    const auto c1 = golden::sampleColor(canvas, {-1, 5}, fallback);
    assert(c1 == fallback);
    (void)c1;

    const auto c2 = golden::sampleColor(canvas, {10, 10}, fallback);
    assert(c2 == fallback);
    (void)c2;
}

int main() {
    testEyeDropperExactColor();
    testEyeDropperOutOfBounds();
    std::cout << "test_eyedropper: todos os testes passaram\n";
    return 0;
}
