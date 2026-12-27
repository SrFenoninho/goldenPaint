// Automated tests for Golden Paint's Krita Engine

#include "krita_engine/krita_brush_engine.h"
#include "krita_engine/krita_document.h"
#include "krita_engine/krita_filters.h"
#include "krita_engine/krita_ora_io.h"
#include "krita_engine/krita_shapes.h"
#include "krita_engine/krita_stickers.h"

#include <QTemporaryDir>
#include <QtTest>

using namespace krita_engine;

class TestKritaEngine : public QObject {
    Q_OBJECT
private slots:
    void testLayersBlendAndHistory() {
        KritaDocument doc;
        doc.reset(64, 64, false);
        QCOMPARE(doc.layerCount(), 1);
        int idx = doc.addLayer("Red");
        QCOMPARE(idx, 1);
        doc.layerAt(1)->image.fill(QColor(255, 0, 0, 255));
        doc.setLayerBlendMode(1, BlendMode::Multiply);
        QImage comp = doc.composite();
        QCOMPARE(comp.pixelColor(10, 10), QColor(255, 0, 0, 255));

        doc.setLayerOpacity(1, 0.5);
        QImage compHalf = doc.composite();
        QVERIFY(compHalf.pixelColor(10, 10).green() > 100);

        QVERIFY(doc.mergeDown(1));
        QCOMPARE(doc.layerCount(), 1);

        QVERIFY(doc.canUndo());
        doc.undo();
        QCOMPARE(doc.layerCount(), 2);
    }

    void testBrushesAndFloodFill() {
        QImage img(100, 100, QImage::Format_RGBA8888);
        img.fill(Qt::white);

        KritaBrushEngine eng;
        BrushSettings s;
        s.color = QColor(0x10, 0x40, 0xCC);
        s.thickness = 12;
        s.preset = BrushPreset::Marker;
        eng.beginStroke(img, QPointF(20, 20), 1.0, s);
        eng.strokeTo(img, QPointF(80, 20), 1.0, s);
        eng.endStroke();
        QVERIFY(img.pixelColor(50, 20) != QColor(Qt::white));

        // Oil color-smudge
        s.preset = BrushPreset::OilBrush;
        s.color = QColor(255, 0, 0);
        eng.beginStroke(img, QPointF(20, 50), 1.0, s);
        eng.strokeTo(img, QPointF(80, 50), 1.0, s);
        eng.endStroke();
        QVERIFY(img.pixelColor(50, 50) != QColor(Qt::white));

        // Krita Scanline Flood Fill
        QRect dirty = KritaBrushEngine::floodFill(img, QPoint(5, 95), QColor(0, 200, 0), 1.0, 10, true);
        QVERIFY(!dirty.isEmpty());
        QCOMPARE(img.pixelColor(5, 95), QColor(0, 200, 0));

        // Aseprite-grade exact integer Pixel Pen accuracy (floor, not round; edge clamp; no double-blend)
        QImage pixImg(32, 32, QImage::Format_RGBA8888);
        pixImg.fill(Qt::transparent);
        s.preset = BrushPreset::PixelPen;
        s.thickness = 1;
        s.opacity = 1.0;
        s.color = QColor(255, 0, 0);
        eng.beginStroke(pixImg, QPointF(10.9, 10.8), 1.0, s);
        eng.endStroke();
        QCOMPARE(pixImg.pixelColor(10, 10), QColor(255, 0, 0, 255));
        QCOMPARE(pixImg.pixelColor(11, 11).alpha(), 0);

        // Edge stamp at (0.2, 0.2) with thickness 5 must clip cleanly at x=0..2 (never shift right to x=3..4!)
        pixImg.fill(Qt::transparent);
        s.thickness = 5;
        eng.beginStroke(pixImg, QPointF(0.2, 0.2), 1.0, s);
        eng.endStroke();
        QCOMPARE(pixImg.pixelColor(0, 0).alpha(), 255);
        QCOMPARE(pixImg.pixelColor(2, 2).alpha(), 255);
        QCOMPARE(pixImg.pixelColor(3, 0).alpha(), 0);

        // Bresenham diagonal stroke at 50% opacity must NOT double-darken pixels!
        pixImg.fill(Qt::transparent);
        s.thickness = 1;
        s.opacity = 0.5;
        eng.beginStroke(pixImg, QPointF(2.1, 2.1), 1.0, s);
        eng.strokeTo(pixImg, QPointF(8.9, 8.9), 1.0, s);
        eng.endStroke();
        for (int i = 2; i <= 8; ++i) {
            int a = pixImg.pixelColor(i, i).alpha();
            QVERIFY2(a >= 125 && a <= 130, qPrintable(QStringLiteral("Pixel (%1,%1) alpha=%2").arg(i).arg(a)));
        }

        // Premultiplied Gaussian Blur on transparent layer must NOT create dark black halos!
        QImage yellowLayer(32, 32, QImage::Format_RGBA8888);
        yellowLayer.fill(Qt::transparent);
        for (int y = 12; y <= 19; ++y)
            for (int x = 12; x <= 19; ++x)
                yellowLayer.setPixelColor(x, y, QColor(255, 255, 0, 255));
        QImage blurY = applyKritaGaussianBlur(yellowLayer, 2.0);
        QColor edge = blurY.pixelColor(11, 15);
        QVERIFY(edge.alpha() > 10 && edge.alpha() < 245);
        QVERIFY2(edge.red() >= 245 && edge.green() >= 245 && edge.blue() <= 10,
                 qPrintable(QStringLiteral("Dark halo detected: rgba(%1,%2,%3,%4)")
                     .arg(edge.red()).arg(edge.green()).arg(edge.blue()).arg(edge.alpha())));
    }

    void testShapesAndFilters() {
        QImage img(128, 128, QImage::Format_RGBA8888);
        img.fill(Qt::white);
        QPainter p(&img);
        Shape2DStyle st;
        st.hasFill = true;
        st.fillColor = QColor(0xFF, 0x80, 0x20);
        st.hasStroke = true;
        st.strokeColor = QColor(0x11, 0x22, 0x33);
        st.strokeWidth = 4;
        paintShape2D(p, Shape2DKind::Star5, QRectF(16, 16, 96, 96), st);
        p.end();
        QCOMPARE(img.pixelColor(64, 64), QColor(0xFF, 0x80, 0x20));

        QImage blurred = applyKritaGaussianBlur(img, 2.5);
        QCOMPARE(blurred.size(), img.size());
        QImage sharp = applyKritaUnsharpMask(img, 1.5, 1.4);
        QCOMPARE(sharp.size(), img.size());
        QImage sepia = applyPaint3DEffect(img, 15, 1.0, 45.0, 0.5);
        QCOMPARE(sepia.size(), img.size());
    }

    void testOpenRasterRoundtrip() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QString oraPath = dir.filePath("test_project.ora");

        KritaDocument doc;
        doc.reset(96, 72, true);
        doc.layerAt(0)->image.fill(QColor(255, 255, 255, 255));
        int l1 = doc.addLayer("OverlayLayer");
        doc.layerAt(l1)->image.fill(QColor(40, 120, 220, 180));
        doc.setLayerOpacity(l1, 0.75);
        doc.setLayerBlendMode(l1, BlendMode::Multiply);

        QString err;
        QVERIFY2(KritaOraIO::saveOra(doc, oraPath, &err), qPrintable(err));

        KritaDocument loaded;
        QVERIFY2(KritaOraIO::loadOra(loaded, oraPath, &err), qPrintable(err));
        QCOMPARE(loaded.width(), 96);
        QCOMPARE(loaded.height(), 72);
        QCOMPARE(loaded.layerCount(), 2);
        QCOMPARE(loaded.layerAt(1)->name, QStringLiteral("OverlayLayer"));
        QCOMPARE(loaded.layerAt(1)->blendMode, BlendMode::Multiply);
        QVERIFY(std::fabs(loaded.layerAt(1)->opacity - 0.75) < 0.01);
    }

    void testStickerLibrary() {
        auto& lib = KritaStickerLibrary::instance();
        QVERIFY(lib.itemsForCategory(StickerCategory::Sticker).size() >= 10);
        QCOMPARE(lib.itemsForCategory(StickerCategory::Texture).size(), 8);
    }
};

QTEST_MAIN(TestKritaEngine)
#include "test_krita_engine.moc"
