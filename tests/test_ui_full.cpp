// Golden Paint - Mega Full-Stack UI + Engine Verification Suite
// Tests: Zero "Krita" strings in GUI, 100% PT/EN i18n, Zoom Sync & Bounds,
// Layout Non-Clipping & Non-Overlap at 1280x800 and 1000x620,
// Keybinds, Brushes, Fill, Magic Select, Shapes, Stickers, Text, Effects, Layers, Crop, ORA I/O.

#include "ui/paint3d_mainwindow.h"
#include "krita_engine/krita_ora_io.h"
#include "krita_engine/krita_stickers.h"

#include <QAbstractButton>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QFile>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QSlider>
#include <QSpinBox>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>
#include <QTextEdit>
#include <QToolButton>

#include <cmath>

using namespace ui;
using namespace krita_engine;

class TestUiFull : public QObject {
    Q_OBJECT

private:
    static QStringList findAnyKritaUiStrings(Paint3DMainWindow& win)
    {
        QStringList hits;
        auto checkText = [&](const QString& where, const QString& txt) {
            if (txt.contains(QStringLiteral("krita"), Qt::CaseInsensitive))
                hits << QStringLiteral("%1: '%2'").arg(where, txt);
        };
        checkText(QStringLiteral("windowTitle"), win.windowTitle());
        for (auto* w : win.findChildren<QLabel*>()) {
            checkText(QStringLiteral("QLabel"), w->text());
            checkText(QStringLiteral("QLabel.tooltip"), w->toolTip());
        }
        for (auto* w : win.findChildren<QAbstractButton*>()) {
            checkText(QStringLiteral("QAbstractButton"), w->text());
            checkText(QStringLiteral("QAbstractButton.tooltip"), w->toolTip());
        }
        for (auto* cb : win.findChildren<QComboBox*>()) {
            for (int i = 0; i < cb->count(); ++i)
                checkText(QStringLiteral("QComboBox"), cb->itemText(i));
        }
        return hits;
    }

private slots:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
    }

    void testLightModeDefaultAndNoBackgroundLayer()
    {
        Paint3DMainWindow win;
        win.show();
        QApplication::processEvents();

        // White (Light) mode in English MUST be default!
        QVERIFY(!win.isDarkMode());
        QVERIFY(!win.isPortuguese());

        // Top bar must NOT contain PT/EN or Theme buttons (moved exclusively to Menu -> Settings)
        auto* topBar = win.findChild<QWidget*>(QStringLiteral("topBar"));
        QVERIFY(topBar != nullptr);
        for (auto* b : topBar->findChildren<QToolButton*>()) {
            QVERIFY(b->text() != QStringLiteral("PT"));
            QVERIFY(b->text() != QStringLiteral("EN"));
            QVERIFY(b->text() != QStringLiteral("Theme"));
            QVERIFY(b->text() != QStringLiteral("Tema"));
        }

        // No "Background" layer — starts with standard Layer 1
        QCOMPARE(win.document()->layerCount(), 1);
        QCOMPARE(win.document()->layerAt(0)->name, QStringLiteral("Layer 1"));
        QVERIFY(!win.document()->layerAt(0)->name.contains(QStringLiteral("Background"), Qt::CaseInsensitive));
        // Layer 1 starts transparent so toggling Transparent Canvas works immediately
        QCOMPARE(win.document()->layerAt(0)->image.pixelColor(10, 10).alpha(), 0);
        // Opaque canvas still composites white paper behind transparent Layer 1
        QCOMPARE(win.document()->composite().pixelColor(10, 10), QColor(255, 255, 255, 255));
        win.document()->setTransparentCanvas(true);
        QCOMPARE(win.document()->composite().pixelColor(10, 10).alpha(), 0);
    }

    void testSubBarAndMenuIconsPresent()
    {
        Paint3DMainWindow win;
        win.show();
        QApplication::processEvents();

        auto* subBar = win.findChild<QWidget*>(QStringLiteral("subBar"));
        QVERIFY(subBar != nullptr);
        int subToolBtns = 0;
        for (auto* b : subBar->findChildren<QToolButton*>()) {
            QVERIFY2(!b->icon().isNull(), qPrintable(QStringLiteral("SubBar button '%1' missing icon").arg(b->text())));
            ++subToolBtns;
        }
        QCOMPARE(subToolBtns, 4);

        win.openMenuOverlay();
        QApplication::processEvents();
        auto* menu = win.findChild<Paint3DMenuOverlay*>();
        QVERIFY(menu != nullptr);
        int navIcons = 0;
        for (auto* b : menu->findChildren<QPushButton*>()) {
            if (b->property("menuNav").toBool()) {
                QVERIFY2(!b->icon().isNull(), qPrintable(QStringLiteral("Menu nav '%1' missing icon").arg(b->text())));
                ++navIcons;
            }
        }
        QCOMPARE(navIcons, 8);
        win.closeMenuOverlay();
    }

    void testEmbeddedIconsLoaded()
    {
        QVERIFY(QFile::exists(QStringLiteral(":/GoldenPaint.png")));
        QVERIFY(QFile::exists(QStringLiteral(":/icons/brancos/formas-2d.svg")));
        QVERIFY(QFile::exists(QStringLiteral(":/icons/brancos/autocolagem.svg")));
        QVERIFY(QFile::exists(QStringLiteral(":/icons/brancos/texto.svg")));
        QVERIFY(QFile::exists(QStringLiteral(":/icons/brancos/efeitos.svg")));
        QVERIFY(QFile::exists(QStringLiteral(":/icons/coloridos/tinteiro.svg")));
        QVERIFY(QFile::exists(QStringLiteral(":/icons/coloridos/balde-tinta.svg")));
    }

    void testZeroKritaStringsInUi()
    {
        Paint3DMainWindow win;
        win.show();
        QApplication::processEvents();

        for (bool pt : {true, false}) {
            win.setPortuguese(pt);
            for (int tab = 0; tab < 7; ++tab) {
                win.selectTopTab(tab);
                QApplication::processEvents();
                QStringList hits = findAnyKritaUiStrings(win);
                QVERIFY2(hits.isEmpty(), qPrintable(QStringLiteral("Found Krita in UI (pt=%1, tab=%2): %3")
                    .arg(pt).arg(tab).arg(hits.join(QStringLiteral("; ")))));
            }
            win.openMenuOverlay();
            QApplication::processEvents();
            QStringList menuHits = findAnyKritaUiStrings(win);
            QVERIFY2(menuHits.isEmpty(), qPrintable(menuHits.join(QStringLiteral("; "))));
            win.closeMenuOverlay();
        }
    }

    void testBilingualSwitchingPtEn()
    {
        Paint3DMainWindow win;
        win.show();
        QApplication::processEvents();

        auto findButtonText = [&](const QString& text) -> bool {
            for (auto* b : win.findChildren<QAbstractButton*>())
                if (b->text() == text) return true;
            return false;
        };
        auto findLabelText = [&](const QString& text) -> bool {
            for (auto* l : win.findChildren<QLabel*>())
                if (l->text() == text) return true;
            return false;
        };

        // Switch to PT
        win.setPortuguese(true);
        QApplication::processEvents();
        QVERIFY(findButtonText(QStringLiteral("Pincéis")));
        QVERIFY(findButtonText(QStringLiteral("Formas 2D")));
        QVERIFY(findButtonText(QStringLiteral("Camadas")));
        QVERIFY(findButtonText(QStringLiteral("Autocolantes")));
        QVERIFY(findButtonText(QStringLiteral("Texto")));
        QVERIFY(findButtonText(QStringLiteral("Efeitos")));
        QVERIFY(findButtonText(QStringLiteral("Tela")));
        QVERIFY(findButtonText(QStringLiteral("Anular")));
        QVERIFY(findButtonText(QStringLiteral("Refazer")));
        QVERIFY(findButtonText(QStringLiteral("Selecionar")));
        QVERIFY(findButtonText(QStringLiteral("Seleção mágica")));
        QVERIFY(findLabelText(QStringLiteral("Espessura")));
        QVERIFY(findLabelText(QStringLiteral("Opacidade")));
        QVERIFY(findLabelText(QStringLiteral("Camadas")));
        QVERIFY(findLabelText(QStringLiteral("Roda de luzes")));
        QVERIFY(findLabelText(QStringLiteral("Mostrar tela")));
        QVERIFY(win.windowTitle().contains(QStringLiteral("Sem título")));

        // Switch to EN
        win.setPortuguese(false);
        QApplication::processEvents();
        QVERIFY(findButtonText(QStringLiteral("Brushes")));
        QVERIFY(findButtonText(QStringLiteral("2D shapes")));
        QVERIFY(findButtonText(QStringLiteral("Layers")));
        QVERIFY(findButtonText(QStringLiteral("Stickers")));
        QVERIFY(findButtonText(QStringLiteral("Text")));
        QVERIFY(findButtonText(QStringLiteral("Effects")));
        QVERIFY(findButtonText(QStringLiteral("Canvas")));
        QVERIFY(findButtonText(QStringLiteral("Undo")));
        QVERIFY(findButtonText(QStringLiteral("Redo")));
        QVERIFY(findButtonText(QStringLiteral("Select")));
        QVERIFY(findButtonText(QStringLiteral("Magic select")));
        QVERIFY(findLabelText(QStringLiteral("Thickness")));
        QVERIFY(findLabelText(QStringLiteral("Opacity")));
        QVERIFY(findLabelText(QStringLiteral("Layers")));
        QVERIFY(findLabelText(QStringLiteral("Light wheel")));
        QVERIFY(findLabelText(QStringLiteral("Show canvas")));
        QVERIFY(win.windowTitle().contains(QStringLiteral("Untitled")));

        // Verify language switching via Menu -> Settings buttons works cleanly
        win.openMenuOverlay();
        QApplication::processEvents();
        QPushButton* ptBtn = nullptr;
        for (auto* b : win.findChildren<QPushButton*>()) {
            if (b->text() == QStringLiteral("Português (PT)")) { ptBtn = b; break; }
        }
        QVERIFY(ptBtn != nullptr);
        ptBtn->click();
        QApplication::processEvents();
        QVERIFY(win.isPortuguese());
        QVERIFY(findButtonText(QStringLiteral("Camadas")));
        win.closeMenuOverlay();
    }

    void testZoomSyncAndBounds()
    {
        Paint3DMainWindow win;
        win.show();
        QApplication::processEvents();

        auto* subBar = win.findChild<QWidget*>(QStringLiteral("subBar"));
        QVERIFY(subBar != nullptr);
        auto* zoomSlider = subBar->findChild<QSlider*>();
        QVERIFY(zoomSlider != nullptr);
        QPushButton* zoomPctBtn = nullptr;
        for (auto* b : subBar->findChildren<QPushButton*>()) {
            if (b->text().endsWith('%')) { zoomPctBtn = b; break; }
        }
        QVERIFY(zoomPctBtn != nullptr);

        // Dynamic zoom bounds: minZoom() down to <= 5%, maxZoom() lets 1 single pixel fill ~90% of viewport!
        const qreal minZ = win.canvas()->minZoom();
        const qreal maxZ = win.canvas()->maxZoom();
        QVERIFY(minZ <= 0.05 + 1e-6);
        QVERIFY2(maxZ >= 300.0, qPrintable(QStringLiteral("maxZoom too small for 1-pixel view: %1").arg(maxZ)));

        // Clamp lower bound
        win.canvas()->setZoom(0.0001);
        QApplication::processEvents();
        QVERIFY(std::fabs(win.canvas()->zoom() - minZ) < 1e-6);
        QCOMPARE(zoomPctBtn->text(), QStringLiteral("%1%").arg(int(std::lround(minZ * 100.0))));
        QCOMPARE(zoomSlider->value(), zoomSlider->minimum());

        // Clamp upper bound (dynamic 1-pixel maxZoom — canvas must NEVER exceed slider max!)
        win.canvas()->setZoom(99999.0);
        QApplication::processEvents();
        QVERIFY(std::fabs(win.canvas()->zoom() - maxZ) < 1e-6);
        QCOMPARE(zoomPctBtn->text(), QStringLiteral("%1%").arg(int(std::lround(maxZ * 100.0))));
        QCOMPARE(zoomSlider->value(), zoomSlider->maximum());

        // Slider drives canvas accurately across full dynamic range
        zoomSlider->setValue(zoomSlider->minimum());
        QApplication::processEvents();
        QVERIFY(std::fabs(win.canvas()->zoom() - minZ) < 1e-4);

        zoomSlider->setValue(zoomSlider->maximum());
        QApplication::processEvents();
        QVERIFY(std::fabs(win.canvas()->zoom() - maxZ) < 0.05);

        // Exact 100% check
        win.canvas()->setZoom(1.0);
        QApplication::processEvents();
        QCOMPARE(zoomPctBtn->text(), QStringLiteral("100%"));
        QVERIFY(zoomSlider->value() > 150 && zoomSlider->value() < 550);

        // Wheel zoom respects exact same dynamic bounds
        win.canvas()->zoomAtWidgetPos(50000.0, QPointF(200, 200));
        QApplication::processEvents();
        QVERIFY(std::fabs(win.canvas()->zoom() - maxZ) < 1e-6);
        QCOMPARE(zoomSlider->value(), zoomSlider->maximum());

        // Keyboard shortcuts: Ctrl++, Ctrl+-, Ctrl+0, 1..6
        win.canvas()->setZoom(1.0);
        QApplication::processEvents();
        QTest::keyClick(&win, Qt::Key_Plus, Qt::ControlModifier);
        QApplication::processEvents();
        QVERIFY(win.canvas()->zoom() > 1.20 && win.canvas()->zoom() < 1.30);
        QCOMPARE(zoomPctBtn->text(), QStringLiteral("125%"));

        QTest::keyClick(&win, Qt::Key_Minus, Qt::ControlModifier);
        QApplication::processEvents();
        QVERIFY(std::fabs(win.canvas()->zoom() - 1.0) < 0.02);
        QCOMPARE(zoomPctBtn->text(), QStringLiteral("100%"));

        QTest::keyClick(&win, Qt::Key_6);
        QApplication::processEvents();
        QCOMPARE(zoomPctBtn->text(), QStringLiteral("1600%"));

        QTest::keyClick(&win, Qt::Key_1);
        QApplication::processEvents();
        QCOMPARE(zoomPctBtn->text(), QStringLiteral("100%"));

        QTest::keyClick(&win, Qt::Key_0, Qt::ControlModifier);
        QApplication::processEvents();
        QVERIFY(win.canvas()->zoom() >= minZ && win.canvas()->zoom() <= 1.0);
    }

    void testLayoutZeroClippingAndNoOverlap()
    {
        Paint3DMainWindow win;
        win.show();
        QApplication::processEvents();

        auto* topBar = win.findChild<QWidget*>(QStringLiteral("topBar"));
        auto* subBar = win.findChild<QWidget*>(QStringLiteral("subBar"));
        auto* rightPanel = win.findChild<QWidget*>(QStringLiteral("rightPanel"));
        QVERIFY(topBar && subBar && rightPanel);

        for (const QSize& sz : {QSize(1280, 800), QSize(1000, 620)}) {
            win.resize(sz);
            for (bool pt : {true, false}) {
                win.setPortuguese(pt);
                QApplication::processEvents();

                // Check TopBar buttons do not overlap horizontally & stay inside topBar
                QVector<QRect> topRects;
                for (auto* b : topBar->findChildren<QToolButton*>()) {
                    if (!b->isVisible()) continue;
                    QRect r = b->geometry();
                    QVERIFY2(r.right() <= topBar->width(),
                        qPrintable(QStringLiteral("TopBar button '%1' overflows right (%2 > %3) at %4x%5")
                            .arg(b->text()).arg(r.right()).arg(topBar->width()).arg(sz.width()).arg(sz.height())));
                    for (const QRect& prev : topRects) {
                        QVERIFY2(!r.intersects(prev),
                            qPrintable(QStringLiteral("TopBar overlap on '%1' at %2x%3")
                                .arg(b->text()).arg(sz.width()).arg(sz.height())));
                    }
                    topRects.push_back(r);
                }

                // Check SubBar widgets do not overlap horizontally & stay inside subBar
                QVector<QRect> subRects;
                for (auto* child : subBar->findChildren<QWidget*>(QString(), Qt::FindDirectChildrenOnly)) {
                    if (!child->isVisible()) continue;
                    QRect r = child->geometry();
                    QVERIFY2(r.right() <= subBar->width(),
                        qPrintable(QStringLiteral("SubBar child overflows right (%1 > %2)")
                            .arg(r.right()).arg(subBar->width())));
                    for (const QRect& prev : subRects) {
                        QVERIFY2(!r.intersects(prev), "SubBar child overlap detected");
                    }
                    subRects.push_back(r);
                }

                // Check all 7 tabs in Right Panel have zero horizontal overflow
                for (int tab = 0; tab < 7; ++tab) {
                    win.selectTopTab(tab);
                    QApplication::processEvents();
                    for (auto* w : rightPanel->findChildren<QWidget*>()) {
                        if (!w->isVisible() || w->width() <= 0) continue;
                        QPoint topRight = w->mapTo(rightPanel, QPoint(w->width() - 1, 0));
                        QVERIFY2(topRight.x() <= rightPanel->width(),
                            qPrintable(QStringLiteral("RightPanel widget '%1' (%2) clips at x=%3 > %4 (tab=%5, pt=%6)")
                                .arg(w->metaObject()->className(), w->objectName())
                                .arg(topRight.x()).arg(rightPanel->width()).arg(tab).arg(pt)));
                    }
                }
            }
        }
    }

    void testEndToEndToolsAndWorkflows()
    {
        Paint3DMainWindow win;
        win.resize(1280, 800);
        win.show();
        QApplication::processEvents();

        auto* doc = win.document();
        auto* canvas = win.canvas();
        canvas->setZoom(1.0);
        QApplication::processEvents();

        // 1. Brush stroke + Undo/Redo
        const QImage beforeStroke = doc->composite();
        canvas->setActiveColor(QColor(0xEC, 0x1C, 0x24));
        canvas->brushSettings().preset = BrushPreset::Marker;
        canvas->brushSettings().thickness = 16;
        QPoint cPos(canvas->width() / 2, canvas->height() / 2);
        QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, cPos - QPoint(30, 0));
        QTest::mouseMove(canvas, cPos + QPoint(30, 0));
        QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, cPos + QPoint(30, 0));
        QApplication::processEvents();
        QVERIFY(doc->composite() != beforeStroke);
        QVERIFY(doc->canUndo());

        QTest::keyClick(&win, Qt::Key_Z, Qt::ControlModifier);
        QApplication::processEvents();
        QCOMPARE(doc->composite(), beforeStroke);

        QTest::keyClick(&win, Qt::Key_Y, Qt::ControlModifier);
        QApplication::processEvents();
        QVERIFY(doc->composite() != beforeStroke);

        // 2. Fill bucket activates Tolerance/Contiguous UI & fills
        QTest::keyClick(&win, Qt::Key_G);
        QApplication::processEvents();
        QCOMPARE(canvas->brushSettings().preset, BrushPreset::FillBucket);
        bool foundTol = false;
        for (auto* l : win.findChildren<QLabel*>()) {
            if (l->isVisible() && (l->text() == QStringLiteral("Tolerance") || l->text() == QStringLiteral("Tolerância")))
                foundTol = true;
        }
        QVERIFY(foundTol);

        // 3. Magic Select clicks red stroke & creates active selection
        canvas->setToolMode(CanvasToolMode::MagicSelect);
        QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, cPos);
        QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, cPos);
        QApplication::processEvents();
        QVERIFY(canvas->hasSelection());
        QVERIFY(canvas->selectionRect().width() >= 20);
        canvas->clearSelection();

        // 4. 2D Shape creation & commit
        win.selectTopTab(1);
        canvas->setShapeKind(Shape2DKind::Star5);
        canvas->shapeStyle().hasFill = true;
        canvas->shapeStyle().fillColor = QColor(0x00, 0xA8, 0xF3);
        const QImage beforeShape = doc->composite();
        QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, cPos - QPoint(80, 80));
        QTest::mouseMove(canvas, cPos + QPoint(80, 80));
        QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, cPos + QPoint(80, 80));
        QApplication::processEvents();
        QVERIFY(canvas->hasActiveShape());
        canvas->rotateActiveShape(45.0);
        canvas->commitActiveShape();
        QVERIFY(!canvas->hasActiveShape());
        QVERIFY(doc->composite() != beforeShape);

        // 5. Sticker placement & stamp
        auto stickers = KritaStickerLibrary::instance().itemsForCategory(StickerCategory::Sticker);
        QVERIFY(!stickers.isEmpty());
        const QImage beforeSticker = doc->composite();
        canvas->startStickerPlacement(stickers.first().image);
        QVERIFY(canvas->hasActiveSticker());
        canvas->stampActiveSticker(false);
        QVERIFY(!canvas->hasActiveSticker());
        QVERIFY(doc->composite() != beforeSticker);

        // 6. Effects preview + Gaussian Blur + Sharpen
        win.selectTopTab(5);
        const QImage beforeEffect = doc->composite();
        canvas->setEffectPreview(2, 0.8, 45.0, 0.5);
        canvas->applyEffectPreview();
        QVERIFY(doc->composite() != beforeEffect);
        const QImage beforeBlur = doc->composite();
        canvas->applyBlurOrSharpen(false, 2.0);
        QVERIFY(doc->composite() != beforeBlur);

        // 7. Layers panel add, Delete key removes layer, blend mode, opacity, ORA roundtrip
        win.selectTopTab(2);
        int layersBefore = doc->layerCount();
        int tempIdx = doc->addLayer(QStringLiteral("To Delete"));
        QCOMPARE(doc->layerCount(), layersBefore + 1);
        QCOMPARE(doc->activeLayerIndex(), tempIdx);
        auto* layersList = win.findChild<QListWidget*>();
        QVERIFY(layersList != nullptr);
        layersList->setFocus();
        QApplication::processEvents();
        QTest::keyClick(layersList, Qt::Key_Delete);
        QApplication::processEvents();
        QCOMPARE(doc->layerCount(), layersBefore);

        int newIdx = doc->addLayer(QStringLiteral("Overlay Test"));
        QCOMPARE(doc->layerCount(), layersBefore + 1);
        doc->setLayerBlendMode(newIdx, BlendMode::Multiply);
        doc->setLayerOpacity(newIdx, 0.72);
        QApplication::processEvents();

        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        QString oraPath = tmp.filePath(QStringLiteral("verify_roundtrip.ora"));
        QString err;
        QVERIFY2(KritaOraIO::saveOra(*doc, oraPath, &err), qPrintable(err));

        KritaDocument reloaded;
        QVERIFY2(KritaOraIO::loadOra(reloaded, oraPath, &err), qPrintable(err));
        QCOMPARE(reloaded.layerCount(), doc->layerCount());
        QCOMPARE(reloaded.layerAt(newIdx)->blendMode, BlendMode::Multiply);
        QVERIFY(std::fabs(reloaded.layerAt(newIdx)->opacity - 0.72) < 0.02);

        // 8. Movable & resizable 2D Text Box + WYSIWYG commit
        win.selectTopTab(4);
        canvas->setZoom(1.0);
        QApplication::processEvents();
        QPoint textClick(canvas->width() / 2 - 40, canvas->height() / 2 - 20);
        QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, textClick);
        QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, textClick);
        QApplication::processEvents();
        QVERIFY(canvas->hasActiveTextBox());
        QRectF beforeMove = canvas->textBoxRect();
        canvas->setTextBoxRect(beforeMove.translated(40, 25).adjusted(0, 0, 60, 30));
        QRectF afterMove = canvas->textBoxRect();
        QVERIFY(afterMove.left() > beforeMove.left() + 30.0);
        QVERIFY(afterMove.width() > beforeMove.width() + 50.0);
        if (auto* te = canvas->findChild<QTextEdit*>()) {
            te->setPlainText(QStringLiteral("Golden"));
        }
        const QImage beforeText = doc->composite();
        canvas->commitTextBox();
        QVERIFY(!canvas->hasActiveTextBox());
        QVERIFY(doc->composite() != beforeText);

        // 9. Crop workflow
        canvas->setToolMode(CanvasToolMode::Crop);
        canvas->setCropRectSize(400, 300);
        canvas->applyCrop();
        QCOMPARE(doc->width(), 400);
        QCOMPARE(doc->height(), 300);
    }

    void testSmallCanvasAllTools()
    {
        Paint3DMainWindow win;
        win.resize(1280, 800);
        win.show();
        QApplication::processEvents();

        auto* doc = win.document();
        auto* canvas = win.canvas();

        for (int dim : {16, 32}) {
            doc->reset(dim, dim, false);
            QApplication::processEvents();

            // 1. fitToWindow must zoom IN on small canvases (not stay tiny at 100%!)
            QVERIFY2(canvas->zoom() >= 10.0,
                qPrintable(QStringLiteral("Small %1x%1 canvas fit zoom too small: %2").arg(dim).arg(canvas->zoom())));

            QPoint center(canvas->width() / 2, canvas->height() / 2);

            // 2. 2D Shape click-to-place AND drag must render visible pixels on small canvas!
            win.selectTopTab(1);
            canvas->setShapeKind(Shape2DKind::Circle);
            canvas->shapeStyle().hasStroke = true;
            canvas->shapeStyle().strokeColor = QColor(0xEC, 0x1C, 0x24);
            const QImage beforeClickShape = doc->composite();
            QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, center);
            QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, center);
            QApplication::processEvents();
            QVERIFY(canvas->hasActiveShape());
            canvas->commitActiveShape();
            QVERIFY2(doc->composite() != beforeClickShape,
                     qPrintable(QStringLiteral("Click-to-place 2D shape invisible on %1x%1 canvas").arg(dim)));

            // 3. 2D Shape drag (Star5)
            canvas->setShapeKind(Shape2DKind::Star5);
            canvas->shapeStyle().hasFill = true;
            canvas->shapeStyle().fillColor = QColor(0x00, 0x67, 0xB8);
            const QImage beforeDragShape = doc->composite();
            QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, center - QPoint(80, 80));
            QTest::mouseMove(canvas, center + QPoint(80, 80));
            QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, center + QPoint(80, 80));
            QApplication::processEvents();
            QVERIFY(canvas->hasActiveShape());
            canvas->commitActiveShape();
            QVERIFY2(doc->composite() != beforeDragShape,
                     qPrintable(QStringLiteral("Dragged 2D shape invisible on %1x%1 canvas").arg(dim)));

            // 4. 2D Curve (3-point curve) must stay inside small canvas and draw pixels!
            canvas->setShapeKind(Shape2DKind::Curve3);
            canvas->shapeStyle().strokeColor = QColor(0x0E, 0xD1, 0x45);
            const QImage beforeCurve = doc->composite();
            QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, center - QPoint(60, 0));
            QTest::mouseMove(canvas, center + QPoint(60, 0));
            QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, center + QPoint(60, 0));
            QApplication::processEvents();
            QVERIFY(canvas->hasActiveShape());
            canvas->commitActiveShape();
            QVERIFY2(doc->composite() != beforeCurve,
                     qPrintable(QStringLiteral("Curve3 invisible on %1x%1 canvas").arg(dim)));

            // 5. Sticker placement must NOT trigger std::clamp UB and must fit cleanly inside small canvas!
            auto stickers = KritaStickerLibrary::instance().itemsForCategory(StickerCategory::Sticker);
            QVERIFY(!stickers.isEmpty());
            const QImage beforeSticker = doc->composite();
            canvas->startStickerPlacement(stickers.first().image);
            QVERIFY(canvas->hasActiveSticker());
            canvas->stampActiveSticker(false);
            QVERIFY2(doc->composite() != beforeSticker,
                     qPrintable(QStringLiteral("Sticker invisible on %1x%1 canvas").arg(dim)));

            // 6. Single-pixel selection on small canvas
            canvas->setToolMode(CanvasToolMode::SelectRect);
            QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, center);
            QTest::mouseMove(canvas, center + QPoint(4, 4));
            QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, center + QPoint(4, 4));
            QApplication::processEvents();
            QVERIFY(canvas->hasSelection());
            QVERIFY(canvas->selectionRect().width() >= 1 && canvas->selectionRect().height() >= 1);
            canvas->clearSelection();

            // 7. Text 2D box fits inside small canvas + Escape cancels directly inside QTextEdit
            win.selectTopTab(4);
            QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, center);
            QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, center);
            QApplication::processEvents();
            QVERIFY(canvas->hasActiveTextBox());
            QVERIFY(canvas->textBoxRect().width() <= dim);
            QVERIFY(canvas->textBoxRect().height() <= dim);
            if (auto* te = canvas->findChild<QTextEdit*>()) {
                QTest::keyClick(te, Qt::Key_Escape);
                QApplication::processEvents();
            }
            QVERIFY(!canvas->hasActiveTextBox());
        }

        // 8. Crop Escape sync: pressing Escape exits Crop mode AND unchecks Crop button!
        doc->reset(200, 150, false);
        QApplication::processEvents();
        QToolButton* cropBtn = nullptr;
        for (auto* b : win.findChild<QWidget*>(QStringLiteral("subBar"))->findChildren<QToolButton*>()) {
            if (b->text() == QStringLiteral("Crop") || b->text() == QStringLiteral("Recortar")) { cropBtn = b; break; }
        }
        QVERIFY(cropBtn != nullptr);
        cropBtn->click();
        QApplication::processEvents();
        QVERIFY(cropBtn->isChecked());
        QCOMPARE(canvas->toolMode(), CanvasToolMode::Crop);
        QTest::keyClick(&win, Qt::Key_Escape);
        QApplication::processEvents();
        QVERIFY(!cropBtn->isChecked());
        QCOMPARE(canvas->toolMode(), CanvasToolMode::Brush);
    }
};

QTEST_MAIN(TestUiFull)
#include "test_ui_full.moc"
