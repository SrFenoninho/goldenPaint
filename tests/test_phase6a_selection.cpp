#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QStringList>
#include <QTemporaryDir>
#include <QtTest/QTest>
#include <cmath>
#include <iostream>

#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

namespace {

QStringList g_warnings;
QtMessageHandler g_prevHandler = nullptr;

void captureWarnings(QtMsgType type, const QMessageLogContext& ctx, const QString& msg) {
    if (type == QtWarningMsg || type == QtCriticalMsg || type == QtFatalMsg) {
        if (!msg.contains(QStringLiteral("This plugin does not support"))) {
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
    CHECK(item->isVisible());
    const QPoint pt = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5)).toPoint();
    QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, pt);
    QCoreApplication::processEvents();
}

void testResizePxPercentBidirectional(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(800, 600);
    window->setProperty("activeTab", 1);
    QCoreApplication::processEvents();

    auto* comboUnits = findVisual(window->contentItem(), QStringLiteral("comboResizeUnits"));
    auto* inputW = findVisual(window->contentItem(), QStringLiteral("inputCanvasWidth"));
    auto* inputH = findVisual(window->contentItem(), QStringLiteral("inputCanvasHeight"));
    auto* cbLock = findVisual(window->contentItem(), QStringLiteral("cbLockRatio"));
    auto* btnApply = findVisual(window->contentItem(), QStringLiteral("btnApplyCanvasResize"));
    CHECK(comboUnits && inputW && inputH && cbLock && btnApply);

    CHECK(comboUnits->property("currentIndex").toInt() == 0);
    CHECK(inputW->property("text").toString() == QStringLiteral("800"));
    CHECK(inputH->property("text").toString() == QStringLiteral("600"));

    comboUnits->setProperty("currentIndex", 1);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);
    CHECK(inputW->property("text").toString() == QStringLiteral("100"));
    CHECK(inputH->property("text").toString() == QStringLiteral("100"));

    comboUnits->setProperty("currentIndex", 0);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);
    CHECK(inputW->property("text").toString() == QStringLiteral("800"));
    CHECK(inputH->property("text").toString() == QStringLiteral("600"));

    cbLock->setProperty("checked", false);
    inputW->setProperty("text", QStringLiteral("503"));
    QMetaObject::invokeMethod(inputW, "updateCoupledHeight");
    QCoreApplication::processEvents();

    comboUnits->setProperty("currentIndex", 1);
    QCoreApplication::processEvents();
    CHECK(inputW->property("text").toString() == QStringLiteral("62.88"));
    CHECK(inputH->property("text").toString() == QStringLiteral("100"));

    comboUnits->setProperty("currentIndex", 0);
    QCoreApplication::processEvents();
    CHECK(inputW->property("text").toString() == QStringLiteral("503"));
    CHECK(inputH->property("text").toString() == QStringLiteral("600"));
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);

    comboUnits->setProperty("currentIndex", 1);
    QCoreApplication::processEvents();
    inputW->setProperty("text", QStringLiteral("50"));
    inputH->setProperty("text", QStringLiteral("75"));
    clickVisual(window, btnApply);
    CHECK(canvasItem->canvasWidth() == 400);
    CHECK(canvasItem->canvasHeight() == 450);
    CHECK(inputW->property("text").toString() == QStringLiteral("100"));
    CHECK(inputH->property("text").toString() == QStringLiteral("100"));

    cbLock->setProperty("checked", true);
    QCoreApplication::processEvents();
    inputW->setProperty("text", QStringLiteral("50"));
    QMetaObject::invokeMethod(inputW, "updateCoupledHeight");
    QCoreApplication::processEvents();
    CHECK(inputH->property("text").toString() == QStringLiteral("50"));
    clickVisual(window, btnApply);
    CHECK(canvasItem->canvasWidth() == 200);
    CHECK(canvasItem->canvasHeight() == 225);
    CHECK(inputW->property("text").toString() == QStringLiteral("100"));
    CHECK(inputH->property("text").toString() == QStringLiteral("100"));

    comboUnits->setProperty("currentIndex", 0);
    QCoreApplication::processEvents();
    CHECK(inputW->property("text").toString() == QStringLiteral("200"));
    CHECK(inputH->property("text").toString() == QStringLiteral("225"));

    canvasItem->undo();
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 400 && canvasItem->canvasHeight() == 450);
    CHECK(inputW->property("text").toString() == QStringLiteral("400"));
    CHECK(inputH->property("text").toString() == QStringLiteral("450"));

    cbLock->setProperty("checked", false);
}

void testPaint3DSubBarGeometry(QQuickWindow* window) {
    auto* topBar = findVisual(window->contentItem(), QStringLiteral("topBar"));
    auto* subBar = findVisual(window->contentItem(), QStringLiteral("contextSubBar"));
    auto* workspace = findVisual(window->contentItem(), QStringLiteral("workspace"));
    auto* btnPaste = findVisual(window->contentItem(), QStringLiteral("btnPasteTop"));
    auto* btnUndo = findVisual(window->contentItem(), QStringLiteral("btnUndo"));
    auto* btnHistory = findVisual(window->contentItem(), QStringLiteral("btnHistory"));
    auto* btnRedo = findVisual(window->contentItem(), QStringLiteral("btnRedo"));
    auto* btnSelect = findVisual(window->contentItem(), QStringLiteral("btnToolSelect"));
    auto* btnLasso = findVisual(window->contentItem(), QStringLiteral("btnToolLasso"));
    auto* btnCrop = findVisual(window->contentItem(), QStringLiteral("btnToolCrop"));
    auto* zoomControls = findVisual(window->contentItem(), QStringLiteral("zoomControls"));

    CHECK(topBar && subBar && workspace && btnPaste && btnUndo && btnHistory && btnRedo);
    CHECK(btnSelect && btnLasso && btnCrop && zoomControls);
    CHECK(subBar->isVisible() && zoomControls->isVisible());

    const auto sceneRect = [](QQuickItem* it) {
        return QRectF(it->mapToScene(QPointF(0, 0)), QSizeF(it->width(), it->height()));
    };

    const QRectF rTop = sceneRect(topBar);
    const QRectF rSub = sceneRect(subBar);
    const QRectF rWork = sceneRect(workspace);
    const QRectF rSelect = sceneRect(btnSelect);
    const QRectF rLasso = sceneRect(btnLasso);
    const QRectF rCrop = sceneRect(btnCrop);
    const QRectF rZoom = sceneRect(zoomControls);

    CHECK(sceneRect(btnPaste).right() <= sceneRect(btnUndo).left() + 1.0);
    CHECK(sceneRect(btnUndo).right() <= sceneRect(btnHistory).left() + 1.0);
    CHECK(sceneRect(btnHistory).right() <= sceneRect(btnRedo).left() + 1.0);

    CHECK(std::abs(rSub.top() - rTop.bottom()) <= 1.0);
    CHECK(std::abs(rSub.bottom() - rWork.top()) <= 1.0);
    CHECK(std::abs(rSub.width() - rWork.width()) <= 1.0);

    for (const QRectF& itemRect : {rSelect, rLasso, rCrop, rZoom}) {
        CHECK(itemRect.top() >= rSub.top() - 0.5);
        CHECK(itemRect.bottom() <= rSub.bottom() + 0.5);
        CHECK(itemRect.left() >= rSub.left() - 0.5);
        CHECK(itemRect.right() <= rSub.right() + 0.5);
    }
    CHECK(rSelect.right() <= rLasso.left() + 1.0);
    CHECK(rLasso.right() <= rCrop.left() + 1.0);
    CHECK(rCrop.right() <= rZoom.left() + 1.0);
}

void testCropPresetsAndLockedAspect(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(800, 600);
    QCoreApplication::processEvents();

    auto* btnCrop = findVisual(window->contentItem(), QStringLiteral("btnToolCrop"));
    clickVisual(window, btnCrop);
    CHECK(canvasItem->cropActive());
    CHECK(canvasItem->cropAspectPreset() == 0);
    CHECK(!canvasItem->cropLockAspect());

    canvasItem->setCropAspectPreset(2);
    QCoreApplication::processEvents();
    CHECK(canvasItem->cropLockAspect());
    CHECK(canvasItem->cropRect() == QRect(100, 0, 600, 600));

    canvasItem->setCropAspectPreset(5);
    QCoreApplication::processEvents();
    CHECK(canvasItem->cropLockAspect());
    CHECK(canvasItem->cropRect() == QRect(0, 75, 800, 450));

    canvasItem->setCropAspectPreset(3);
    QCoreApplication::processEvents();
    CHECK(canvasItem->cropRect() == QRect(0, 0, 800, 600));

    canvasItem->setCropAspectPreset(1);
    QCoreApplication::processEvents();
    CHECK(canvasItem->cropRect() == QRect(0, 0, 800, 600));

    canvasItem->setCropAspectPreset(2);
    QCoreApplication::processEvents();
    const QRect startSquare = canvasItem->cropRect();
    CHECK(startSquare == QRect(100, 0, 600, 600));
    canvasItem->resizeCropHandle(1, 1, 400, 220, startSquare);
    QCoreApplication::processEvents();
    const QRect afterDrag = canvasItem->cropRect();
    CHECK(afterDrag.width() == afterDrag.height());
    CHECK(afterDrag.width() < 600 && afterDrag.width() >= 200);
    CHECK(afterDrag.x() >= 0 && afterDrag.y() >= 0);
    CHECK(afterDrag.x() + afterDrag.width() <= 800 && afterDrag.y() + afterDrag.height() <= 600);

    canvasItem->setCropDimensions(300, 500, true);
    QCoreApplication::processEvents();
    CHECK(canvasItem->cropRect().width() == 300);
    CHECK(canvasItem->cropRect().height() == 300);

    canvasItem->setCropLockAspect(false);
    QCoreApplication::processEvents();
    CHECK(canvasItem->cropAspectPreset() == 0);
    CHECK(!canvasItem->cropLockAspect());

    canvasItem->cancelCrop();
    QCoreApplication::processEvents();
}

void testSelectionTransformMaskAndSticker(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(200, 200);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(1);
    for (int y = 40; y < 60; ++y) {
        for (int x = 40; x < 60; ++x) {
            canvasItem->setActiveColor(QColor(220, 20, 20, 255));
            canvasItem->startStroke(x, y);
            canvasItem->endStroke();
        }
        for (int x = 60; x < 80; ++x) {
            canvasItem->setActiveColor(QColor(20, 40, 220, 255));
            canvasItem->startStroke(x, y);
            canvasItem->endStroke();
        }
    }
    CHECK(canvasItem->pixelColor(45, 50) == QColor(220, 20, 20, 255));
    CHECK(canvasItem->pixelColor(75, 50) == QColor(20, 40, 220, 255));

    canvasItem->setCurrentTool(GoldenCanvasItem::SelectTool);
    canvasItem->setSelection(40, 40, 40, 20);
    QCoreApplication::processEvents();

    canvasItem->setSelectionTransformRect(40, 40, 80, 40);
    CHECK(canvasItem->hasFloatingSelection());
    CHECK(canvasItem->selectionRect() == QRect(40, 40, 80, 40));

    canvasItem->flipSelection(true);
    CHECK(canvasItem->selectionFlipH());
    CHECK(canvasItem->pixelColor(50, 55).blue() > 180);
    CHECK(canvasItem->pixelColor(105, 55).red() > 180);

    canvasItem->rotateSelection90(true);
    CHECK(canvasItem->selectionRect() == QRect(60, 20, 40, 80));
    CHECK(canvasItem->pixelColor(80, 35).blue() > 180);
    CHECK(canvasItem->pixelColor(80, 85).red() > 180);

    CHECK(canvasItem->commitFloatingSelection());
    CHECK(!canvasItem->hasFloatingSelection());
    CHECK(canvasItem->pixelColor(80, 35).blue() > 180);
    CHECK(canvasItem->pixelColor(80, 85).red() > 180);

    canvasItem->undo();
    CHECK(canvasItem->pixelColor(45, 50) == QColor(220, 20, 20, 255));
    CHECK(canvasItem->pixelColor(75, 50) == QColor(20, 40, 220, 255));
    CHECK(canvasItem->pixelColor(80, 35) == QColor(255, 255, 255, 255));

    canvasItem->redo();
    CHECK(canvasItem->pixelColor(80, 35).blue() > 180);
    CHECK(canvasItem->pixelColor(80, 85).red() > 180);

    canvasItem->newDocument(120, 120);
    canvasItem->setSelection(30, 30, 40, 40);

    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(6);
    canvasItem->setActiveColor(QColor(220, 30, 30, 255));
    canvasItem->startStroke(10, 50);
    canvasItem->continueStroke(100, 50);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(50, 50) == QColor(220, 30, 30, 255));
    CHECK(canvasItem->pixelColor(15, 50) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(90, 50) == QColor(255, 255, 255, 255));

    canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
    canvasItem->setActiveColor(QColor(20, 180, 60, 255));
    canvasItem->startStroke(5, 5);
    CHECK(canvasItem->pixelColor(5, 5) == QColor(255, 255, 255, 255));

    canvasItem->startStroke(40, 35);
    CHECK(canvasItem->pixelColor(40, 35) == QColor(20, 180, 60, 255));
    CHECK(canvasItem->pixelColor(10, 35) == QColor(255, 255, 255, 255));

    canvasItem->clearSelection();
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(4);
    canvasItem->setActiveColor(QColor(10, 20, 200, 255));
    canvasItem->startStroke(10, 90);
    canvasItem->continueStroke(100, 90);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(20, 90) == QColor(10, 20, 200, 255));
    CHECK(canvasItem->pixelColor(50, 90) == QColor(10, 20, 200, 255));

    canvasItem->setSelection(40, 80, 20, 20);
    canvasItem->setCurrentTool(GoldenCanvasItem::EraserTool);
    canvasItem->setEraserSize(8);
    canvasItem->startStroke(10, 90);
    canvasItem->continueStroke(100, 90);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(50, 90) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(20, 90) == QColor(10, 20, 200, 255));

    canvasItem->setEffectPreset(static_cast<int>(golden::EffectPreset::Invert));
    canvasItem->setEffectIntensity(100);
    CHECK(canvasItem->previewPixelColor(50, 90) == QColor(0, 0, 0, 255));
    CHECK(canvasItem->previewPixelColor(20, 90) == QColor(10, 20, 200, 255));
    CHECK(canvasItem->applyActiveEffect());
    CHECK(canvasItem->pixelColor(50, 90) == QColor(0, 0, 0, 255));
    CHECK(canvasItem->pixelColor(20, 90) == QColor(10, 20, 200, 255));

    canvasItem->newDocument(120, 120);
    QVariantList tri;
    tri << QPoint(20, 100) << QPoint(100, 100) << QPoint(20, 20);
    CHECK(canvasItem->setLassoSelection(tri));

    canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
    canvasItem->setActiveColor(QColor(240, 140, 20, 255));
    canvasItem->startStroke(30, 85);
    CHECK(canvasItem->pixelColor(30, 85) == QColor(240, 140, 20, 255));
    CHECK(canvasItem->pixelColor(90, 30) == QColor(255, 255, 255, 255));

    canvasItem->newDocument(120, 120);
    canvasItem->setSelection(10, 10, 30, 30);
    canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
    canvasItem->setActiveColor(QColor(30, 190, 80, 255));
    canvasItem->startStroke(20, 20);
    canvasItem->setCurrentTool(GoldenCanvasItem::SelectTool);
    QCoreApplication::processEvents();

    auto* btnMakeSticker = findVisual(window->contentItem(), QStringLiteral("btnMakeSticker"));
    CHECK(btnMakeSticker != nullptr && btnMakeSticker->isVisible());
    clickVisual(window, btnMakeSticker);
    CHECK(window->property("activeTab").toInt() == 5);
    CHECK(canvasItem->stickerCategory() == 2);
    CHECK(canvasItem->stickerCatalog().size() >= 1);
    CHECK(canvasItem->stickerBoxActive());
    canvasItem->setStickerBoxRect(70, 70, 30, 30);
    CHECK(canvasItem->commitActiveSticker());
    CHECK(canvasItem->pixelColor(85, 85) == QColor(30, 190, 80, 255));
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    g_prevHandler = qInstallMessageHandler(captureWarnings);

    QApplication app(argc, argv);
    setupGoldenPaintApplication(app);

    QTemporaryDir customStickersTmp;
    CHECK(customStickersTmp.isValid());
    GoldenCanvasItem::setCustomStickersDirOverride(customStickersTmp.filePath(QStringLiteral("custom_stickers")));

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    CHECK(QTest::qWaitForWindowExposed(window));

    auto* canvasItem = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(canvasItem != nullptr);

    testResizePxPercentBidirectional(window, canvasItem);
    testPaint3DSubBarGeometry(window);
    testCropPresetsAndLockedAspect(window, canvasItem);
    testSelectionTransformMaskAndSticker(window, canvasItem);

    qInstallMessageHandler(g_prevHandler);
    if (!g_warnings.isEmpty()) {
        for (const QString& w : g_warnings) {
            std::cerr << "QML/Qt warning: " << w.toStdString() << "\n";
        }
    }
    CHECK(g_warnings.isEmpty());

    std::cout << "test_phase6a_selection: todos os testes da Fase 6A aprovados com 0 warnings\n";
    return 0;
}
