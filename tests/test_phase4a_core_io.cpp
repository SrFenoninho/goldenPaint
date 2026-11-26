#include <QApplication>
#include <QBuffer>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QTemporaryDir>

#include <zip.h>
#include <clocale>
#include <cmath>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/flood_fill.h"
#include "golden/layer_stack.h"
#include "golden/selection.h"
#include "golden/shapes.h"
#include "golden/undo_stack.h"
#include "ora_io.h"

namespace {

void writeRawZip(const QString& path, const std::vector<std::pair<std::string, std::string>>& entries, bool storeFirst) {
    int err = 0;
    zip_t* z = zip_open(path.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &err);
    CHECK(z != nullptr);
    for (size_t i = 0; i < entries.size(); ++i) {
        zip_source_t* src = zip_source_buffer(z, entries[i].second.data(), entries[i].second.size(), 0);
        CHECK(src != nullptr);
        const zip_int64_t idx = zip_file_add(z, entries[i].first.c_str(), src, ZIP_FL_OVERWRITE);
        CHECK(idx >= 0);
        if (i == 0 && storeFirst) {
            CHECK(zip_set_file_compression(z, idx, ZIP_CM_STORE, 0) == 0);
        }
    }
    CHECK(zip_close(z) == 0);
}

std::string makeSmallPngBytes() {
    QImage img(4, 4, QImage::Format_RGBA8888);
    img.fill(QColor(12, 34, 56, 255));
    QByteArray ba;
    QBuffer buf(&ba);
    buf.open(QIODevice::WriteOnly);
    CHECK(img.save(&buf, "PNG"));
    return std::string(ba.constData(), static_cast<size_t>(ba.size()));
}

void testPasteBlockWhiteNoWraparound() {
    golden::Canvas c(1, 1, {255, 255, 255, 4});
    std::vector<uint8_t> block = {255, 255, 255, 200};
    golden::pasteBlock(c, 0, 0, 1, 1, block, true);
    const auto px = c.pixel(0, 0);
    CHECK(px.r == 255 && px.g == 255 && px.b == 255 && px.a >= 200);

    for (int dstA = 0; dstA <= 255; dstA += 5) {
        for (int srcA = 1; srcA <= 254; srcA += 7) {
            golden::Canvas sc(1, 1, {255, 255, 255, static_cast<uint8_t>(dstA)});
            std::vector<uint8_t> sb = {255, 255, 255, static_cast<uint8_t>(srcA)};
            golden::pasteBlock(sc, 0, 0, 1, 1, sb, true);
            const auto out = sc.pixel(0, 0);
            CHECK(out.r == 255 && out.g == 255 && out.b == 255);
            CHECK(out.a >= static_cast<uint8_t>(srcA));
        }
    }

    golden::Canvas shapeCanvas(40, 40, {255, 255, 255, 4});
    golden::ShapeParams sp;
    sp.type = golden::ShapeType::Ellipse;
    sp.x = 4;
    sp.y = 4;
    sp.width = 32;
    sp.height = 32;
    sp.hasFill = true;
    sp.fillColor = {255, 255, 255, 255};
    sp.hasStroke = true;
    sp.strokeColor = {255, 255, 255, 255};
    sp.strokeWidth = 3.0f;
    golden::stampShape(shapeCanvas, sp);
    for (int y = 0; y < 40; ++y) {
        for (int x = 0; x < 40; ++x) {
            const auto p = shapeCanvas.pixel(x, y);
            if (p.a > 0) {
                CHECK(p.r >= 250 && p.g >= 250 && p.b >= 250);
            }
        }
    }
}

void testOraSecurityAndLocale() {
    QTemporaryDir dir;
    CHECK(dir.isValid());

    {
        const QString path = dir.path() + QStringLiteral("/bad_merged.ora");
        writeRawZip(path, {
            {"mimetype", "image/openraster"},
            {"mergedimage.png", "NOT_A_VALID_PNG_DATA"}
        }, true);

        golden::LayerStack stack(8, 8, {255, 255, 255, 255});
        QString err;
        CHECK(!golden_app::loadLayerStackFromOra(stack, path, &err));
        CHECK(!err.isEmpty());
    }

    {
        const QString path = dir.path() + QStringLiteral("/overflow_dims.ora");
        const std::string xml =
            "<?xml version='1.0' encoding='UTF-8'?>"
            "<image w='1073741824' h='1073741824' version='0.0.1'><stack>"
            "<layer name='L1' src='data/l.png' opacity='1.0' visibility='visible' x='0' y='0'/>"
            "<layer name='L2' src='data/l.png' opacity='1.0' visibility='visible' x='0' y='0'/>"
            "<layer name='L3' src='data/l.png' opacity='1.0' visibility='visible' x='0' y='0'/>"
            "<layer name='L4' src='data/l.png' opacity='1.0' visibility='visible' x='0' y='0'/>"
            "</stack></image>";
        writeRawZip(path, {
            {"mimetype", "image/openraster"},
            {"stack.xml", xml},
            {"data/l.png", makeSmallPngBytes()}
        }, true);

        golden::LayerStack stack(8, 8, {255, 255, 255, 255});
        QString err;
        CHECK(!golden_app::loadLayerStackFromOra(stack, path, &err));
        CHECK(!err.isEmpty());
    }

    {
        const QString path = dir.path() + QStringLiteral("/huge_offset.ora");
        const std::string xml =
            "<?xml version='1.0' encoding='UTF-8'?>"
            "<image w='10' h='10' version='0.0.1'><stack>"
            "<layer name='Far' src='data/l.png' opacity='1.0' visibility='visible' x='2147483647' y='2147483647'/>"
            "</stack></image>";
        writeRawZip(path, {
            {"mimetype", "image/openraster"},
            {"stack.xml", xml},
            {"data/l.png", makeSmallPngBytes()}
        }, true);

        golden::LayerStack stack(4, 4, {255, 255, 255, 255});
        QString err;
        CHECK(golden_app::loadLayerStackFromOra(stack, path, &err));
        CHECK(stack.width() == 10 && stack.height() == 10);
        CHECK((stack.layer(0).canvas().pixel(0, 0) == golden::Color{0, 0, 0, 0}));
    }

    {
        const char* prevLocale = std::setlocale(LC_ALL, nullptr);
        const std::string savedLocale = prevLocale ? std::string(prevLocale) : std::string("C");
        std::setlocale(LC_ALL, "C");

        golden::LayerStack stack(12, 10, {255, 255, 255, 255});
        stack.layer(0).canvas().setPixel(3, 4, {90, 180, 240, 255});
        const QString accentedPath = dir.path() + QStringLiteral("/coração_ação.ora");
        QString err;
        CHECK(golden_app::saveLayerStackToOra(stack, accentedPath, &err));
        CHECK(QFile::exists(accentedPath));

        golden::LayerStack loaded(2, 2, {0, 0, 0, 0});
        CHECK(golden_app::loadLayerStackFromOra(loaded, accentedPath, &err));
        CHECK(loaded.width() == 12 && loaded.height() == 10);
        CHECK((loaded.layer(0).canvas().pixel(3, 4) == golden::Color{90, 180, 240, 255}));

        std::setlocale(LC_ALL, savedLocale.c_str());
    }

    {
        golden::LayerStack stack(16, 16, {10, 20, 30, 255});
        golden::Canvas tooSmall(4, 4, {255, 255, 255, 255});
        stack.renderComposite(tooSmall);
        CHECK((tooSmall.pixel(0, 0) == golden::Color{255, 255, 255, 255}));
        golden::Canvas ov(16, 16, {99, 99, 99, 255});
        stack.renderCompositeWithOverride(tooSmall, 0, ov);
        CHECK((tooSmall.pixel(0, 0) == golden::Color{255, 255, 255, 255}));

        std::vector<uint8_t> emptyVec;
        golden::PaintStrokeCommand cmd(100, 100, emptyVec, emptyVec, 0);
        CHECK(cmd.rect().isEmpty());
    }
}

void testBrushOpacitySpraySimpleAndEraser() {
    {
        golden::Canvas cZero(50, 50, {255, 255, 255, 255});
        golden::Canvas c1(50, 50, {255, 255, 255, 255});
        golden::Canvas c50(50, 50, {255, 255, 255, 255});
        golden::Canvas c100(50, 50, {255, 255, 255, 255});

        golden::Brush b0(golden::BrushType::Watercolor, {0, 0, 0, 255}, 14, 0.0f);
        golden::Brush b1(golden::BrushType::Watercolor, {0, 0, 0, 255}, 14, 0.01f);
        golden::Brush b50(golden::BrushType::Watercolor, {0, 0, 0, 255}, 14, 0.50f);
        golden::Brush b100(golden::BrushType::Watercolor, {0, 0, 0, 255}, 14, 1.0f);

        b0.paintLine(cZero, {10, 25}, {40, 25});
        b1.paintLine(c1, {10, 25}, {40, 25});
        b50.paintLine(c50, {10, 25}, {40, 25});
        b100.paintLine(c100, {10, 25}, {40, 25});

        CHECK(cZero.pixel(25, 25) == (golden::Color{255, 255, 255, 255}));
        CHECK(c1.pixel(25, 25).r < 255);
        CHECK(c1.pixel(25, 25).r > 235);
        CHECK(c50.pixel(25, 25).r < c1.pixel(25, 25).r - 30);
        CHECK(c100.pixel(25, 25).r < c50.pixel(25, 25).r - 20);
    }

    {
        golden::Canvas c0(50, 50, {255, 255, 255, 255});
        golden::Canvas c50(50, 50, {255, 255, 255, 255});
        golden::Canvas c100(50, 50, {255, 255, 255, 255});

        golden::Brush b0(golden::BrushType::Crayon, {0, 0, 0, 255}, 14, 0.0f);
        golden::Brush b50(golden::BrushType::Crayon, {0, 0, 0, 255}, 14, 0.50f);
        golden::Brush b100(golden::BrushType::Crayon, {0, 0, 0, 255}, 14, 1.0f);

        b0.resetRng(0x11223344);
        b0.paintLine(c0, {10, 25}, {40, 25});
        b50.resetRng(0x11223344);
        b50.paintLine(c50, {10, 25}, {40, 25});
        b100.resetRng(0x11223344);
        b100.paintLine(c100, {10, 25}, {40, 25});

        CHECK(c0.rawData() == std::vector<uint8_t>(50 * 50 * 4, 255));

        double sum50 = 0.0;
        double sum100 = 0.0;
        for (int y = 0; y < 50; ++y) {
            for (int x = 0; x < 50; ++x) {
                sum50 += static_cast<double>(255 - c50.pixel(x, y).r);
                sum100 += static_cast<double>(255 - c100.pixel(x, y).r);
            }
        }
        CHECK(sum50 > 0.0);
        CHECK(sum100 > sum50 * 1.25);

        golden::Canvas cDetA(50, 50, {255, 255, 255, 255});
        golden::Canvas cDetB(50, 50, {255, 255, 255, 255});
        b50.resetRng(0x55667788);
        b50.paintLine(cDetA, {10, 25}, {40, 25});
        b50.resetRng(0x55667788);
        b50.paintLine(cDetB, {10, 25}, {40, 25});
        CHECK(cDetA.rawData() == cDetB.rawData());
    }

    {
        golden::Canvas cPt(60, 60, {255, 255, 255, 255});
        golden::Brush spray(golden::BrushType::SprayCan, {0, 0, 0, 255}, 20, 1.0f);
        spray.paintPoint(cPt, {30, 30});
        const uint8_t centerR = cPt.pixel(30, 30).r;
        CHECK(centerR < 255);
        CHECK(centerR > 180);

        golden::Canvas cLine(80, 60, {255, 255, 255, 255});
        spray.paintLine(cLine, {15, 30}, {65, 30});
        CHECK(cLine.pixel(40, 30).r < 220);
        CHECK(cLine.pixel(40, 30).r > 40);
        CHECK(cLine.pixel(40, 37).r > cLine.pixel(40, 30).r);
        CHECK(cLine.pixel(40, 37).r < 255);
    }

    {
        golden::Canvas cCal(40, 20, {255, 255, 255, 255});
        golden::Brush cal(golden::BrushType::Calligraphy, {0, 0, 0, 255}, 2, 1.0f);
        cal.paintLine(cCal, {5, 10}, {34, 10});
        int paintedCols = 0;
        for (int x = 8; x <= 30; ++x) {
            bool colHit = false;
            for (int y = 8; y <= 12; ++y) {
                if (cCal.pixel(x, y).r < 255) {
                    colHit = true;
                    break;
                }
            }
            if (colHit) ++paintedCols;
        }
        CHECK(paintedCols >= 20);
    }

    {
        golden::Canvas cSimple(40, 40, {255, 255, 255, 255});
        golden::Brush simple(golden::BrushType::SimpleBrush, {0, 0, 0, 255}, 14, 1.0f);
        CHECK(simple.useMyPaint());
        simple.paintPoint(cSimple, {20, 20});
        CHECK(cSimple.pixel(20, 20).r < 20);
        CHECK(std::abs(static_cast<int>(cSimple.pixel(25, 20).r) - static_cast<int>(cSimple.pixel(20, 25).r)) <= 5);
        CHECK(std::abs(static_cast<int>(cSimple.pixel(24, 24).r) - static_cast<int>(cSimple.pixel(24, 16).r)) <= 5);
    }

    {
        golden::Canvas cWhiteErase(40, 40, {200, 50, 20, 255});
        golden::Eraser erWhite(12, {255, 255, 255, 255});
        CHECK(erWhite.useMyPaint());
        erWhite.paintLine(cWhiteErase, {10, 20}, {30, 20});
        CHECK((cWhiteErase.pixel(20, 20) == golden::Color{255, 255, 255, 255}));

        golden::Canvas cSq(40, 40, {200, 50, 20, 255});
        golden::Canvas cRound(40, 40, {200, 50, 20, 255});
        golden::Eraser erSq(16, {0, 0, 0, 0});
        golden::Eraser erRound(16, {0, 0, 0, 0});
        erSq.setUseMyPaint(true);
        erRound.setUseMyPaint(true);
        erSq.setPixelSquareTip(true);
        erRound.setPixelSquareTip(false);
        erSq.paintPoint(cSq, {20, 20});
        erRound.paintPoint(cRound, {20, 20});
        CHECK(cSq.pixel(14, 14).a < cRound.pixel(14, 14).a);
        CHECK(cRound.pixel(14, 14).a == 255);
    }
}

void testWhiteOnWhiteAndBackgroundMaskSync() {
    GoldenCanvasItem item;

    {
        item.newDocument(60, 60);
        item.setCurrentTool(GoldenCanvasItem::PixelPenTool);
        item.setBrushSize(1);
        item.setPixelPerfectStroke(true);
        item.setActiveColor(QColor(255, 255, 255, 255));

        item.startStroke(10, 10);
        item.continueStroke(11, 10);
        item.continueStroke(11, 11);
        item.continueStroke(12, 11);
        item.continueStroke(12, 12);
        item.endStroke();

        const auto& c = item.layerStack().layer(0).canvas();
        for (int y = 0; y < 60; ++y) {
            for (int x = 0; x < 60; ++x) {
                CHECK((c.pixel(x, y) == golden::Color{255, 255, 255, 255}));
            }
        }

        item.setCanvasTransparent(true);
        CHECK(c.pixel(2, 2).a == 0);
        CHECK((c.pixel(10, 10) == golden::Color{255, 255, 255, 255}));
        CHECK((c.pixel(11, 11) == golden::Color{255, 255, 255, 255}));
        CHECK((c.pixel(12, 12) == golden::Color{255, 255, 255, 255}));
        CHECK(c.pixel(11, 10).a == 0);

        item.undo();
        CHECK(!item.canvasTransparent());
        item.undo();
        item.setCanvasTransparent(true);
        CHECK(c.pixel(10, 10).a == 0);
        CHECK(c.pixel(12, 12).a == 0);
    }

    for (int tool : {GoldenCanvasItem::OilBrushTool, GoldenCanvasItem::WatercolorTool}) {
        item.newDocument(60, 60);
        item.setCurrentTool(tool);
        item.setBrushSize(10);
        item.setBrushOpacity(100);
        item.setActiveColor(QColor(255, 255, 255, 255));
        item.startStroke(15, 30);
        item.continueStroke(30, 30);
        item.continueStroke(45, 30);
        item.endStroke();

        const auto& c = item.layerStack().layer(0).canvas();
        for (int y = 0; y < 60; ++y) {
            for (int x = 0; x < 60; ++x) {
                CHECK((c.pixel(x, y) == golden::Color{255, 255, 255, 255}));
            }
        }

        item.setCanvasTransparent(true);
        CHECK(c.pixel(2, 2).a == 0);
        CHECK((c.pixel(30, 30) == golden::Color{255, 255, 255, 255}));
    }

    {
        item.newDocument(50, 50);
        item.setCurrentTool(GoldenCanvasItem::PixelPenTool);
        item.setBrushSize(1);
        item.setPixelPerfectStroke(false);
        item.setActiveColor(QColor(255, 0, 0, 255));
        item.startStroke(10, 10);
        item.continueStroke(30, 10);
        item.continueStroke(30, 30);
        item.continueStroke(10, 30);
        item.continueStroke(10, 10);
        item.endStroke();

        item.setCurrentTool(GoldenCanvasItem::FloodFillTool);
        item.setFillTolerance(0);
        item.setFillContiguous(true);
        item.setActiveColor(QColor(255, 255, 255, 255));
        item.startStroke(20, 20);

        item.setCanvasTransparent(true);
        const auto& c0 = item.layerStack().layer(0).canvas();
        CHECK((c0.pixel(20, 20) == golden::Color{255, 255, 255, 255}));
        CHECK(c0.pixel(2, 2).a == 0);
    }

    {
        item.newDocument(60, 60);
        item.setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
        item.setShapeHasFill(true);
        item.setShapeFillColor(QColor(255, 255, 255, 255));
        item.setShapeHasStroke(false);
        CHECK(item.beginShapeBox(15, 15, 20, 20));
        CHECK(item.stampActiveShape());
        item.cancelActiveShape();

        item.setCanvasTransparent(true);
        const auto& c0 = item.layerStack().layer(0).canvas();
        CHECK((c0.pixel(25, 25) == golden::Color{255, 255, 255, 255}));
        CHECK(c0.pixel(2, 2).a == 0);
    }

    {
        item.newDocument(60, 50);
        CHECK(item.addLayer(QStringLiteral("Arte")));
        item.setCurrentTool(GoldenCanvasItem::PixelPenTool);
        item.setBrushSize(6);
        item.setActiveColor(QColor(0, 80, 220, 255));
        item.startStroke(25, 25);
        item.endStroke();

        CHECK(item.moveLayerDown(1));
        item.setCanvasTransparent(true);
        CHECK((item.layerStack().layer(0).canvas().pixel(25, 25) == golden::Color{0, 80, 220, 255}));
        CHECK(item.layerStack().layer(0).canvas().pixel(2, 2).a == 0);

        item.undo();
        item.undo();
        CHECK(item.layerStack().layer(1).canvas().pixel(25, 25) == (golden::Color{0, 80, 220, 255}));
        item.setCanvasTransparent(true);
        CHECK(item.layerStack().layer(0).canvas().pixel(25, 25).a == 0);
    }

    {
        item.newDocument(40, 20);
        item.setCurrentTool(GoldenCanvasItem::PixelPenTool);
        item.setBrushSize(1);
        item.setActiveColor(QColor(255, 255, 255, 255));
        item.startStroke(5, 3);
        item.endStroke();

        item.rotateCanvas90(true);
        CHECK(item.canvasWidth() == 20 && item.canvasHeight() == 40);
        item.setCanvasTransparent(true);
        CHECK((item.layerStack().layer(0).canvas().pixel(16, 5) == golden::Color{255, 255, 255, 255}));
        CHECK(item.layerStack().layer(0).canvas().pixel(0, 0).a == 0);

        item.undo();
        item.undo();
        CHECK(item.canvasWidth() == 40 && item.canvasHeight() == 20);
        item.setCanvasTransparent(true);
        CHECK((item.layerStack().layer(0).canvas().pixel(5, 3) == golden::Color{255, 255, 255, 255}));
        CHECK(item.layerStack().layer(0).canvas().pixel(0, 0).a == 0);
    }
}

void testFloodFillMergeDownAndUndoBudget() {
    {
        golden::Canvas c(10, 4, {0, 0, 0, 0});
        for (int x = 5; x < 10; ++x) {
            for (int y = 0; y < 4; ++y) {
                c.setPixel(x, y, {255, 128, 64, 0});
            }
        }
        golden::floodFill(c, {1, 1}, {10, 20, 30, 255}, 0, true);
        CHECK((c.pixel(0, 0) == golden::Color{10, 20, 30, 255}));
        CHECK((c.pixel(8, 2) == golden::Color{10, 20, 30, 255}));

        golden::Canvas cBlend(8, 8, {255, 255, 255, 255});
        golden::floodFill(cBlend, {2, 2}, {255, 0, 0, 128}, 0, true);
        const auto p = cBlend.pixel(4, 4);
        CHECK(p.a == 255);
        CHECK(p.r == 255);
        CHECK(std::abs(static_cast<int>(p.g) - 127) <= 1);
        CHECK(std::abs(static_cast<int>(p.b) - 127) <= 1);
    }

    {
        golden::LayerStack sHiddenBot(8, 8, {50, 50, 50, 255});
        sHiddenBot.setLayerVisibility(0, false);
        CHECK(sHiddenBot.addLayer("Topo", {220, 30, 40, 255}));
        const auto beforeComp = sHiddenBot.renderComposite().rawData();
        CHECK(sHiddenBot.mergeDown(1));
        CHECK(sHiddenBot.layerCount() == 1);
        CHECK(sHiddenBot.layer(0).isVisible());
        CHECK(sHiddenBot.renderComposite().rawData() == beforeComp);
    }

    {
        golden::LayerStack sBlend(8, 8, {200, 100, 50, 255});
        CHECK(sBlend.addLayer("Mult", {0, 0, 0, 0}));
        sBlend.layer(1).setBlendMode(golden::BlendMode::Multiply);
        sBlend.layer(1).canvas().setPixel(2, 2, {128, 128, 128, 255});
        CHECK(sBlend.addLayer("Norm", {0, 0, 0, 0}));
        sBlend.layer(2).canvas().setPixel(2, 2, {0, 200, 0, 128});
        sBlend.layer(2).canvas().setPixel(5, 5, {255, 0, 0, 255});

        const auto beforeComp = sBlend.renderComposite().rawData();
        CHECK(sBlend.mergeDown(2));
        CHECK(sBlend.layerCount() == 2);
        CHECK(sBlend.layer(1).blendMode() == golden::BlendMode::Normal);
        CHECK((sBlend.layer(1).canvas().pixel(0, 0) == golden::Color{0, 0, 0, 0}));
        const auto afterComp = sBlend.renderComposite().rawData();
        CHECK(beforeComp == afterComp);
    }

    {
        golden::LayerStack sZero(6, 6, {123, 45, 67, 255});
        sZero.layer(0).setOpacity(0.0f);
        CHECK(sZero.addLayer("Top", {0, 0, 0, 0}));
        sZero.layer(1).canvas().setPixel(0, 0, {10, 20, 30, 255});
        CHECK(sZero.mergeDown(1));
        CHECK((sZero.layer(0).canvas().pixel(3, 3) == golden::Color{0, 0, 0, 0}));
    }

    {
        golden::LayerStack stack(100, 100, {255, 255, 255, 255});
        CHECK(stack.addLayer("L2", {0, 0, 0, 0}));
        stack.layer(0).canvas().setPixel(10, 20, {11, 22, 33, 255});
        stack.layer(1).canvas().setPixel(30, 40, {44, 55, 66, 255});
        const auto origL0 = stack.layer(0).canvas().rawData();
        const auto origL1 = stack.layer(1).canvas().rawData();

        golden::UndoStack undo(stack);
        for (int i = 0; i < 10; ++i) {
            stack.rotate90(true);
            undo.push(std::make_unique<golden::CanvasTransformCommand>(
                golden::CanvasTransformCommand::Type::Rotate90CW));
            stack.flip(true);
            undo.push(std::make_unique<golden::CanvasTransformCommand>(
                golden::CanvasTransformCommand::Type::FlipHorizontal));
        }
        CHECK(undo.undoCount() == 20);
        CHECK(undo.memoryUsage() < 8 * 1024);

        while (undo.canUndo()) {
            undo.undo();
        }
        CHECK(stack.width() == 100 && stack.height() == 100);
        CHECK(stack.layer(0).canvas().rawData() == origL0);
        CHECK(stack.layer(1).canvas().rawData() == origL1);
    }

    {
        golden::Canvas c(50, 50, {255, 255, 255, 255});
        golden::UndoStack undo(c, 500 * 1024);
        for (int i = 0; i < 5; ++i) {
            std::vector<uint8_t> b(50 * 50 * 4, static_cast<uint8_t>(i));
            std::vector<uint8_t> a(50 * 50 * 4, static_cast<uint8_t>(i + 1));
            undo.push(std::make_unique<golden::PaintStrokeCommand>(b, a));
        }
        undo.undo();
        undo.undo();
        undo.undo();
        CHECK(undo.redoCount() == 3);
        undo.setMaxMemoryBytes(30 * 1024);
        CHECK(undo.memoryUsage() <= 30 * 1024);
        CHECK(undo.redoCount() == 0);
    }

    {
        golden::LayerStack stack(10, 10, {10, 20, 30, 255});
        CHECK(stack.addLayer("Top", {200, 100, 50, 255}));
        golden::Layer savedBot = stack.layer(0);
        golden::Layer savedTop = stack.layer(1);
        CHECK(stack.mergeDown(1));
        const auto mergedData = stack.layer(0).canvas().rawData();

        stack.setMaxMemoryBytes(10 * 10 * 4);
        golden::MergeLayerDownCommand cmd(1, savedBot, savedTop, 1);
        cmd.undo(stack);
        CHECK(stack.layerCount() == 1);
        CHECK(stack.layer(0).canvas().rawData() == mergedData);
    }
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    setupGoldenPaintApplication(app);

    testPasteBlockWhiteNoWraparound();
    testOraSecurityAndLocale();
    testBrushOpacitySpraySimpleAndEraser();
    testWhiteOnWhiteAndBackgroundMaskSync();
    testFloodFillMergeDownAndUndoBudget();

    std::cout << "test_phase4a_core_io: todos os criterios da Fase 4A validados com sucesso\n";
    return 0;
}
