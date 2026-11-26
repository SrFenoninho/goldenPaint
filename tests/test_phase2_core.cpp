#include "check.h"
#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/layer_stack.h"
#include "golden/shapes.h"
#include "golden/undo_stack.h"
#include "mypaint_engine.h"

#include <cmath>
#include <iostream>
#include <memory>
#include <vector>

namespace {

void testIncrementalDirtyRectAndUndoInvalidation() {
    golden::LayerStack stack(100, 100, {255, 255, 255, 255});
    CHECK(stack.addLayer("Pintura"));
    stack.composite();
    CHECK(stack.dirtyRect().isEmpty());

    stack.layer(1).canvas().setPixel(20, 30, {255, 0, 0, 255});
    stack.invalidate({20, 30, 1, 1});
    const golden::Canvas& comp1 = stack.composite();
    CHECK(stack.lastCompositePixelCount() == 1);
    CHECK(stack.dirtyRect().isEmpty());
    CHECK((comp1.pixel(20, 30) == golden::Color{255, 0, 0, 255}));
    CHECK((comp1.pixel(21, 30) == golden::Color{255, 255, 255, 255}));

    for (int y = 50; y < 60; ++y) {
        for (int x = 40; x < 50; ++x) {
            stack.layer(1).canvas().setPixel(x, y, {0, 0, 255, 255});
        }
    }
    stack.invalidate({40, 50, 10, 10});
    const golden::LayerStack& constStack = stack;
    const golden::Canvas& comp2 = constStack.composite();
    CHECK(stack.lastCompositePixelCount() == 100);
    CHECK(comp2.rawData() == stack.renderComposite().rawData());

    golden::UndoStack undoStack(stack);

    stack.setLayerVisibility(1, false);
    undoStack.push(std::make_unique<golden::SetLayerVisibilityCommand>(1, true, false));
    CHECK((stack.composite().pixel(20, 30) == golden::Color{255, 255, 255, 255}));

    undoStack.undo();
    CHECK(!stack.dirtyRect().isEmpty());
    CHECK((stack.composite().pixel(20, 30) == golden::Color{255, 0, 0, 255}));

    undoStack.redo();
    CHECK(!stack.dirtyRect().isEmpty());
    CHECK((stack.composite().pixel(20, 30) == golden::Color{255, 255, 255, 255}));

    undoStack.undo();
    CHECK((stack.composite().pixel(20, 30) == golden::Color{255, 0, 0, 255}));

    stack.setLayerOpacity(1, 0.5f);
    undoStack.push(std::make_unique<golden::SetLayerOpacityCommand>(1, 1.0f, 0.5f));
    const golden::Color halfRed = stack.composite().pixel(20, 30);
    CHECK(halfRed.r == 255 && halfRed.g >= 126 && halfRed.g <= 129);

    undoStack.undo();
    CHECK(!stack.dirtyRect().isEmpty());
    CHECK((stack.composite().pixel(20, 30) == golden::Color{255, 0, 0, 255}));

    undoStack.redo();
    CHECK(!stack.dirtyRect().isEmpty());
    CHECK(stack.composite().pixel(20, 30) == halfRed);

    undoStack.undo();
    stack.composite();

    stack.layer(0).canvas().setPixel(20, 30, {200, 100, 50, 255});
    stack.layer(1).canvas().setPixel(20, 30, {50, 150, 200, 255});
    stack.setLayerBlendMode(1, golden::BlendMode::Difference);
    undoStack.push(std::make_unique<golden::SetLayerBlendModeCommand>(
        1, golden::BlendMode::Normal, golden::BlendMode::Difference));
    CHECK((stack.composite().pixel(20, 30) == golden::Color{150, 50, 150, 255}));

    undoStack.undo();
    CHECK(!stack.dirtyRect().isEmpty());
    CHECK((stack.composite().pixel(20, 30) == golden::Color{50, 150, 200, 255}));

    undoStack.redo();
    CHECK(!stack.dirtyRect().isEmpty());
    CHECK((stack.composite().pixel(20, 30) == golden::Color{150, 50, 150, 255}));
}

void testLayerStackIntegrityAndResizeCommand() {
    {
        golden::LayerStack stack(10, 10, {100, 100, 100, 255});
        stack.setLayerOpacity(0, 0.5f);
        CHECK(stack.addLayer("Oculta", {255, 0, 0, 255}));
        stack.setLayerVisibility(1, false);

        const auto beforeComp = stack.renderComposite().rawData();
        CHECK(stack.mergeDown(1));
        CHECK(stack.layerCount() == 1);
        CHECK((stack.layer(0).canvas().pixel(5, 5) == golden::Color{100, 100, 100, 255}));
        CHECK(stack.renderComposite().rawData() == beforeComp);
    }

    {
        golden::LayerStack stack(10, 10, {255, 255, 255, 255});
        CHECK(stack.addLayer("Meio"));
        CHECK(stack.addLayer("Topo"));
        CHECK(stack.activeIndex() == 2);
        CHECK(stack.activeLayer().name() == "Topo");

        CHECK(stack.removeLayer(0));
        CHECK(stack.activeIndex() == 1);
        CHECK(stack.activeLayer().name() == "Topo");

        CHECK(stack.removeLayer(0));
        CHECK(stack.activeIndex() == 0);
        CHECK(stack.activeLayer().name() == "Topo");
    }

    {
        golden::LayerStack stack(10, 10, {255, 255, 255, 255});
        CHECK(stack.addLayer("Meio", {20, 40, 60, 255}));
        CHECK(stack.addLayer("Topo", {10, 20, 30, 255}));
        CHECK(stack.activeIndex() == 2);

        CHECK(stack.mergeDown(1));
        CHECK(stack.layerCount() == 2);
        CHECK(stack.activeIndex() == 1);
        CHECK(stack.activeLayer().name() == "Topo");
    }

    {
        golden::LayerStack stack(10, 10, {255, 255, 255, 255});
        golden::Layer wrongSize(5, 5, "Errada");
        CHECK(!stack.insertLayer(1, std::move(wrongSize)));
        CHECK(stack.layerCount() == 1);

        CHECK(stack.addLayer("Valida"));
        stack.layer(0).canvas().setPixel(2, 2, {11, 22, 33, 255});
        const auto layer0Before = stack.layer(0).canvas().rawData();

        stack.restoreDimensions(4, 4, {std::vector<uint8_t>(4 * 4 * 4, 0)});
        CHECK(stack.width() == 10 && stack.height() == 10);
        CHECK(stack.layer(0).canvas().rawData() == layer0Before);

        stack.restoreDimensions(4, 4, {std::vector<uint8_t>(4 * 4 * 4, 0), std::vector<uint8_t>(10, 0)});
        CHECK(stack.width() == 10 && stack.height() == 10);
        CHECK(stack.layer(0).canvas().rawData() == layer0Before);
    }

    {
        golden::LayerStack stack(8, 8, {0, 0, 0, 0});
        stack.layer(0).canvas().setPixel(1, 1, {10, 20, 30, 255});
        CHECK(stack.addLayer("L1", {0, 0, 0, 0}));
        stack.layer(1).canvas().setPixel(7, 7, {200, 100, 50, 255});

        const std::vector<std::vector<uint8_t>> oldLayers = {
            stack.layer(0).canvas().rawData(),
            stack.layer(1).canvas().rawData()
        };
        CHECK(stack.resize(4, 4, {0, 0, 0, 0}));
        const std::vector<std::vector<uint8_t>> newLayers = {
            stack.layer(0).canvas().rawData(),
            stack.layer(1).canvas().rawData()
        };

        golden::UndoStack undoStack(stack);
        undoStack.push(std::make_unique<golden::CanvasResizeCommand>(
            8, 8, oldLayers, 4, 4, newLayers));

        undoStack.undo();
        CHECK(stack.width() == 8 && stack.height() == 8);
        CHECK((stack.layer(0).canvas().pixel(0, 0) == golden::Color{0, 0, 0, 0}));
        CHECK((stack.layer(0).canvas().pixel(1, 1) == golden::Color{10, 20, 30, 255}));
        CHECK((stack.layer(1).canvas().pixel(7, 7) == golden::Color{200, 100, 50, 255}));

        undoStack.redo();
        CHECK(stack.width() == 4 && stack.height() == 4);
        CHECK((stack.layer(0).canvas().pixel(0, 0) == golden::Color{0, 0, 0, 0}));
        CHECK((stack.layer(0).canvas().pixel(1, 1) == golden::Color{10, 20, 30, 255}));
    }
}

void testCanvasSafetyPremultipliedResampleAndSubRectBounds() {
    {
        golden::Canvas cZero(0, 0);
        CHECK(cZero.width() == 0 && cZero.height() == 0 && cZero.rawData().empty());
        golden::Canvas cNeg(-5, 10);
        CHECK(cNeg.width() == 0 && cNeg.height() == 0 && cNeg.rawData().empty());
        cNeg.setPixel(0, 0, {255, 0, 0, 255});
        CHECK((cNeg.pixel(0, 0) == golden::Color{0, 0, 0, 0}));
        CHECK(!cNeg.crop({0, 0, 1, 1}));
        CHECK(!cNeg.resample(2, 2));
        cNeg.rotate90(true);
        cNeg.flip(true);
        CHECK(cNeg.resize(4, 4, {10, 20, 30, 255}));
        CHECK((cNeg.pixel(3, 3) == golden::Color{10, 20, 30, 255}));
    }

    {
        golden::Canvas c(2, 1, {0, 0, 0, 0});
        c.setPixel(0, 0, {255, 255, 255, 255});
        c.setPixel(1, 0, {0, 0, 0, 0});
        CHECK(c.resample(3, 1, false));
        const golden::Color mid = c.pixel(1, 0);
        CHECK(mid.r == 255 && mid.g == 255 && mid.b == 255);
        CHECK(mid.a >= 127 && mid.a <= 128);

        golden::Canvas cRed(2, 1, {0, 0, 0, 0});
        cRed.setPixel(0, 0, {255, 40, 20, 255});
        cRed.setPixel(1, 0, {0, 0, 0, 0});
        CHECK(cRed.resample(3, 1, false));
        const golden::Color midRed = cRed.pixel(1, 0);
        CHECK(midRed.r == 255 && midRed.g == 40 && midRed.b == 20);
        CHECK(midRed.a >= 127 && midRed.a <= 128);
    }

    {
        golden::Canvas c(10, 10, {255, 255, 255, 255});
        const auto unchanged = c.rawData();
        golden::PaintStrokeCommand emptyCmd(10, 10, unchanged, unchanged);
        emptyCmd.undo(c);
        CHECK(c.rawData().size() == 10 * 10 * 4);
        CHECK(c.rawData() == unchanged);
        emptyCmd.redo(c);
        CHECK(c.rawData() == unchanged);

        std::vector<uint8_t> patch(5 * 2 * 4, 0);
        for (int i = 0; i < 10; ++i) {
            patch[i * 4] = 200;
            patch[i * 4 + 1] = 10;
            patch[i * 4 + 2] = 20;
            patch[i * 4 + 3] = 255;
        }
        golden::PaintStrokeCommand leftCross({-2, 1, 5, 2}, patch, patch);
        leftCross.redo(c);
        CHECK((c.pixel(0, 1) == golden::Color{200, 10, 20, 255}));
        CHECK((c.pixel(2, 2) == golden::Color{200, 10, 20, 255}));
        CHECK((c.pixel(3, 1) == golden::Color{255, 255, 255, 255}));

        golden::PaintStrokeCommand rightCross({8, 5, 5, 2}, patch, patch);
        rightCross.redo(c);
        CHECK((c.pixel(8, 5) == golden::Color{200, 10, 20, 255}));
        CHECK((c.pixel(9, 6) == golden::Color{200, 10, 20, 255}));
        CHECK((c.pixel(7, 5) == golden::Color{255, 255, 255, 255}));

        golden::PaintStrokeCommand offLeft({-10, 0, 3, 2}, patch, patch);
        offLeft.redo(c);
        golden::PaintStrokeCommand offRight({15, 0, 3, 2}, patch, patch);
        offRight.redo(c);
        golden::PaintStrokeCommand shortPatch({0, 0, 5, 2}, {1, 2, 3}, {1, 2, 3});
        shortPatch.redo(c);
        CHECK((c.pixel(0, 0) == golden::Color{255, 255, 255, 255}));
    }
}

void testBrushesMyPaintAndShapes() {
    {
        for (int sz : {15, 16}) {
            golden::Canvas c(80, 80, {255, 255, 255, 255});
            golden::Brush spray(golden::BrushType::SprayCan, {0, 0, 0, 255}, sz, 1.0f);
            spray.setUseMyPaint(false);
            spray.resetRng(0xCAFEBABE);
            for (int k = 0; k < 60; ++k) {
                spray.paintPoint(c, {40, 40});
            }
            const int maxRadius = (sz + 1) / 2;
            int q0 = 0, q1 = 0, q2 = 0, q3 = 0;
            for (int y = 0; y < 80; ++y) {
                for (int x = 0; x < 80; ++x) {
                    if (c.pixel(x, y) != golden::Color{255, 255, 255, 255}) {
                        CHECK(std::abs(x - 40) <= maxRadius);
                        CHECK(std::abs(y - 40) <= maxRadius);
                        if (x > 40 && y > 40) ++q0;
                        if (x < 40 && y > 40) ++q1;
                        if (x < 40 && y < 40) ++q2;
                        if (x > 40 && y < 40) ++q3;
                    }
                }
            }
            CHECK(q0 > 0 && q1 > 0 && q2 > 0 && q3 > 0);
        }
    }

    {
        golden::Canvas c(32, 32, {255, 255, 255, 255});
        golden::Brush pen(golden::BrushType::PixelPen, {255, 0, 0, 255}, 1, 1.0f);
        pen.setPixelPerfect(true);
        pen.beginStroke(c, {10, 10});
        pen.continueStroke(c, {12, 10}, 0.01);
        pen.continueStroke(c, {12, 8}, 0.01);
        pen.continueStroke(c, {11, 8}, 0.01);
        pen.continueStroke(c, {11, 10}, 0.01);
        pen.continueStroke(c, {12, 10}, 0.01);
        pen.endStroke(c);
        CHECK((c.pixel(11, 10) == golden::Color{255, 0, 0, 255}));
    }

    {
        golden::Canvas c(200, 200, {255, 255, 255, 255});
        golden::Brush pen(golden::BrushType::PixelPen, {0, 0, 0, 255}, 1, 1.0f);
        pen.setPixelPerfect(true);
        pen.beginStroke(c, {2, 2});
        for (int i = 0; i < 150; ++i) {
            pen.continueStroke(c, {2 + i + 1, 2 + i}, 0.005);
            pen.continueStroke(c, {2 + i + 1, 2 + i + 1}, 0.005);
        }
        pen.endStroke(c);
        for (int i = 0; i < 150; ++i) {
            CHECK((c.pixel(2 + i, 2 + i) == golden::Color{0, 0, 0, 255}));
            CHECK((c.pixel(2 + i + 1, 2 + i) == golden::Color{255, 255, 255, 255}));
        }
        CHECK((c.pixel(152, 152) == golden::Color{0, 0, 0, 255}));
    }

    {
        golden::Canvas zeroCanvas(0, 0);
        golden::Brush oil(golden::BrushType::OilBrush, {0, 0, 0, 255}, 12, 1.0f);
        oil.setUseMyPaint(true);
        const golden::Rect r = oil.paintLine(zeroCanvas, {0, 0}, {10, 10});
        CHECK(r.isEmpty());
    }

    {
        for (golden::BrushType bt : {golden::BrushType::Marker, golden::BrushType::OilBrush, golden::BrushType::Watercolor}) {
            golden::Canvas c(90, 50, {255, 255, 255, 255});
            golden::Brush b(bt, {0, 0, 0, 255}, 14, 0.25f);
            b.setUseMyPaint(true);
            b.beginStroke(c, {15, 25});
            for (int x = 20; x <= 75; x += 5) {
                b.continueStroke(c, {x, 25}, 0.016);
            }
            b.endStroke(c);

            int minInteriorR = 255;
            for (int x = 30; x <= 60; ++x) {
                minInteriorR = std::min(minInteriorR, static_cast<int>(c.pixel(x, 25).r));
            }
            CHECK(minInteriorR < 250);
            CHECK(static_cast<int>(c.pixel(15, 25).r) >= minInteriorR - 2);
            CHECK(static_cast<int>(c.pixel(75, 25).r) >= minInteriorR - 2);
        }
    }

    {
        golden::Canvas c(200, 200, {255, 255, 255, 255});
        golden::ShapeParams curve;
        curve.type = golden::ShapeType::QuadraticCurve;
        curve.useExplicitPoints = true;
        curve.p0 = {40.0f, 100.0f};
        curve.p1 = {100.0f, 20.0f};
        curve.p2 = {160.0f, 100.0f};
        curve.hasStroke = true;
        curve.strokeColor = {0, 120, 255, 255};
        curve.strokeWidth = 6.0f;
        curve.rotationDeg = 180.0f;

        golden::stampShape(c, curve);
        CHECK((c.pixel(100, 140) == golden::Color{0, 120, 255, 255}));
        CHECK((c.pixel(100, 60) == golden::Color{255, 255, 255, 255}));
    }

    {
        golden::Canvas cPP(80, 60, {255, 255, 255, 255});
        golden::Canvas cPluto(80, 60, {255, 255, 255, 255});

        golden::ShapeParams rect;
        rect.type = golden::ShapeType::Rectangle;
        rect.x = 20.0f;
        rect.y = 15.0f;
        rect.width = 40.0f;
        rect.height = 30.0f;
        rect.hasFill = true;
        rect.fillColor = {20, 180, 60, 255};
        rect.hasStroke = true;
        rect.strokeColor = {200, 10, 90, 255};
        rect.strokeWidth = 4.0f;

        rect.pixelPerfect = true;
        golden::stampShape(cPP, rect);

        rect.pixelPerfect = false;
        golden::stampShape(cPluto, rect);

        CHECK(cPP.rawData() == cPluto.rawData());
    }
}

} // namespace

int main() {
    testIncrementalDirtyRectAndUndoInvalidation();
    testLayerStackIntegrityAndResizeCommand();
    testCanvasSafetyPremultipliedResampleAndSubRectBounds();
    testBrushesMyPaintAndShapes();
    std::cout << "test_phase2_core: todos os criterios da Fase 2 validados com sucesso\n";
    return 0;
}
