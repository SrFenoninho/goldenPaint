#include "check.h"
#include "golden/canvas.h"
#include "golden/layer_stack.h"
#include "golden/undo_stack.h"

#include <cmath>
#include <iostream>
#include <vector>

namespace {

void testNonSquareRotation() {
    golden::LayerStack stack(800, 600, {255, 255, 255, 255});
    stack.activeLayer().canvas().setPixel(100, 200, {10, 20, 30, 255});

    // Calculo manual da rotacao horaria em tela 800x600:
    // newX = h - 1 - y = 600 - 1 - 200 = 399
    // newY = x = 100
    stack.rotate90(true);
    CHECK(stack.width() == 600);
    CHECK(stack.height() == 800);
    CHECK(stack.activeLayer().canvas().pixel(399, 100) == (golden::Color{10, 20, 30, 255}));

    // Calculo manual da rotacao anti-horaria em tela 600x800 (retorno ao ponto inicial):
    // newX = y = 100
    // newY = w - 1 - x = 600 - 1 - 399 = 200
    stack.rotate90(false);
    CHECK(stack.width() == 800);
    CHECK(stack.height() == 600);
    CHECK(stack.activeLayer().canvas().pixel(100, 200) == (golden::Color{10, 20, 30, 255}));
}

void testOneDimensionalBounds() {
    // 1x100 -> 100x1
    golden::Canvas c1(1, 100, {0, 0, 0, 0});
    c1.setPixel(0, 42, {50, 60, 70, 255});

    // Calculo manual de rotacao horaria de 1x100: newX = 100 - 1 - 42 = 57, newY = 0
    c1.rotate90(true);
    CHECK(c1.width() == 100);
    CHECK(c1.height() == 1);
    CHECK(c1.pixel(57, 0) == (golden::Color{50, 60, 70, 255}));

    // 100x1 -> 1x100 sem estouro de buffer
    // Calculo manual de rotacao horaria de 100x1: newX = 1 - 1 - 0 = 0, newY = 57
    c1.rotate90(true);
    CHECK(c1.width() == 1);
    CHECK(c1.height() == 100);
    CHECK(c1.pixel(0, 57) == (golden::Color{50, 60, 70, 255}));
}

void testMultiLayerPreservation() {
    golden::LayerStack stack(60, 40, {255, 255, 255, 255});
    CHECK(stack.addLayer("Camada 2"));
    CHECK(stack.addLayer("Camada 3"));

    stack.setLayerVisibility(1, false);
    stack.setLayerOpacity(1, 0.6f);
    stack.setLayerBlendMode(1, golden::BlendMode::Multiply);

    stack.setLayerVisibility(2, true);
    stack.setLayerOpacity(2, 0.4f);
    stack.setLayerBlendMode(2, golden::BlendMode::Screen);

    // Rotacao e inversao atuam sobre todas as camadas preservando atributos
    stack.rotate90(true);
    stack.flip(true);

    CHECK(stack.width() == 40);
    CHECK(stack.height() == 60);
    for (size_t i = 0; i < stack.layerCount(); ++i) {
        CHECK(stack.layer(i).canvas().width() == 40);
        CHECK(stack.layer(i).canvas().height() == 60);
    }

    CHECK(stack.layer(0).isVisible() == true);
    CHECK(stack.layer(0).blendMode() == golden::BlendMode::Normal);

    CHECK(stack.layer(1).isVisible() == false);
    CHECK(stack.layer(1).blendMode() == golden::BlendMode::Multiply);
    CHECK(std::abs(stack.layer(1).opacity() - 0.6f) < 0.01f);

    CHECK(stack.layer(2).isVisible() == true);
    CHECK(stack.layer(2).blendMode() == golden::BlendMode::Screen);
    CHECK(std::abs(stack.layer(2).opacity() - 0.4f) < 0.01f);
}

void testFourRotationsIdentity() {
    golden::Canvas c(50, 30, {200, 100, 50, 255});
    c.setPixel(12, 18, {1, 2, 3, 255});
    c.setPixel(40, 5, {9, 8, 7, 255});
    const std::vector<uint8_t> original = c.rawData();

    for (int i = 0; i < 4; ++i) {
        c.rotate90(true);
    }
    CHECK(c.width() == 50);
    CHECK(c.height() == 30);
    CHECK(c.rawData() == original);

    for (int i = 0; i < 4; ++i) {
        c.rotate90(false);
    }
    CHECK(c.width() == 50);
    CHECK(c.height() == 30);
    CHECK(c.rawData() == original);
}

void testTwoFlipsIdentity() {
    golden::Canvas c(45, 35, {10, 20, 30, 255});
    c.setPixel(10, 20, {111, 222, 123, 255});
    const std::vector<uint8_t> original = c.rawData();

    c.flip(true);
    c.flip(true);
    CHECK(c.rawData() == original);

    c.flip(false);
    c.flip(false);
    CHECK(c.rawData() == original);
}

void testUndoRedoTransform() {
    golden::LayerStack stack(40, 30, {255, 255, 255, 255});
    golden::UndoStack undoStack(stack);

    stack.activeLayer().canvas().setPixel(5, 5, {99, 88, 77, 255});
    const auto beforeRotate = stack.activeLayer().canvas().rawData();

    const int oldW = stack.width();
    const int oldH = stack.height();
    std::vector<std::vector<uint8_t>> beforeVec{beforeRotate};

    stack.rotate90(true);

    const int newW = stack.width();
    const int newH = stack.height();
    std::vector<std::vector<uint8_t>> afterVec{stack.activeLayer().canvas().rawData()};

    undoStack.push(std::make_unique<golden::CanvasTransformCommand>(
        golden::CanvasTransformCommand::Type::Rotate90CW,
        oldW, oldH, std::move(beforeVec), newW, newH, std::move(afterVec)));

    CHECK(stack.width() == 30);
    CHECK(stack.height() == 40);
    // Calculo manual: newX = 30 - 1 - 5 = 24, newY = 5
    CHECK(stack.activeLayer().canvas().pixel(24, 5) == (golden::Color{99, 88, 77, 255}));

    CHECK(undoStack.canUndo());
    undoStack.undo();
    CHECK(stack.width() == 40);
    CHECK(stack.height() == 30);
    CHECK(stack.activeLayer().canvas().pixel(5, 5) == (golden::Color{99, 88, 77, 255}));

    CHECK(undoStack.canRedo());
    undoStack.redo();
    CHECK(stack.width() == 30);
    CHECK(stack.height() == 40);
    CHECK(stack.activeLayer().canvas().pixel(24, 5) == (golden::Color{99, 88, 77, 255}));
}

void testMemoryBudgetEnforcement() {
    golden::LayerStack stack(100, 100, {0, 0, 0, 0});
    // Orcamento restrito de 500 KB: cada comando guarda 2 copias de 100x100x4 = 80 KB
    golden::UndoStack undoStack(stack, 500 * 1024);

    for (int i = 0; i < 12; ++i) {
        const int w = stack.width();
        const int h = stack.height();
        std::vector<std::vector<uint8_t>> b{stack.activeLayer().canvas().rawData()};
        stack.rotate90(true);
        std::vector<std::vector<uint8_t>> a{stack.activeLayer().canvas().rawData()};

        undoStack.push(std::make_unique<golden::CanvasTransformCommand>(
            golden::CanvasTransformCommand::Type::Rotate90CW,
            w, h, std::move(b), stack.width(), stack.height(), std::move(a)));

        CHECK(undoStack.memoryUsage() <= 500 * 1024);
    }

    // Com 12 insercoes de 80 KB (960 KB), descarta as primeiras mantendo <= 6 passos no historico
    CHECK(undoStack.undoCount() <= 6);
}

} // namespace

int main() {
    testNonSquareRotation();
    testOneDimensionalBounds();
    testMultiLayerPreservation();
    testFourRotationsIdentity();
    testTwoFlipsIdentity();
    testUndoRedoTransform();
    testMemoryBudgetEnforcement();

    std::cout << "test_canvas_transform: transformacoes geometricas validadas com sucesso\n";
    return 0;
}
