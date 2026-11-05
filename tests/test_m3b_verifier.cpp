#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

#include "check.h"
#include "golden/canvas.h"
#include "golden/layer_stack.h"
#include "golden/undo_stack.h"
#include "golden/selection.h"
#include "canvas_item.h"
#include <QGuiApplication>
#include <QClipboard>

namespace {

// Oraculo matematico independente
std::vector<uint8_t> oracleRotateCW(int w, int h, const std::vector<uint8_t>& src) {
    const int newW = h;
    const int newH = w;
    std::vector<uint8_t> dst(newW * newH * 4, 0);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const int newX = h - 1 - y;
            const int newY = x;
            const size_t srcIdx = (y * w + x) * 4;
            const size_t dstIdx = (newY * newW + newX) * 4;
            for (int c = 0; c < 4; ++c) dst[dstIdx + c] = src[srcIdx + c];
        }
    }
    return dst;
}

std::vector<uint8_t> oracleRotateCCW(int w, int h, const std::vector<uint8_t>& src) {
    const int newW = h;
    const int newH = w;
    std::vector<uint8_t> dst(newW * newH * 4, 0);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const int newX = y;
            const int newY = w - 1 - x;
            const size_t srcIdx = (y * w + x) * 4;
            const size_t dstIdx = (newY * newW + newX) * 4;
            for (int c = 0; c < 4; ++c) dst[dstIdx + c] = src[srcIdx + c];
        }
    }
    return dst;
}

std::vector<uint8_t> oracleFlipH(int w, int h, const std::vector<uint8_t>& src) {
    std::vector<uint8_t> dst(w * h * 4, 0);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const int newX = w - 1 - x;
            const int newY = y;
            const size_t srcIdx = (y * w + x) * 4;
            const size_t dstIdx = (newY * w + newX) * 4;
            for (int c = 0; c < 4; ++c) dst[dstIdx + c] = src[srcIdx + c];
        }
    }
    return dst;
}

std::vector<uint8_t> oracleFlipV(int w, int h, const std::vector<uint8_t>& src) {
    std::vector<uint8_t> dst(w * h * 4, 0);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const int newX = x;
            const int newY = h - 1 - y;
            const size_t srcIdx = (y * w + x) * 4;
            const size_t dstIdx = (newY * w + newX) * 4;
            for (int c = 0; c < 4; ++c) dst[dstIdx + c] = src[srcIdx + c];
        }
    }
    return dst;
}

void testIndependentOracleAndDimensions() {
    // 1. Tela 7x3
    {
        const int w = 7, h = 3;
        golden::Canvas c(w, h, {0, 0, 0, 0});
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                c.setPixel(x, y, {static_cast<uint8_t>(x * 20), static_cast<uint8_t>(y * 50), 100, 255});
            }
        }
        const auto orig = c.rawData();

        // Comparacao CW com oraculo
        golden::Canvas cCw = c;
        cCw.rotate90(true);
        CHECK(cCw.width() == h && cCw.height() == w);
        CHECK(cCw.rawData() == oracleRotateCW(w, h, orig));

        // Comparacao CCW com oraculo
        golden::Canvas cCcw = c;
        cCcw.rotate90(false);
        CHECK(cCcw.width() == h && cCcw.height() == w);
        CHECK(cCcw.rawData() == oracleRotateCCW(w, h, orig));

        // Comparacao FlipH com oraculo
        golden::Canvas cFh = c;
        cFh.flip(true);
        CHECK(cFh.width() == w && cFh.height() == h);
        CHECK(cFh.rawData() == oracleFlipH(w, h, orig));

        // Comparacao FlipV com oraculo
        golden::Canvas cFv = c;
        cFv.flip(false);
        CHECK(cFv.width() == w && cFv.height() == h);
        CHECK(cFv.rawData() == oracleFlipV(w, h, orig));
    }

    // 2. Telas 1xN (1x17) e Nx1 (17x1)
    {
        golden::Canvas c1(1, 17, {0, 0, 0, 0});
        for (int y = 0; y < 17; ++y) c1.setPixel(0, y, {static_cast<uint8_t>(y * 10), 50, 60, 255});
        const auto orig1 = c1.rawData();
        c1.rotate90(true);
        CHECK(c1.width() == 17 && c1.height() == 1);
        CHECK(c1.rawData() == oracleRotateCW(1, 17, orig1));

        c1.rotate90(true);
        CHECK(c1.width() == 1 && c1.height() == 17);
        c1.rotate90(true);
        c1.rotate90(true);
        CHECK(c1.rawData() == orig1); // 4 rotacoes voltam ao original

        golden::Canvas c2(17, 1, {0, 0, 0, 0});
        for (int x = 0; x < 17; ++x) c2.setPixel(x, 0, {static_cast<uint8_t>(x * 12), 80, 90, 255});
        const auto orig2 = c2.rawData();
        c2.flip(true);
        c2.flip(true);
        CHECK(c2.rawData() == orig2); // 2 espelhamentos H voltam ao original

        c2.flip(false);
        c2.flip(false);
        CHECK(c2.rawData() == orig2); // 2 espelhamentos V voltam ao original
    }

    // 3. LayerStack com 64 camadas pequenas (8x6)
    {
        const int w = 8, h = 6;
        golden::LayerStack stack(w, h, {255, 255, 255, 255});
        for (int i = 1; i < 64; ++i) {
            stack.addLayer(std::string("Camada_") + std::to_string(i));
        }
        CHECK(stack.layerCount() == 64);

        // Atribuir propriedades distintas e verificar preservacao
        for (size_t i = 0; i < 64; ++i) {
            auto& l = stack.layer(i);
            l.setVisible(i % 3 != 0);
            l.setOpacity(0.1f + 0.01f * static_cast<float>(i));
            l.setBlendMode(static_cast<golden::BlendMode>(i % 6));
            for (int y = 0; y < h; ++y) {
                for (int x = 0; x < w; ++x) {
                    l.canvas().setPixel(x, y, {static_cast<uint8_t>(i * 3 + x), static_cast<uint8_t>(y * 20), static_cast<uint8_t>(i), 255});
                }
            }
        }

        std::vector<std::vector<uint8_t>> initialData(64);
        for (size_t i = 0; i < 64; ++i) initialData[i] = stack.layer(i).canvas().rawData();

        // 4 rotacoes CW consecutivas
        for (int r = 0; r < 4; ++r) stack.rotate90(true);
        CHECK(stack.width() == w && stack.height() == h);
        for (size_t i = 0; i < 64; ++i) {
            CHECK(stack.layer(i).canvas().rawData() == initialData[i]);
            CHECK(stack.layer(i).isVisible() == (i % 3 != 0));
            CHECK(std::abs(stack.layer(i).opacity() - (0.1f + 0.01f * static_cast<float>(i))) < 0.001f);
            CHECK(stack.layer(i).blendMode() == static_cast<golden::BlendMode>(i % 6));
        }

        // 2 espelhamentos horizontais
        stack.flip(true);
        stack.flip(true);
        for (size_t i = 0; i < 64; ++i) {
            CHECK(stack.layer(i).canvas().rawData() == initialData[i]);
            CHECK(stack.layer(i).isVisible() == (i % 3 != 0));
        }

        // 2 espelhamentos verticais
        stack.flip(false);
        stack.flip(false);
        for (size_t i = 0; i < 64; ++i) {
            CHECK(stack.layer(i).canvas().rawData() == initialData[i]);
        }
    }

    // 4. Desfazer e refazer 50 vezes consecutivas com comandos no UndoStack
    {
        golden::LayerStack stack(20, 20, {255, 255, 255, 255});
        golden::UndoStack undoStack(stack);
        const auto baseData = stack.activeLayer().canvas().rawData();

        // Aplica e desfaz 50 vezes
        for (int step = 0; step < 50; ++step) {
            const int oldW = stack.width();
            const int oldH = stack.height();
            std::vector<std::vector<uint8_t>> before(stack.layerCount());
            for (size_t i = 0; i < stack.layerCount(); ++i) before[i] = stack.layer(i).canvas().rawData();

            stack.rotate90(true);

            std::vector<std::vector<uint8_t>> after(stack.layerCount());
            for (size_t i = 0; i < stack.layerCount(); ++i) after[i] = stack.layer(i).canvas().rawData();

            undoStack.push(std::make_unique<golden::CanvasTransformCommand>(
                golden::CanvasTransformCommand::Type::Rotate90CW,
                oldW, oldH, before, stack.width(), stack.height(), after));

            CHECK(undoStack.canUndo());
            undoStack.undo();
            CHECK(stack.width() == oldW && stack.height() == oldH);
            CHECK(stack.activeLayer().canvas().rawData() == before[0]);

            CHECK(undoStack.canRedo());
            undoStack.redo();
            CHECK(stack.width() == oldH && stack.height() == oldW);
            CHECK(stack.activeLayer().canvas().rawData() == after[0]);

            undoStack.undo(); // repoe para a proxima iteracao
        }
        CHECK(stack.activeLayer().canvas().rawData() == baseData);

        // Teste de desfazer e refazer espelhamento horizontal no UndoStack
        {
            stack.activeLayer().canvas().setPixel(3, 4, {11, 22, 33, 255});
            const auto beforeFlip = stack.activeLayer().canvas().rawData();
            stack.flip(true);
            const auto afterFlip = stack.activeLayer().canvas().rawData();
            undoStack.push(std::make_unique<golden::CanvasTransformCommand>(
                golden::CanvasTransformCommand::Type::FlipHorizontal,
                20, 20, std::vector<std::vector<uint8_t>>{beforeFlip},
                20, 20, std::vector<std::vector<uint8_t>>{afterFlip}));
            CHECK(undoStack.canUndo());
            undoStack.undo();
            CHECK(stack.activeLayer().canvas().rawData() == beforeFlip);
            undoStack.redo();
            CHECK(stack.activeLayer().canvas().rawData() == afterFlip);
            undoStack.undo();
        }
    }
}

void testSelectionEdgeCasesAndHiddenLayer() {
    // 1. Selecao arrastada ao contrario: de (80, 70) a (20, 10)
    {
        const auto r = golden::normalizeRect(80, 70, 20, 10);
        CHECK(r.x == 20 && r.y == 10 && r.width == 61 && r.height == 61);
    }

    // 2. Selecao de largura de 1 pixel: de (30, 15) a (30, 45)
    {
        const auto r = golden::normalizeRect(30, 15, 30, 45);
        CHECK(r.x == 30 && r.y == 15 && r.width == 1 && r.height == 31);
    }

    // 3. Selecao completamente fora da tela em tela 100x100
    {
        const auto rOut1 = golden::intersectWithCanvas({-50, -50, 20, 20}, 100, 100);
        CHECK(rOut1.width == 0 && rOut1.height == 0);
        const auto rOut2 = golden::intersectWithCanvas({200, 200, 30, 30}, 100, 100);
        CHECK(rOut2.width == 0 && rOut2.height == 0);
    }

    // 4. Selecao parcialmente fora da tela (cruzando bordas superior e esquerda)
    {
        const auto rPart = golden::intersectWithCanvas({-10, -10, 40, 50}, 100, 100);
        CHECK(rPart.x == 0 && rPart.y == 0 && rPart.width == 30 && rPart.height == 40);

        // Retangulo ultrapassando bordas direita e inferior [85, 95, 30, 20] em tela 100x100
        const auto rExceed = golden::intersectWithCanvas({85, 95, 30, 20}, 100, 100);
        CHECK(rExceed.x == 85 && rExceed.y == 95 && rExceed.width == 15 && rExceed.height == 5);
    }

    // 5. Colar fragmento maior do que a tela (fragmento 80x80 em tela 25x25)
    {
        golden::Canvas c(25, 25, {0, 0, 0, 0});
        std::vector<uint8_t> hugeBlock(80 * 80 * 4, 150);
        golden::pasteBlock(c, 0, 0, 80, 80, hugeBlock, false);
        CHECK(c.width() == 25 && c.height() == 25);
        CHECK(c.pixel(24, 24) == (golden::Color{150, 150, 150, 150}));
    }

    // 6. Colar sem nada na area de transferencia (vetor vazio)
    {
        golden::Canvas c(30, 30, {255, 255, 255, 255});
        const auto before = c.rawData();
        std::vector<uint8_t> emptyBlock;
        golden::pasteBlock(c, 5, 5, 10, 10, emptyBlock, false);
        CHECK(c.rawData() == before); // Rigorosamente inalterada
    }

    // 7. Selecao e operacoes em camada escondida no GoldenCanvasItem: recusada e nao altera nada
    {
        GoldenCanvasItem itemFlip;
        itemFlip.startStroke(10, 20);
        itemFlip.endStroke();
        const QColor cBefore = itemFlip.pixelColor(10, 20);
        itemFlip.flipCanvas(true);
        // Em tela 800x600, x=10 inverte para x = 800 - 1 - 10 = 789
        CHECK(itemFlip.pixelColor(789, 20) == cBefore);
        CHECK(itemFlip.canUndo());
        itemFlip.undo();
        CHECK(itemFlip.pixelColor(10, 20) == cBefore);

        GoldenCanvasItem item;
        // Verificacao de que cortar copia obrigatoriamente para a area de transferencia
        if (auto* cb = QGuiApplication::clipboard()) cb->clear();
        item.setSelection(10, 10, 10, 10);
        item.cutSelection();
        if (auto* cb = QGuiApplication::clipboard()) {
            CHECK(!cb->image().isNull());
        }
        item.setSelection(40, 40, 10, 10);
        item.pasteSelection();
        // Confirma que apos colar, o item tem conteudo colado e pode desfazer
        CHECK(item.canUndo());
        item.undo();
        item.undo();

        item.setLayerVisibility(0, false); // Esconde a camada 0 ativa (cria comando de visibilidade)
        CHECK(item.canUndo());

        item.setSelection(10, 10, 30, 30);
        CHECK(item.hasSelection());

        // Tentar mover, cortar e apagar na camada escondida
        item.moveSelection(5, 5);
        item.cutSelection();
        item.deleteSelection();

        // Nenhuma operacao de selecao de mover/cortar/apagar pode ter empurrado novos comandos para o historico
        // Desfazer uma unica vez reverte a visibilidade e o historico fica vazio
        item.undo();
        CHECK(!item.canUndo());

        // Colar na camada ativa oculta torna a camada visivel e permite colar
        item.setLayerVisibility(0, false);
        CHECK(!item.layerStack().layer(0).isVisible());
        item.pasteSelection();
        CHECK(item.layerStack().layer(0).isVisible());
        CHECK(item.canUndo());
    }
}

} // namespace

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    testIndependentOracleAndDimensions();
    testSelectionEdgeCasesAndHiddenLayer();
    std::cout << "test_m3b_verifier: oraculos e casos validados com sucesso" << std::endl;
    return 0;
}
