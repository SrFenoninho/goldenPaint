#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "golden/brush.h"
#include "golden/eraser.h"
#include "golden/layer_stack.h"
#include "golden/selection.h"
#include "golden/shapes.h"
#include "golden/stickers.h"
#include "image_io.h"
#include "ora_io.h"

#include <QApplication>
#include <QByteArray>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QImage>
#include <QPointingDevice>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSettings>
#include <QTabletEvent>
#include <QTemporaryDir>
#include <QTest>
#include <QUrl>
#include <zip.h>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

namespace {

QtMessageHandler g_prevHandler = nullptr;
QStringList g_warnings;

void captureWarnings(QtMsgType type, const QMessageLogContext& ctx, const QString& msg) {
    if (type == QtWarningMsg || type == QtCriticalMsg || type == QtFatalMsg) {
        if (!msg.contains(QStringLiteral("This plugin does not support propagateSizeHints"))) {
            g_warnings.append(msg);
        }
    }
    if (g_prevHandler) {
        g_prevHandler(type, ctx, msg);
    }
}

QQuickItem* findVisual(QQuickItem* root, const QString& name) {
    if (!root) return nullptr;
    if (root->objectName() == name) return root;
    for (QQuickItem* ch : root->childItems()) {
        if (QQuickItem* found = findVisual(ch, name)) {
            return found;
        }
    }
    return nullptr;
}

void clickVisual(QQuickWindow* win, QQuickItem* item) {
    CHECK(item != nullptr);
    const QPoint pos = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5)).toPoint();
    QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, pos);
    QCoreApplication::processEvents();
}

int countNonWhitePixels(const golden::Canvas& c) {
    int count = 0;
    const auto& d = c.rawData();
    for (size_t i = 0; i < d.size(); i += 4) {
        if (d[i] < 250 || d[i + 1] < 250 || d[i + 2] < 250) {
            ++count;
        }
    }
    return count;
}

double sumInkDarkness(const golden::Canvas& c) {
    double total = 0.0;
    const auto& d = c.rawData();
    for (size_t i = 0; i < d.size(); i += 4) {
        total += (255.0 - d[i]) + (255.0 - d[i + 1]) + (255.0 - d[i + 2]);
    }
    return total;
}

void testCoreB16B20B24B25B26B38() {
    // B16: OilBrush low pressure draws (no dead-zone), Calligraphy/Watercolor/SimpleBrush/Eraser respond to pressure
    {
        golden::Canvas cLow(128, 64, {255, 255, 255, 255});
        golden::Canvas cHigh(128, 64, {255, 255, 255, 255});
        golden::Brush brush;
        brush.setType(golden::BrushType::OilBrush);
        brush.setSize(16);
        brush.setColor({20, 40, 200, 255});
        brush.setOpacity(1.0f);

        brush.beginStroke(cLow, {20, 32}, 0.15f);
        for (int x = 24; x <= 104; x += 4) {
            brush.continueStroke(cLow, {x, 32}, 0.016, 0.15f);
        }
        brush.endStroke(cLow);

        brush.beginStroke(cHigh, {20, 32}, 1.0f);
        for (int x = 24; x <= 104; x += 4) {
            brush.continueStroke(cHigh, {x, 32}, 0.016, 1.0f);
        }
        brush.endStroke(cHigh);

        CHECK(countNonWhitePixels(cLow) > 0);
        CHECK(sumInkDarkness(cHigh) > sumInkDarkness(cLow));
    }

    for (golden::BrushType bt : {golden::BrushType::Calligraphy, golden::BrushType::Watercolor}) {
        golden::Canvas cLow(128, 64, {255, 255, 255, 255});
        golden::Canvas cHigh(128, 64, {255, 255, 255, 255});
        golden::Brush brush;
        brush.setType(bt);
        brush.setSize(20);
        brush.setColor({10, 10, 10, 255});
        brush.setOpacity(1.0f);

        brush.beginStroke(cLow, {20, 32}, 0.15f);
        for (int x = 24; x <= 104; x += 4) {
            brush.continueStroke(cLow, {x, 32}, 0.016, 0.15f);
        }
        brush.endStroke(cLow);

        brush.beginStroke(cHigh, {20, 32}, 1.0f);
        for (int x = 24; x <= 104; x += 4) {
            brush.continueStroke(cHigh, {x, 32}, 0.016, 1.0f);
        }
        brush.endStroke(cHigh);

        CHECK(countNonWhitePixels(cLow) > 0);
        CHECK(sumInkDarkness(cHigh) > sumInkDarkness(cLow));
    }

    {
        golden::Canvas cLow(64, 64, {255, 255, 255, 255});
        golden::Canvas cHigh(64, 64, {255, 255, 255, 255});
        golden::Brush simple;
        simple.setUseMyPaint(false);
        simple.setSize(10);
        simple.setColor({0, 0, 0, 255});
        simple.setOpacity(1.0f);

        simple.beginStroke(cLow, {16, 32}, 0.25f);
        simple.continueStroke(cLow, {48, 32}, 0.016, 0.25f);
        simple.endStroke(cLow);

        simple.beginStroke(cHigh, {16, 32}, 1.0f);
        simple.continueStroke(cHigh, {48, 32}, 0.016, 1.0f);
        simple.endStroke(cHigh);

        CHECK(sumInkDarkness(cLow) > 0.0);
        CHECK(sumInkDarkness(cHigh) > sumInkDarkness(cLow));
    }

    {
        golden::Canvas eLow(128, 64, {0, 0, 0, 255});
        golden::Canvas eHigh(128, 64, {0, 0, 0, 255});
        golden::Eraser eraser;
        eraser.setSize(24);
        eraser.setEraseColor({255, 255, 255, 255});

        eraser.beginStroke(eLow, {20, 32}, 0.15f);
        for (int x = 24; x <= 104; x += 4) {
            eraser.continueStroke(eLow, {x, 32}, 0.016, 0.15f);
        }
        eraser.endStroke(eLow);

        eraser.beginStroke(eHigh, {20, 32}, 1.0f);
        for (int x = 24; x <= 104; x += 4) {
            eraser.continueStroke(eHigh, {x, 32}, 0.016, 1.0f);
        }
        eraser.endStroke(eHigh);

        CHECK(sumInkDarkness(eHigh) < sumInkDarkness(eLow));
    }

    // B20: mergeDown non-Normal over semi-transparent layer 0 preserves composite
    {
        golden::LayerStack stack(8, 8, {255, 0, 0, 128});
        stack.addLayer("L1");
        stack.layer(1).canvas().clear({0, 255, 0, 128});
        stack.layer(1).setBlendMode(golden::BlendMode::Multiply);
        stack.addLayer("L2");
        stack.layer(2).canvas().clear({0, 0, 255, 128});
        stack.invalidate();
        const golden::Color beforePx = stack.composite().pixel(4, 4);

        CHECK(stack.mergeDown(2));
        const golden::Color afterPx = stack.composite().pixel(4, 4);
        CHECK(std::abs(static_cast<int>(afterPx.r) - static_cast<int>(beforePx.r)) <= 2);
        CHECK(std::abs(static_cast<int>(afterPx.g) - static_cast<int>(beforePx.g)) <= 2);
        CHECK(std::abs(static_cast<int>(afterPx.b) - static_cast<int>(beforePx.b)) <= 2);
        CHECK(std::abs(static_cast<int>(afterPx.a) - static_cast<int>(beforePx.a)) <= 2);
    }

    // B24: applySelectionClip partial mask avoids dark halo over transparent pixels
    {
        golden::Canvas c(4, 4, {0, 0, 0, 0});
        const auto before = c.rawData();
        c.clear({255, 255, 255, 255});
        std::vector<uint8_t> mask(16, 128);
        golden::applySelectionClip(c, before, {0, 0, 4, 4}, mask, {0, 0, 4, 4});
        const golden::Color px = c.pixel(2, 2);
        CHECK(px.r >= 253 && px.g >= 253 && px.b >= 253);
        CHECK(px.a >= 126 && px.a <= 130);
    }

    // B25: Layer::setOpacity rejects NaN/Inf
    {
        golden::Layer layer(4, 4, "L", {0, 0, 0, 0});
        layer.setOpacity(0.75f);
        layer.setOpacity(std::numeric_limits<float>::quiet_NaN());
        CHECK(std::isfinite(layer.opacity()) && std::abs(layer.opacity() - 0.75f) < 1e-5f);
        layer.setOpacity(std::numeric_limits<float>::infinity());
        CHECK(std::isfinite(layer.opacity()) && std::abs(layer.opacity() - 0.75f) < 1e-5f);
    }

    // B26: Brush::continueStroke (non-MyPaint) does not double-stamp start vertex
    {
        golden::Canvas c(32, 32, {0, 0, 0, 0});
        golden::Brush b;
        b.setUseMyPaint(false);
        b.setSize(1);
        b.setColor({255, 0, 0, 255});
        b.setOpacity(0.5f);
        b.beginStroke(c, {5, 10}, 1.0f);
        b.continueStroke(c, {15, 10}, 0.016, 1.0f);
        b.endStroke(c);
        CHECK(c.pixel(5, 10).a == c.pixel(10, 10).a);
    }

    // B38: Zero dirty rects on no-op PixelPen (alpha 0) and transparent sticker
    {
        golden::Canvas c(16, 16, {255, 255, 255, 255});
        golden::Brush pen;
        pen.setType(golden::BrushType::PixelPen);
        pen.setColor({0, 0, 0, 0});
        pen.setSize(2);
        pen.beginStroke(c, {2, 2}, 1.0f);
        const golden::Rect d1 = pen.continueStroke(c, {10, 10}, 0.016, 1.0f);
        CHECK(d1.isEmpty());

        std::vector<uint8_t> emptyRgba(4 * 4 * 4, 0);
        const golden::Rect d2 = golden::stampTransformedBuffer(
            c, emptyRgba.data(), 4, 4, 2.0f, 2.0f, 4.0f, 4.0f, 0.0f, false, false, 1.0f);
        CHECK(d2.isEmpty());
    }
}

void testOraB23B37() {
    // B37: empty path rejected
    {
        golden::LayerStack stack(8, 8, {255, 255, 255, 255});
        QString err;
        CHECK(!golden_app::saveLayerStackToOra(stack, QString(), &err));
    }

    // B23: extreme int64 offset does not wrap into canvas, and nested stack opacity > 1.0 is clamped before multiplying
    QTemporaryDir tmp;
    CHECK(tmp.isValid());
    const QString oraPath = tmp.filePath(QStringLiteral("hostile_b23.ora"));

    QImage redPng(4, 4, QImage::Format_RGBA8888);
    redPng.fill(QColor(255, 0, 0, 255));
    QByteArray pngBytes;
    {
        QBuffer buf(&pngBytes);
        CHECK(buf.open(QIODevice::WriteOnly));
        CHECK(redPng.save(&buf, "PNG"));
    }

    const QByteArray mimeBytes("image/openraster");
    const QByteArray stackXml(
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<image w=\"16\" h=\"16\">\n"
        "  <stack opacity=\"0.5\">\n"
        "    <stack x=\"2000\" opacity=\"2.0\">\n"
        "      <layer name=\"Far\" src=\"data/red.png\" x=\"9223372036854775000\" y=\"0\" opacity=\"1.0\" visibility=\"visible\" />\n"
        "    </stack>\n"
        "    <stack opacity=\"2.0\">\n"
        "      <layer name=\"Near\" src=\"data/red.png\" x=\"0\" y=\"0\" opacity=\"1.0\" visibility=\"visible\" />\n"
        "    </stack>\n"
        "  </stack>\n"
        "</image>\n");

    int zipErr = 0;
    zip_t* za = zip_open(oraPath.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &zipErr);
    CHECK(za != nullptr);
    auto addMem = [&](const char* name, const QByteArray& bytes) {
        zip_source_t* s = zip_source_buffer(za, bytes.constData(), static_cast<zip_uint64_t>(bytes.size()), 0);
        CHECK(s != nullptr);
        CHECK(zip_file_add(za, name, s, ZIP_FL_OVERWRITE | ZIP_FL_ENC_UTF_8) >= 0);
    };
    addMem("mimetype", mimeBytes);
    addMem("stack.xml", stackXml);
    addMem("data/red.png", pngBytes);
    CHECK(zip_close(za) == 0);

    golden::LayerStack loaded(1, 1);
    QString err;
    CHECK(golden_app::loadLayerStackFromOra(loaded, oraPath, &err));
    CHECK(loaded.layerCount() == 2);
    // "Far" layer must NOT wrap around into (0, 0)
    int farIdx = -1;
    int nearIdx = -1;
    for (size_t i = 0; i < loaded.layerCount(); ++i) {
        if (loaded.layer(i).name() == "Far") farIdx = static_cast<int>(i);
        if (loaded.layer(i).name() == "Near") nearIdx = static_cast<int>(i);
    }
    CHECK(farIdx >= 0 && nearIdx >= 0);
    CHECK(loaded.layer(static_cast<size_t>(farIdx)).canvas().pixel(0, 0).a == 0);
    // "Near" layer inside stack(opacity=2.0) under stack(opacity=0.5) must have opacity 0.5 (not 1.0)
    CHECK(std::abs(loaded.layer(static_cast<size_t>(nearIdx)).opacity() - 0.5f) < 0.02f);
}

void testB16TabletGuards(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(200, 200);
    canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
    canvasItem->setActiveColor(QColor(255, 0, 0, 255));
    canvasItem->setBrushSize(12);
    canvasItem->setPanX(40.0);
    canvasItem->setPanY(40.0);
    canvasItem->setZoom(1.0);
    QCoreApplication::processEvents();

    QPointingDevice stylus(QStringLiteral("Stylus"), 77, QInputDevice::DeviceType::Stylus,
                           QPointingDevice::PointerType::Pen,
                           QInputDevice::Capability::Position | QInputDevice::Capability::Pressure,
                           1, 0);

    // Hidden layer must block tablet press/move
    canvasItem->setLayerVisibility(0, false);
    QCoreApplication::processEvents();
    const QPointF pt = canvasItem->mapToScene(QPointF(100.0, 100.0));
    QTabletEvent pressHidden(QEvent::TabletPress, &stylus, pt, pt, 0.8f, 0, 0, 0, 0, 0,
                             Qt::NoModifier, Qt::LeftButton, Qt::LeftButton);
    QCoreApplication::sendEvent(window, &pressHidden);
    QTabletEvent relHidden(QEvent::TabletRelease, &stylus, pt, pt, 0.0f, 0, 0, 0, 0, 0,
                           Qt::NoModifier, Qt::NoButton, Qt::LeftButton);
    QCoreApplication::sendEvent(window, &relHidden);
    QCoreApplication::processEvents();
    canvasItem->setLayerVisibility(0, true);
    QCoreApplication::processEvents();
    CHECK(canvasItem->pixelColor(100, 100) == QColor(255, 255, 255, 255));

    // Stylus press over visible workspaceVScrollBar must NOT paint canvas underneath
    canvasItem->setZoom(6.0);
    QCoreApplication::processEvents();
    auto* vBar = findVisual(window->contentItem(), QStringLiteral("workspaceVScrollBar"));
    CHECK(vBar != nullptr && vBar->isVisible());
    const QPointF sbScene = vBar->mapToScene(QPointF(vBar->width() * 0.5, vBar->height() * 0.5));
    const QPointF sbCanvas = canvasItem->mapFromScene(sbScene);
    if (sbCanvas.x() >= 0 && sbCanvas.x() < canvasItem->canvasWidth() &&
        sbCanvas.y() >= 0 && sbCanvas.y() < canvasItem->canvasHeight()) {
        QTabletEvent pressSb(QEvent::TabletPress, &stylus, sbScene, sbScene, 0.9f, 0, 0, 0, 0, 0,
                             Qt::NoModifier, Qt::LeftButton, Qt::LeftButton);
        QCoreApplication::sendEvent(window, &pressSb);
        QTabletEvent relSb(QEvent::TabletRelease, &stylus, sbScene, sbScene, 0.0f, 0, 0, 0, 0, 0,
                           Qt::NoModifier, Qt::NoButton, Qt::LeftButton);
        QCoreApplication::sendEvent(window, &relSb);
        QCoreApplication::processEvents();
        CHECK(canvasItem->pixelColor(static_cast<int>(sbCanvas.x()), static_cast<int>(sbCanvas.y()))
              == QColor(255, 255, 255, 255));
    }
}

void testB17CurvesAndLineDrag(GoldenCanvasItem* canvasItem) {
    // 1. Curve flip syncs shapeControlPoints() and rendered geometry
    canvasItem->newDocument(200, 200);
    canvasItem->setCurrentTool(GoldenCanvasItem::ShapeTool);
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::QuadraticCurve));
    canvasItem->setShapeStrokeColor(QColor(220, 20, 20, 255));
    canvasItem->setShapeStrokeWidth(6);
    CHECK(canvasItem->beginShapeBox(20, 20, 100, 80));
    const QPointF apexBefore = canvasItem->shapeControlPoints().at(1).toPointF();
    CHECK(std::abs(apexBefore.y() - 20.0) < 0.5);

    canvasItem->setShapeFlipV(true);
    CHECK(canvasItem->shapeFlipV());
    const QPointF apexAfter = canvasItem->shapeControlPoints().at(1).toPointF();
    CHECK(std::abs(apexAfter.y() - 100.0) < 0.5);
    CHECK(canvasItem->commitActiveShape());
    // Flipped quadratic curve peak is at y=60 (midpoint between endpoints y=20 and control y=100)
    CHECK(canvasItem->pixelColor(70, 60) != QColor(255, 255, 255, 255));

    // 2. Editing a control point on a rotated curve bakes rotation with zero jump on untouched points
    canvasItem->newDocument(240, 240);
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::FivePointCurve));
    CHECK(canvasItem->beginShapeBox(40, 60, 120, 80));
    canvasItem->setShapeRotation(45.0);
    const QVariantList ptsBefore = canvasItem->shapeControlPoints();
    CHECK(ptsBefore.size() == 5);
    const QPointF p4Local = ptsBefore.at(4).toPointF();
    const QPointF boxCenter(40.0 + 60.0, 60.0 + 40.0);
    const double rad = 45.0 * 3.14159265358979323846 / 180.0;
    const QPointF p4ExpectedWorld(
        boxCenter.x() + (p4Local.x() - boxCenter.x()) * std::cos(rad) - (p4Local.y() - boxCenter.y()) * std::sin(rad),
        boxCenter.y() + (p4Local.x() - boxCenter.x()) * std::sin(rad) + (p4Local.y() - boxCenter.y()) * std::cos(rad));

    canvasItem->setShapeControlPoint(0, 30.0, 70.0);
    CHECK(std::abs(canvasItem->shapeRotation()) < 1e-4);
    const QPointF p4After = canvasItem->shapeControlPoints().at(4).toPointF();
    CHECK(std::hypot(p4After.x() - p4ExpectedWorld.x(), p4After.y() - p4ExpectedWorld.y()) < 0.05);
    canvasItem->cancelActiveShape();

    // 3. Dragging Line from bottom-right (150, 150) to top-left (50, 50) follows drag diagonal
    canvasItem->newDocument(200, 200);
    canvasItem->setCurrentTool(GoldenCanvasItem::ShapeTool);
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Line));
    canvasItem->setShapeStrokeColor(QColor(0, 0, 220, 255));
    canvasItem->setShapeStrokeWidth(6);
    canvasItem->startStroke(150, 150);
    canvasItem->continueStroke(50, 50);
    canvasItem->endStroke();
    CHECK(canvasItem->shapeFlipH());
    CHECK(!canvasItem->shapeFlipV());
    CHECK(canvasItem->commitActiveShape());
    CHECK(canvasItem->pixelColor(100, 100) != QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(150, 50) == QColor(255, 255, 255, 255));
}

void testB18B19B28B29B30B31(GoldenCanvasItem* canvasItem) {
    // B18: Rotated selection hit-test + cropToSelection rotated bounds + exclusive overlays
    canvasItem->newDocument(200, 200);
    canvasItem->setActiveColor(QColor(220, 30, 30, 255));
    canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
    canvasItem->setSelection(50, 80, 100, 20);
    canvasItem->startStroke(80, 90); // fills (50..150, 80..100) red
    canvasItem->setCurrentTool(GoldenCanvasItem::SelectTool);
    canvasItem->setSelectionRotation(90.0);
    CHECK(canvasItem->hasFloatingSelection());

    // Center is (100, 90); rotated 90 deg bar spans x=[90..110], y=[40..140]
    // Clicking at (100, 50) is inside rotated bar -> stays floating
    canvasItem->startStroke(100, 50);
    canvasItem->endStroke();
    CHECK(canvasItem->hasFloatingSelection());

    // cropToSelection must preserve rotated height (~100), not amputate to 20
    CHECK(canvasItem->cropToSelection());
    CHECK(canvasItem->canvasHeight() >= 98);

    // Mutually exclusive overlays cancel active crop
    canvasItem->newDocument(200, 200);
    canvasItem->beginCrop();
    CHECK(canvasItem->cropActive());
    CHECK(canvasItem->beginShapeBox(20, 20, 60, 60));
    CHECK(!canvasItem->cropActive());
    canvasItem->cancelActiveShape();

    canvasItem->beginCrop();
    CHECK(canvasItem->cropActive());
    CHECK(canvasItem->beginTextBox(20, 20));
    CHECK(!canvasItem->cropActive());
    canvasItem->cancelTextBox();

    // Lasso resize + flip polygon sync
    canvasItem->newDocument(200, 200);
    QVariantList tri;
    tri << QPoint(20, 20) << QPoint(100, 20) << QPoint(20, 100);
    CHECK(canvasItem->setLassoSelection(tri));
    canvasItem->setSelectionTransformRect(20, 20, 2, 2);
    canvasItem->setSelectionTransformRect(20, 20, 120, 120);
    const auto& polyAfterResize = canvasItem->lassoPolygon();
    CHECK(polyAfterResize.size() == 3);
    CHECK(polyAfterResize[0].x == 20);
    CHECK(polyAfterResize[1].x >= 138 && polyAfterResize[1].x <= 140);
    canvasItem->flipSelection(true);
    const auto& polyAfterFlip = canvasItem->lassoPolygon();
    CHECK(polyAfterFlip[0].x >= 138 && polyAfterFlip[0].x <= 140);
    CHECK(polyAfterFlip[1].x >= 20 && polyAfterFlip[1].x <= 22);
    canvasItem->clearSelection();

    // B19: prepareExportPreview includes active shape overlay without committing it
    canvasItem->newDocument(100, 100);
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
    canvasItem->setShapeHasFill(true);
    canvasItem->setShapeHasStroke(false);
    canvasItem->setShapeFillColor(QColor(220, 20, 20, 255));
    CHECK(canvasItem->beginShapeBox(10, 10, 80, 80));
    const QVariantMap pv = canvasItem->prepareExportPreview(0, 90, 100, 100, false, Qt::white);
    const QString url = pv.value(QStringLiteral("previewUrl")).toString();
    CHECK(url.startsWith(QStringLiteral("data:image/png;base64,")));
    const QByteArray raw = QByteArray::fromBase64(url.mid(22).toLatin1());
    QImage pvImg;
    CHECK(pvImg.loadFromData(raw, "PNG"));
    const QColor centerPx = pvImg.pixelColor(pvImg.width() / 2, pvImg.height() / 2);
    CHECK(centerPx.red() > 200 && centerPx.green() < 60 && centerPx.blue() < 60);
    CHECK(canvasItem->shapeBoxActive()); // Not mutated/committed!
    canvasItem->cancelActiveShape();

    // B28: Selection changes refresh effect preview
    canvasItem->newDocument(100, 100);
    canvasItem->setEffectPreset(15); // Invert: white -> black
    canvasItem->setSelection(10, 10, 30, 30);
    CHECK(canvasItem->previewPixelColor(20, 20) == QColor(0, 0, 0, 255));
    CHECK(canvasItem->previewPixelColor(80, 80) == QColor(255, 255, 255, 255));
    canvasItem->clearSelection();
    CHECK(canvasItem->previewPixelColor(80, 80) == QColor(0, 0, 0, 255));
    canvasItem->resetEffectPreview();

    // B29: Bilinear downscale preserves 1px stroke in m_baseBackgroundMask when toggling transparent
    canvasItem->newDocument(100, 100);
    canvasItem->setResampleNearestNeighbor(false);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(1);
    canvasItem->setActiveColor(QColor(0, 0, 0, 255));
    canvasItem->startStroke(51, 10);
    canvasItem->continueStroke(51, 90);
    canvasItem->endStroke();
    CHECK(canvasItem->resizeOrResampleCanvasWithOffset(50, 50, true, 0, 0));
    canvasItem->setCanvasTransparent(true);
    bool foundOpaqueStrokePx = false;
    for (int x = 23; x <= 27; ++x) {
        if (canvasItem->pixelColor(x, 25).alpha() > 0) {
            foundOpaqueStrokePx = true;
            break;
        }
    }
    CHECK(foundOpaqueStrokePx);

    // B30: saveFile() to PNG with canvasTransparent == false flattens over white
    QTemporaryDir tmp;
    CHECK(tmp.isValid());
    canvasItem->newDocument(32, 32);
    canvasItem->setCanvasTransparent(false);
    canvasItem->setLayerVisibility(0, false);
    const QString pngPath = tmp.filePath(QStringLiteral("opaque_save.png"));
    CHECK(canvasItem->saveFile(pngPath));
    QImage savedImg(pngPath);
    CHECK(!savedImg.isNull());
    CHECK(savedImg.pixelColor(16, 16) == QColor(255, 255, 255, 255));

    // B31: Active wide-stroke 5-point curve preview renders without throwing/clipping
    canvasItem->newDocument(240, 240);
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::FivePointCurve));
    canvasItem->setShapeStrokeWidth(24);
    canvasItem->setShapeStrokeColor(QColor(10, 150, 10, 255));
    CHECK(canvasItem->beginShapeBox(40, 60, 140, 80));
    canvasItem->updateDisplayImage();
    canvasItem->cancelActiveShape();
}

void testB21B22B33B34B35B39(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    // B21: EyeDropper works on hidden layer & returns to ShapeTool even when color == activeColor
    canvasItem->newDocument(120, 120);
    canvasItem->setActiveColor(QColor(200, 30, 30, 255));
    canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
    canvasItem->startStroke(60, 60);
    canvasItem->addLayer();
    canvasItem->setLayerVisibility(1, false);
    window->setProperty("activeTab", 4);
    canvasItem->setCurrentTool(GoldenCanvasItem::ShapeTool);
    canvasItem->setShapeStrokeColor(QColor(0, 0, 0, 255));
    QCoreApplication::processEvents();

    auto* shapesPanel = findVisual(window->contentItem(), QStringLiteral("shapesPanelLayout"));
    CHECK(shapesPanel != nullptr);
    shapesPanel->setProperty("editingFillColor", false);
    shapesPanel->setProperty("waitingShapeEyeDropper", true);
    canvasItem->setCurrentTool(GoldenCanvasItem::EyeDropperTool);
    canvasItem->startStroke(60, 60);
    QCoreApplication::processEvents();
    CHECK(canvasItem->shapeStrokeColor() == QColor(200, 30, 30, 255));
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::ShapeTool);

    // B22: CanvasPanel crop width edit followed directly by clicking Concluir commits new width
    canvasItem->newDocument(200, 200);
    window->setProperty("activeTab", 5);
    canvasItem->beginCrop();
    QCoreApplication::processEvents();
    auto* inputCropW = findVisual(window->contentItem(), QStringLiteral("inputCropWidth"));
    auto* btnConfirmCrop = findVisual(window->contentItem(), QStringLiteral("btnConfirmCrop"));
    CHECK(inputCropW != nullptr && btnConfirmCrop != nullptr);
    inputCropW->setProperty("text", QStringLiteral("120"));
    clickVisual(window, btnConfirmCrop);
    CHECK(!canvasItem->cropActive());
    CHECK(canvasItem->canvasWidth() == 120);

    // B33: Rotated text box resize anchors rotated top-left & shrinks height when widened
    canvasItem->newDocument(400, 400);
    canvasItem->setCurrentTool(GoldenCanvasItem::TextTool);
    CHECK(canvasItem->beginTextBox(120, 120));
    canvasItem->setTextContent(QStringLiteral("Texto comprido que quebra em varias linhas estreitas"));
    canvasItem->resizeTextBox(70, 0);
    canvasItem->setTextRotation(45.0);
    const QRect rBefore = canvasItem->textBoxRect();
    const double rad = 45.0 * 3.14159265358979323846 / 180.0;
    const double c = std::cos(rad);
    const double s = std::sin(rad);
    const double tlXBefore = (rBefore.x() + rBefore.width() * 0.5) + (-rBefore.width() * 0.5) * c - (-rBefore.height() * 0.5) * s;
    const double tlYBefore = (rBefore.y() + rBefore.height() * 0.5) + (-rBefore.width() * 0.5) * s + (-rBefore.height() * 0.5) * c;

    canvasItem->resizeTextBoxFromRightEdge(260);
    const QRect rAfter = canvasItem->textBoxRect();
    CHECK(rAfter.height() < rBefore.height());
    const double tlXAfter = (rAfter.x() + rAfter.width() * 0.5) + (-rAfter.width() * 0.5) * c - (-rAfter.height() * 0.5) * s;
    const double tlYAfter = (rAfter.y() + rAfter.height() * 0.5) + (-rAfter.width() * 0.5) * s + (-rAfter.height() * 0.5) * c;
    CHECK(std::hypot(tlXAfter - tlXBefore, tlYAfter - tlYBefore) <= 1.5);
    canvasItem->cancelTextBox();

    // B34: stripFileExtension ignores dots in parent directory names
    QVariant stripped;
    QMetaObject::invokeMethod(window, "stripFileExtension", Q_RETURN_ARG(QVariant, stripped),
                              Q_ARG(QVariant, QStringLiteral("/home/user/v1.0/foto")));
    CHECK(stripped.toString() == QStringLiteral("/home/user/v1.0/foto"));
    QMetaObject::invokeMethod(window, "stripFileExtension", Q_RETURN_ARG(QVariant, stripped),
                              Q_ARG(QVariant, QStringLiteral("C:\\dir.1\\foto.png")));
    CHECK(stripped.toString() == QStringLiteral("C:\\dir.1\\foto"));

    // B35: Hover pixel clamps/clears outside canvas & on showCanvas = false
    canvasItem->newDocument(100, 100);
    canvasItem->updateHoverPixel(50, 50);
    CHECK(canvasItem->hasHoverPixel());
    canvasItem->updateHoverPixel(-2, 50);
    CHECK(!canvasItem->hasHoverPixel());
    canvasItem->updateHoverPixel(10, 10);
    CHECK(canvasItem->hasHoverPixel());
    canvasItem->setShowCanvas(false);
    CHECK(!canvasItem->hasHoverPixel());
    canvasItem->setShowCanvas(true);

    // B35: SettingsModal reset is cancelable & values < 16 clamp to 16
    canvasItem->setDefaultCanvasWidth(1024);
    auto* settingsDialog = findVisual(window->contentItem(), QStringLiteral("settingsDialog"));
    CHECK(settingsDialog != nullptr);
    QMetaObject::invokeMethod(settingsDialog, "open");
    QCoreApplication::processEvents();
    auto* btnReset = findVisual(settingsDialog, QStringLiteral("btnResetSettings"));
    auto* btnCancel = findVisual(settingsDialog, QStringLiteral("btnCancelSettings"));
    auto* btnSave = findVisual(settingsDialog, QStringLiteral("btnSaveSettings"));
    auto* inputDefW = findVisual(settingsDialog, QStringLiteral("inputDefaultWidth"));
    CHECK(btnReset && btnCancel && btnSave && inputDefW);
    clickVisual(window, btnReset);
    CHECK(inputDefW->property("text").toString() == QStringLiteral("800"));
    clickVisual(window, btnCancel);
    CHECK(canvasItem->defaultCanvasWidth() == 1024);

    QMetaObject::invokeMethod(settingsDialog, "open");
    QCoreApplication::processEvents();
    inputDefW->setProperty("text", QStringLiteral("4"));
    clickVisual(window, btnSave);
    CHECK(canvasItem->defaultCanvasWidth() == 16);
    canvasItem->resetDefaultSettings();

    // B35: ExportDialogModal lockRatio re-toggle & unsupported format disables button
    auto* exportDialog = findVisual(window->contentItem(), QStringLiteral("exportDialog"));
    CHECK(exportDialog != nullptr);
    canvasItem->newDocument(200, 100);
    QMetaObject::invokeMethod(exportDialog, "open");
    QCoreApplication::processEvents();
    exportDialog->setProperty("webpSupported", false);
    exportDialog->setProperty("formatIndex", 2);
    QCoreApplication::processEvents();
    auto* btnConfirmExport = findVisual(exportDialog, QStringLiteral("btnConfirmExport"));
    auto* lblUnsupported = findVisual(exportDialog, QStringLiteral("lblExportUnsupportedFormat"));
    CHECK(btnConfirmExport != nullptr && !btnConfirmExport->isEnabled());
    CHECK(lblUnsupported != nullptr && lblUnsupported->isVisible());
    QMetaObject::invokeMethod(exportDialog, "close");
    QCoreApplication::processEvents();

    // B39: Corrupt .ini falls back to defaults (not clamped 16/0), sticker resets flip/opacity
    QTemporaryDir tmpIni;
    CHECK(tmpIni.isValid());
    const QString iniPath = tmpIni.filePath(QStringLiteral("corrupt.ini"));
    {
        QSettings s(iniPath, QSettings::IniFormat);
        s.setValue(QStringLiteral("canvas/defaultWidth"), QStringLiteral("abc"));
        s.setValue(QStringLiteral("canvas/defaultHeight"), QStringLiteral("notanumber"));
        s.setValue(QStringLiteral("autosave/intervalSec"), QStringLiteral("invalid"));
        s.sync();
    }
    GoldenCanvasItem::setSettingsFileOverride(iniPath);
    GoldenCanvasItem readerItem;
    CHECK(readerItem.defaultCanvasWidth() == 800);
    CHECK(readerItem.defaultCanvasHeight() == 600);
    CHECK(readerItem.autoSaveIntervalSec() == 60);
    GoldenCanvasItem::setSettingsFileOverride(QString());

    // Sticker cancel resets flipH/flipV/opacity
    const QString customStPath = tmpIni.filePath(QStringLiteral("custom_st.png"));
    {
        QImage sImg(24, 24, QImage::Format_RGBA8888);
        sImg.fill(QColor(200, 50, 120, 255));
        CHECK(sImg.save(customStPath, "PNG"));
    }
    CHECK(canvasItem->addCustomSticker(customStPath));
    canvasItem->setStickerFlipH(true);
    canvasItem->setStickerFlipV(true);
    canvasItem->setStickerOpacity(45);
    canvasItem->cancelActiveSticker();
    CHECK(!canvasItem->stickerFlipH());
    CHECK(!canvasItem->stickerFlipV());
    CHECK(canvasItem->stickerOpacity() == 100);
}

} // namespace

int main(int argc, char** argv) {
    QTemporaryDir envTmp;
    qputenv("GOLDEN_EPHEMERAL_SETTINGS", "1");
    if (envTmp.isValid()) {
        GoldenCanvasItem::setRecoveryDirOverride(envTmp.filePath(QStringLiteral("rec")));
    }

    QApplication app(argc, argv);
    g_prevHandler = qInstallMessageHandler(captureWarnings);

    testCoreB16B20B24B25B26B38();
    testOraB23B37();

    setupGoldenPaintApplication(app);
    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    QCoreApplication::processEvents();

    auto* canvasItem = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(canvasItem != nullptr);

    testB16TabletGuards(window, canvasItem);
    testB17CurvesAndLineDrag(canvasItem);
    testB18B19B28B29B30B31(canvasItem);
    testB21B22B33B34B35B39(window, canvasItem);

    GoldenCanvasItem::setRecoveryDirOverride(QString());
    qInstallMessageHandler(g_prevHandler);

    if (!g_warnings.isEmpty()) {
        for (const QString& w : g_warnings) {
            std::cerr << "QML/Qt warning: " << w.toStdString() << "\n";
        }
        CHECK(g_warnings.isEmpty());
    }

    std::cout << "test_phase7b_fidelity_ux PASSED\n";
    return 0;
}
