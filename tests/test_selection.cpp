#include "check.h"
#include "golden/canvas.h"
#include "golden/layer_stack.h"
#include "golden/selection.h"
#include "golden/undo_stack.h"

#include <iostream>
#include <vector>

namespace {

void testNormalizeRect() {
    // 1. Arraste convencional (canto superior esquerdo para inferior direito)
    const golden::Rect r1 = golden::normalizeRect(10, 10, 50, 40);
    // Calculo manual: x = min(10, 50) = 10, y = min(10, 40) = 10, w = abs(50 - 10) + 1 = 41, h = abs(40 - 10) + 1 = 31
    CHECK(r1.x == 10 && r1.y == 10 && r1.width == 41 && r1.height == 31);

    // 2. Arraste ao contrario (canto inferior direito para o superior esquerdo)
    const golden::Rect r2 = golden::normalizeRect(50, 40, 10, 10);
    // Calculo manual: x = min(50, 10) = 10, y = min(40, 10) = 10, w = 41, h = 31
    CHECK(r2.x == 10 && r2.y == 10 && r2.width == 41 && r2.height == 31);

    // 3. Selecao com um pixel de largura
    const golden::Rect r3 = golden::normalizeRect(25, 10, 25, 40);
    // Calculo manual: w = abs(25 - 25) + 1 = 1, h = abs(40 - 10) + 1 = 31
    CHECK(r3.x == 25 && r3.y == 10 && r3.width == 1 && r3.height == 31);
}

void testIntersectWithCanvas() {
    // Retangulo cruzando bordas superior e esquerda [-10, -5, 30, 25] em tela 100x100
    // Calculo manual: x1 = max(0, -10) = 0, y1 = max(0, -5) = 0, x2 = min(100, -10 + 30) = 20, y2 = min(100, -5 + 25) = 20
    const golden::Rect r = golden::intersectWithCanvas({-10, -5, 30, 25}, 100, 100);
    CHECK(r.x == 0 && r.y == 0 && r.width == 20 && r.height == 20);

    // Retangulo totalmente fora da tela [120, 120, 20, 20]
    const golden::Rect out = golden::intersectWithCanvas({120, 120, 20, 20}, 100, 100);
    CHECK(out.width == 0 && out.height == 0);
}

void testCutAndClearToAlphaZero() {
    golden::Canvas c(50, 50, {255, 255, 255, 255});
    c.setPixel(15, 15, {12, 34, 56, 255});

    // Cortar regiao [10, 10, 20, 20]
    const auto block = golden::extractBlock(c, {10, 10, 20, 20});
    golden::clearBlock(c, {10, 10, 20, 20}, {0, 0, 0, 0});

    // Pixel dentro da regiao recortada passa a canal alfa nulo (transparente)
    CHECK(c.pixel(15, 15) == (golden::Color{0, 0, 0, 0}));
    // Pixel fora da regiao recortada permanece intacto
    CHECK(c.pixel(5, 5) == (golden::Color{255, 255, 255, 255}));

    // Bloco extraido preservou a cor do pixel cortado
    // Indice no bloco: dx = 15 - 10 = 5, dy = 15 - 10 = 5 -> offset = (5 * 20 + 5) * 4 = 420
    const size_t offset = (5 * 20 + 5) * 4;
    CHECK(block[offset] == 12 && block[offset + 1] == 34 && block[offset + 2] == 56 && block[offset + 3] == 255);
}

void testMoveSelection() {
    golden::Canvas c(40, 40, {255, 255, 255, 255});
    c.setPixel(5, 5, {200, 100, 50, 255});

    // Mover regiao de (5, 5) com tamanho 1x1 para (25, 30)
    golden::moveBlock(c, {5, 5, 1, 1}, 25, 30);

    // Posicao original fica limpa (canal alfa nulo)
    CHECK(c.pixel(5, 5) == (golden::Color{0, 0, 0, 0}));
    // Nova posicao recebe o pixel com exatidao
    CHECK(c.pixel(25, 30) == (golden::Color{200, 100, 50, 255}));
}

void testMoveSelectionOffCanvas() {
    golden::Canvas c(30, 30, {255, 255, 255, 255});
    c.setPixel(5, 5, {77, 88, 99, 255});

    // Mover selecao para fora da tela (dstX = 25, dstY = 25, tamanho 10x10 ultrapassa limite 30)
    golden::moveBlock(c, {5, 5, 10, 10}, 25, 25);

    // Origem limpa
    CHECK(c.pixel(5, 5) == (golden::Color{0, 0, 0, 0}));
    // Parte dentro do limite (25, 25) foi escrita
    CHECK(c.pixel(25, 25) == (golden::Color{77, 88, 99, 255}));
}

void testPasteFragmentLargerThanCanvas() {
    golden::Canvas c(20, 20, {0, 0, 0, 0});
    // Fragmento 50x50 maior que a tela
    std::vector<uint8_t> largeBlock(50 * 50 * 4, 180);

    golden::pasteBlock(c, 0, 0, 50, 50, largeBlock, false);

    // Dimensoes da tela permanecem rigorosamente inalteradas
    CHECK(c.width() == 20);
    CHECK(c.height() == 20);
    // Pixeis dentro do limite foram recebidos
    CHECK(c.pixel(10, 10) == (golden::Color{180, 180, 180, 180}));
}

void testUndoGranularSelection() {
    golden::LayerStack stack(40, 40, {255, 255, 255, 255});
    golden::UndoStack undoStack(stack);

    stack.activeLayer().canvas().setPixel(8, 8, {40, 50, 60, 255});
    const auto beforeMove = stack.activeLayer().canvas().rawData();

    // Executa movimento
    golden::moveBlock(stack.activeLayer().canvas(), {8, 8, 1, 1}, 20, 20);
    const auto afterMove = stack.activeLayer().canvas().rawData();

    undoStack.push(std::make_unique<golden::PaintStrokeCommand>(
        beforeMove, afterMove, stack.activeIndex()));

    CHECK(stack.activeLayer().canvas().pixel(8, 8) == (golden::Color{0, 0, 0, 0}));
    CHECK(stack.activeLayer().canvas().pixel(20, 20) == (golden::Color{40, 50, 60, 255}));

    // Desfazer repoe o estado inicial byte a byte
    CHECK(undoStack.canUndo());
    undoStack.undo();
    CHECK(stack.activeLayer().canvas().rawData() == beforeMove);

    // Refazer volta a aplicar
    CHECK(undoStack.canRedo());
    undoStack.redo();
    CHECK(stack.activeLayer().canvas().rawData() == afterMove);
}

} // namespace

int main() {
    testNormalizeRect();
    testIntersectWithCanvas();
    testCutAndClearToAlphaZero();
    testMoveSelection();
    testMoveSelectionOffCanvas();
    testPasteFragmentLargerThanCanvas();
    testUndoGranularSelection();

    std::cout << "test_selection: operacoes de selecao retangular validadas com sucesso\n";
    return 0;
}
