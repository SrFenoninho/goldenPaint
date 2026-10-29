#include <iostream>
#include <vector>
#include <cmath>
#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/layer_stack.h"
#include "golden/undo_stack.h"
#include "check.h"

static const golden::BrushType ALL_BRUSHES[] = {
    golden::BrushType::SimpleBrush,
    golden::BrushType::Marker,
    golden::BrushType::Calligraphy,
    golden::BrushType::OilBrush,
    golden::BrushType::Watercolor,
    golden::BrushType::PixelPen,
    golden::BrushType::GraphitePencil,
    golden::BrushType::Crayon,
    golden::BrushType::SprayCan
};

void testBrushInstantiation() {
    for (auto bt : ALL_BRUSHES) {
        golden::Brush b(bt, {10, 20, 30, 255}, 10, 0.8f);
        CHECK(b.type() == bt);
        CHECK(b.size() == 10);
        CHECK(std::abs(b.opacity() - 0.8f) < 0.01f);
        CHECK((b.color() == golden::Color{10, 20, 30, 255}));

        b.setSize(25);
        CHECK(b.size() == 25);
        b.setOpacity(0.5f);
        CHECK(std::abs(b.opacity() - 0.5f) < 0.01f);
        b.setColor({50, 60, 70, 200});
        CHECK((b.color() == golden::Color{50, 60, 70, 200}));
    }

    golden::SimpleBrush sb({0, 0, 0, 255}, 4);
    CHECK(sb.type() == golden::BrushType::SimpleBrush);
    CHECK(sb.size() == 4);
}

void testBoundingBoxContainment() {
    const int W = 120;
    const int H = 120;
    const golden::Color bg{255, 255, 255, 255};

    for (auto bt : ALL_BRUSHES) {
        golden::Canvas canvas(W, H, bg);
        golden::Brush brush(bt, {255, 0, 0, 255}, 12, 1.0f);
        brush.setUseMyPaint(false);
        brush.resetRng(0x55AA55AA);

        const golden::Point from{30, 30};
        const golden::Point to{80, 60};
        const golden::Rect dirty = brush.paintLine(canvas, from, to);

        const int r = static_cast<int>(std::ceil(12.0f / 2.0f));
        const int minX = 30 - r;
        const int maxX = 80 + r;
        const int minY = 30 - r;
        const int maxY = 60 + r;

        CHECK(!dirty.isEmpty());
        CHECK(dirty.x >= minX);
        CHECK(dirty.y >= minY);
        CHECK(dirty.x + dirty.width <= maxX + 2);
        CHECK(dirty.y + dirty.height <= maxY + 2);

        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                const bool insideBox = (x >= minX && x <= maxX && y >= minY && y <= maxY);
                if (!insideBox) {
                    CHECK(canvas.pixel(x, y) == bg);
                }
            }
        }
    }
}

void testDeterministicSeededPrng() {
    const golden::BrushType prngBrushes[] = {
        golden::BrushType::SprayCan,
        golden::BrushType::GraphitePencil,
        golden::BrushType::Crayon
    };

    for (auto bt : prngBrushes) {
        golden::Canvas c1(80, 80, {255, 255, 255, 255});
        golden::Canvas c2(80, 80, {255, 255, 255, 255});

        golden::Brush b1(bt, {0, 0, 0, 255}, 16, 1.0f);
        b1.setUseMyPaint(false);
        b1.resetRng(0x13579BDF);
        b1.stroke_to(c1, 20, 20, 60, 60);

        golden::Brush b2(bt, {0, 0, 0, 255}, 16, 1.0f);
        b2.setUseMyPaint(false);
        b2.resetRng(0x13579BDF);
        b2.stroke_to(c2, 20, 20, 60, 60);

        CHECK(c1.rawData() == c2.rawData());
    }
}

void testThicknessExtremes() {
    golden::Canvas canvas(150, 150, {255, 255, 255, 255});

    for (auto bt : ALL_BRUSHES) {
        golden::Brush b1(bt, {0, 0, 255, 255}, 1, 1.0f);
        b1.setUseMyPaint(false);
        const golden::Rect r1 = b1.stroke_to(canvas, 10, 10, 10, 10);
        CHECK(!r1.isEmpty());
        CHECK(r1.width <= 2 && r1.height <= 2);

        golden::Brush b100(bt, {255, 0, 0, 255}, 100, 1.0f);
        b100.setUseMyPaint(false);
        const golden::Rect r100 = b100.stroke_to(canvas, 75, 75, 75, 75);
        CHECK(!r100.isEmpty());
        CHECK(r100.x >= 0 && r100.y >= 0);
        CHECK(r100.x + r100.width <= 150 && r100.y + r100.height <= 150);
    }
}

void testIsolatedPointAndOffCanvas() {
    golden::Canvas canvas(60, 60, {255, 255, 255, 255});

    for (auto bt : ALL_BRUSHES) {
        golden::Brush brush(bt, {0, 0, 0, 255}, 8, 1.0f);
        brush.setUseMyPaint(false);

        // Ponto isolado dentro da tela
        const golden::Rect rPoint = brush.stroke_to(canvas, 30, 30, 30, 30);
        CHECK(!rPoint.isEmpty());

        // Fora da tela totalmente
        const golden::Rect rOff = brush.stroke_to(canvas, -40, -40, -20, -20);
        CHECK(rOff.isEmpty());

        // A atravessar a fronteira da tela
        const golden::Rect rCross = brush.stroke_to(canvas, -10, 30, 20, 30);
        CHECK(!rCross.isEmpty());
        CHECK(rCross.x >= 0 && rCross.x + rCross.width <= 60);
    }
}

void testOpacityExtremes() {
    const golden::Color bg{255, 255, 255, 255};

    for (auto bt : ALL_BRUSHES) {
        golden::Canvas canvas(50, 50, bg);

        // Opacidade 0: nenhum pixel pode ser alterado
        golden::Brush b0(bt, {0, 0, 0, 255}, 10, 0.0f);
        b0.setUseMyPaint(false);
        b0.paintLine(canvas, {10, 10}, {40, 40});
        for (int y = 0; y < 50; ++y) {
            for (int x = 0; x < 50; ++x) {
                CHECK(canvas.pixel(x, y) == bg);
            }
        }

        // Opacidade 100: traço deposita píxeis visíveis
        golden::Brush b100(bt, {0, 0, 0, 255}, 10, 1.0f);
        b100.setUseMyPaint(false);
        b100.paintLine(canvas, {10, 10}, {40, 40});
        bool altered = false;
        for (int y = 0; y < 50; ++y) {
            for (int x = 0; x < 50; ++x) {
                if (canvas.pixel(x, y) != bg) {
                    altered = true;
                    break;
                }
            }
            if (altered) break;
        }
        CHECK(altered);
    }
}

void testPixelPenGridAlignment() {
    golden::Canvas canvas(40, 40, {0, 0, 0, 0});
    golden::Brush pixelPen(golden::BrushType::PixelPen, {100, 150, 200, 255}, 3, 1.0f);
    pixelPen.setUseMyPaint(false);

    pixelPen.paintLine(canvas, {5, 5}, {25, 25});

    for (int y = 0; y < 40; ++y) {
        for (int x = 0; x < 40; ++x) {
            const golden::Color p = canvas.pixel(x, y);
            if (p.a != 0) {
                CHECK(p.a == 255);
                CHECK(p.r == 100);
                CHECK(p.g == 150);
                CHECK(p.b == 200);
            }
        }
    }
}

void testDedicatedBrushRules() {
    // 1. SimpleBrush: raio perfeitamente circular
    {
        golden::Canvas c(30, 30, {255, 255, 255, 255});
        golden::Brush b(golden::BrushType::SimpleBrush, {0, 0, 0, 255}, 10, 1.0f);
        b.setUseMyPaint(false);
        b.paintPoint(c, {15, 15});
        CHECK(c.pixel(15, 15) == golden::Color(0, 0, 0, 255));
        CHECK(c.pixel(15, 15 + 4) == golden::Color(0, 0, 0, 255));
        CHECK(c.pixel(15, 15 + 7) == golden::Color(255, 255, 255, 255));
    }

    // 2. Marker: chanfro oblíquo a 45 graus
    {
        golden::Canvas c(30, 30, {255, 255, 255, 255});
        golden::Brush b(golden::BrushType::Marker, {0, 0, 0, 255}, 12, 1.0f);
        b.setUseMyPaint(false);
        b.paintPoint(c, {15, 15});
        CHECK(c.pixel(15 + 3, 15 - 3) != golden::Color(255, 255, 255, 255));
        CHECK(c.pixel(15 + 5, 15 + 5) == golden::Color(255, 255, 255, 255));
    }

    // 3. OilBrush: ranhuras de cerdas
    {
        golden::Canvas c(30, 30, {255, 255, 255, 255});
        golden::Brush b(golden::BrushType::OilBrush, {0, 0, 0, 255}, 10, 1.0f);
        b.setUseMyPaint(false);
        b.paintPoint(c, {15, 15});
        const golden::Color p0 = c.pixel(15, 15);
        const golden::Color p1 = c.pixel(15, 16);
        CHECK(p0.r != p1.r || p0.g != p1.g || p0.b != p1.b || p0.a != p1.a);
    }

    // 4. Watercolor: bordo periférico mais escuro
    {
        golden::Canvas c(40, 40, {255, 255, 255, 255});
        golden::Brush b(golden::BrushType::Watercolor, {0, 0, 0, 255}, 20, 1.0f);
        b.setUseMyPaint(false);
        b.paintPoint(c, {20, 20});
        const golden::Color pCenter = c.pixel(20, 20);
        const golden::Color pEdge = c.pixel(20, 20 + 8);
        CHECK(pEdge.r < pCenter.r);
    }

    // 5. SprayCan: dispersao inteira deterministica com coordenadas deduzidas manualmente
    // Calculo manual: semente 0x12345678, r1=8837, r2=4691, tamanho=16, centro=(20, 20)
    // distFp = 16 * 22443 = 359088, dx = (359088 * 24284 + (1 << 30)) >> 31 = 4, dy = (359088 * -21999 + (1 << 30)) >> 31 = -4
    // Ponto esperado deduzido a mao: (20 + 4, 20 - 4) = (24, 16)
    {
        golden::Canvas c(40, 40, {255, 255, 255, 255});
        golden::Brush b(golden::BrushType::SprayCan, {0, 0, 0, 255}, 16, 1.0f);
        b.setUseMyPaint(false);
        b.resetRng(0x12345678);
        b.paintPoint(c, {20, 20});
        CHECK(c.pixel(24, 16) != golden::Color(255, 255, 255, 255));
    }
}

void testUndoRedoWithMemoryBudget() {
    golden::Canvas canvas(60, 60, {255, 255, 255, 255});
    golden::UndoStack undoStack(canvas, 1024 * 1024);

    for (auto bt : ALL_BRUSHES) {
        canvas.clear({255, 255, 255, 255});
        const std::vector<uint8_t> initial = canvas.rawData();

        golden::Brush brush(bt, {120, 60, 30, 255}, 8, 1.0f);
        brush.setUseMyPaint(false);
        brush.paintLine(canvas, {10, 10}, {40, 40});

        const std::vector<uint8_t> painted = canvas.rawData();
        CHECK(painted != initial);
        undoStack.push(std::make_unique<golden::PaintStrokeCommand>(initial, painted));

        // Desfazer
        CHECK(undoStack.canUndo());
        undoStack.undo();
        CHECK(canvas.rawData() == initial);

        // Refazer
        CHECK(undoStack.canRedo());
        undoStack.redo();
        CHECK(canvas.rawData() == painted);

        CHECK(undoStack.memoryUsage() <= 1024 * 1024);
    }
}

void testDirtyRectCompositionMatchesFull() {
    for (auto bt : ALL_BRUSHES) {
        golden::LayerStack stack(100, 100);
        stack.addLayer("Pintura");
        stack.setActiveIndex(1);

        golden::Brush brush(bt, {180, 50, 90, 255}, 12, 0.8f);
        brush.setUseMyPaint(false);
        brush.resetRng(0x98765432);

        auto& layer = stack.activeLayer();
        const golden::Rect dirty = brush.paintLine(layer.canvas(), {20, 20}, {60, 50});
        CHECK(!dirty.isEmpty());

        // Composição restrita à região dirty
        stack.renderCompositeRegion(dirty);
        const std::vector<uint8_t> partialPixels = stack.composite().rawData();

        // Invalidação e composição total
        stack.invalidate();
        const std::vector<uint8_t> fullPixels = stack.composite().rawData();

        // Todos os píxeis dentro do dirtyRect têm de ser rigorosamente idênticos
        for (int y = dirty.y; y < dirty.y + dirty.height; ++y) {
            for (int x = dirty.x; x < dirty.x + dirty.width; ++x) {
                const size_t offset = static_cast<size_t>((y * 100 + x) * 4);
                CHECK(fullPixels[offset] == partialPixels[offset]);
                CHECK(fullPixels[offset + 1] == partialPixels[offset + 1]);
                CHECK(fullPixels[offset + 2] == partialPixels[offset + 2]);
                CHECK(fullPixels[offset + 3] == partialPixels[offset + 3]);
            }
        }
    }
}

int main() {
    testBrushInstantiation();
    testBoundingBoxContainment();
    testDeterministicSeededPrng();
    testThicknessExtremes();
    testIsolatedPointAndOffCanvas();
    testOpacityExtremes();
    testPixelPenGridAlignment();
    testDedicatedBrushRules();
    testUndoRedoWithMemoryBudget();
    testDirtyRectCompositionMatchesFull();

    std::cout << "test_brushes: todos os 9 pinceis validados com sucesso\n";
    return 0;
}
