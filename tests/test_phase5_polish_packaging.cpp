#include <QApplication>
#include <QFile>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTemporaryDir>
#include <QtTest/QTest>
#include <cmath>
#include <cstdint>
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

QQuickItem* findVisual(QQuickItem* root, const QString& name) {
    if (!root) {
        return nullptr;
    }
    if (root->objectName() == name) {
        return root;
    }
    for (QQuickItem* child : root->childItems()) {
        if (QQuickItem* found = findVisual(child, name)) {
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

void testStickersEffectsFontsAndZoom(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    // 1. StickersPanel: custom stickers only, empty hint when empty, buttons disabled when inactive, cards without overflow
    window->setProperty("activeTab", 5);
    QCoreApplication::processEvents();

    auto* btnPanelStickerCancel = findVisual(window->contentItem(), QStringLiteral("btnPanelStickerCancel"));
    auto* btnStickerRotLeft = findVisual(window->contentItem(), QStringLiteral("btnStickerRotLeft"));
    auto* lblEmpty = findVisual(window->contentItem(), QStringLiteral("lblEmptyCustomStickers"));
    CHECK(btnPanelStickerCancel != nullptr && !btnPanelStickerCancel->isEnabled());
    CHECK(btnStickerRotLeft != nullptr && !btnStickerRotLeft->isEnabled());
    CHECK(lblEmpty != nullptr && lblEmpty->isVisible());
    CHECK(canvasItem->stickerCatalog().isEmpty());

    QTemporaryDir stickerTmp;
    CHECK(stickerTmp.isValid());
    const QString sPath = stickerTmp.filePath(QStringLiteral("star_custom.png"));
    QImage sImg(32, 32, QImage::Format_RGBA8888);
    sImg.fill(QColor(240, 180, 20, 255));
    CHECK(sImg.save(sPath, "PNG"));
    CHECK(canvasItem->addCustomSticker(sPath));
    canvasItem->cancelActiveSticker();
    QCoreApplication::processEvents();

    CHECK(!lblEmpty->isVisible());
    const int catalogCount = canvasItem->stickerCatalog().size();
    CHECK(catalogCount == 1);
    for (int i = 0; i < catalogCount; ++i) {
        auto* card = findVisual(window->contentItem(), QStringLiteral("btnStickerItem%1").arg(i));
        auto* lbl = findVisual(window->contentItem(), QStringLiteral("lblStickerItem%1").arg(i));
        CHECK(card != nullptr && lbl != nullptr);
        const QPointF rel = lbl->mapToItem(card, QPointF(0.0, 0.0));
        CHECK(rel.y() >= 0.0);
        CHECK(rel.y() + lbl->height() <= card->height() + 0.5);
    }

    // 2. EffectsPanel: alinhamento Repor/Aplicar e Intensidade desativada em Normal
    window->setProperty("activeTab", 6);
    QCoreApplication::processEvents();
    auto* btnReset = findVisual(window->contentItem(), QStringLiteral("btnResetEffect"));
    auto* btnApply = findVisual(window->contentItem(), QStringLiteral("btnApplyEffect"));
    auto* sliderInt = findVisual(window->contentItem(), QStringLiteral("sliderEffectIntensity"));
    CHECK(btnReset && btnApply && sliderInt);
    CHECK(std::abs(btnReset->height() - btnApply->height()) < 0.5);
    CHECK(std::abs(btnReset->width() - btnApply->width()) < 1.5);
    CHECK(canvasItem->effectPreset() == 0);
    CHECK(!sliderInt->isEnabled());

    canvasItem->setEffectPreset(3);
    QCoreApplication::processEvents();
    CHECK(sliderInt->isEnabled());
    canvasItem->resetEffectPreview();
    QCoreApplication::processEvents();
    CHECK(!sliderInt->isEnabled());

    // 3. TextPanel: altura maxima do popup comboFontFamily limitada para nao sair do ecra
    window->setProperty("activeTab", 3);
    QCoreApplication::processEvents();
    auto* comboFont = findVisual(window->contentItem(), QStringLiteral("comboFontFamily"));
    CHECK(comboFont != nullptr);
    QObject* popupObj = comboFont->property("popup").value<QObject*>();
    CHECK(popupObj != nullptr);
    QMetaObject::invokeMethod(popupObj, "open");
    QCoreApplication::processEvents();
    const double popupH = popupObj->property("height").toDouble();
    CHECK(popupH > 0.0 && popupH <= 280.5);
    QMetaObject::invokeMethod(popupObj, "close");
    QCoreApplication::processEvents();

    // 4. ZoomControls: sem overflow em zoom extremo e botao Ajustar a janela funcional
    auto* zoomControls = findVisual(window->contentItem(), QStringLiteral("zoomControls"));
    auto* btnZoomReset = findVisual(window->contentItem(), QStringLiteral("btnZoomReset"));
    auto* btnZoomFit = findVisual(window->contentItem(), QStringLiteral("btnZoomFit"));
    auto* lblZoom = findVisual(window->contentItem(), QStringLiteral("lblZoomPercent"));
    CHECK(zoomControls && btnZoomReset && btnZoomFit && lblZoom);

    canvasItem->newDocument(16, 16);
    canvasItem->setZoom(canvasItem->maxZoom());
    QCoreApplication::processEvents();
    const QPointF relReset = btnZoomReset->mapToItem(zoomControls, QPointF(0.0, 0.0));
    CHECK(relReset.x() + btnZoomReset->width() <= zoomControls->width() + 0.5);
    CHECK(lblZoom->width() <= btnZoomReset->width() + 0.5);

    canvasItem->newDocument(2000, 1500);
    canvasItem->setZoom(1.0);
    QCoreApplication::processEvents();
    clickVisual(window, btnZoomFit);
    CHECK(canvasItem->zoom() < 0.8);
}

void testLayersBrushesHistoryTitleAndOverlays(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    // 1. LayersPanel: clique na miniatura seleciona camada + estados enabled de Subir/Descer/Fundir
    canvasItem->newDocument(200, 100);
    window->setProperty("activeTab", 2);
    QCoreApplication::processEvents();

    auto* btnUp = findVisual(window->contentItem(), QStringLiteral("btnMoveLayerUp"));
    auto* btnDown = findVisual(window->contentItem(), QStringLiteral("btnMoveLayerDown"));
    auto* btnMerge = findVisual(window->contentItem(), QStringLiteral("btnMergeLayerDown"));
    auto* btnDel = findVisual(window->contentItem(), QStringLiteral("btnDeleteLayer"));
    CHECK(btnUp && btnDown && btnMerge && btnDel);
    CHECK(!btnUp->isEnabled());
    CHECK(!btnDown->isEnabled());
    CHECK(!btnMerge->isEnabled());
    CHECK(!btnDel->isEnabled());

    CHECK(canvasItem->addLayer(QStringLiteral("Topo")));
    QCoreApplication::processEvents();
    CHECK(canvasItem->activeLayerIndex() == 1);
    CHECK(!btnUp->isEnabled());
    CHECK(btnDown->isEnabled());
    CHECK(btnMerge->isEnabled());
    CHECK(btnDel->isEnabled());

    auto* thumb0 = findVisual(window->contentItem(), QStringLiteral("layerThumb_0"));
    CHECK(thumb0 != nullptr && thumb0->isVisible());
    clickVisual(window, thumb0);
    CHECK(canvasItem->activeLayerIndex() == 0);
    CHECK(btnUp->isEnabled());
    CHECK(!btnDown->isEnabled());
    CHECK(!btnMerge->isEnabled());

    // 2. ShapesPanel: Cancel button disabled when no shape is active
    window->setProperty("activeTab", 4);
    QCoreApplication::processEvents();
    auto* btnShapeCancel = findVisual(window->contentItem(), QStringLiteral("btnPanelShapeCancel"));
    CHECK(btnShapeCancel != nullptr && !btnShapeCancel->isEnabled());

    // 3. BrushesPanel: Borracha oculta conta-gotas e paleta de cores
    window->setProperty("activeTab", 0);
    canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
    QCoreApplication::processEvents();
    auto* colorSection = findVisual(window->contentItem(), QStringLiteral("colorSection"));
    auto* btnEye = findVisual(window->contentItem(), QStringLiteral("btnToolEyeDropper"));
    auto* paletteGrid = findVisual(window->contentItem(), QStringLiteral("paletteGrid"));
    CHECK(colorSection && btnEye && paletteGrid);
    CHECK(colorSection->isVisible() && btnEye->isVisible() && paletteGrid->isVisible());

    canvasItem->setCurrentTool(GoldenCanvasItem::EraserTool);
    QCoreApplication::processEvents();
    CHECK(!colorSection->isVisible());
    CHECK(!btnEye->isVisible());
    CHECK(!paletteGrid->isVisible());

    // 4. sliderHistory desativado quando historico esta vazio
    canvasItem->newDocument(100, 100);
    window->setProperty("historyBarOpen", true);
    QCoreApplication::processEvents();
    auto* sliderHistory = findVisual(window->contentItem(), QStringLiteral("sliderHistory"));
    CHECK(sliderHistory != nullptr && !sliderHistory->isEnabled());

    // 5. Titulo dinamico da janela com nome do ficheiro e '*' + newDocument() repoe zoom e pan
    CHECK(window->title() == QStringLiteral("Untitled - Golden Paint"));
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setActiveColor(QColor(200, 20, 20, 255));
    canvasItem->startStroke(20, 20);
    canvasItem->endStroke();
    QCoreApplication::processEvents();
    CHECK(sliderHistory->isEnabled());
    CHECK(window->title() == QStringLiteral("Untitled * - Golden Paint"));

    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    const QString oraPath = tmpDir.path() + QStringLiteral("/obra_v1.ora");
    CHECK(canvasItem->saveFile(oraPath));
    QCoreApplication::processEvents();
    CHECK(window->title() == QStringLiteral("obra_v1.ora - Golden Paint"));

    canvasItem->startStroke(40, 40);
    canvasItem->endStroke();
    QCoreApplication::processEvents();
    CHECK(window->title() == QStringLiteral("obra_v1.ora * - Golden Paint"));

    canvasItem->setZoom(3.5);
    canvasItem->panBy(240.0, -180.0);
    QCoreApplication::processEvents();
    CHECK(canvasItem->zoom() > 3.0);

    canvasItem->newDocument(800, 600);
    QCoreApplication::processEvents();
    CHECK(std::abs(canvasItem->zoom() - 1.0) < 0.001);
    CHECK(window->title() == QStringLiteral("Untitled - Golden Paint"));
    window->setProperty("historyBarOpen", false);
    QCoreApplication::processEvents();

    // 6. Botoes flutuantes de overlay mantem rotacao 0 graus com forma/autocolante rodados a 180 graus
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
    CHECK(canvasItem->beginShapeBox(100, 100, 120, 90));
    canvasItem->setShapeRotation(180.0);
    QCoreApplication::processEvents();
    auto* shapeOverlay = findVisual(window->contentItem(), QStringLiteral("shapeBoxOverlay"));
    auto* shapeActions = findVisual(window->contentItem(), QStringLiteral("shapeActionsRow"));
    auto* btnShapeCommit = findVisual(window->contentItem(), QStringLiteral("btnShapeCommit"));
    CHECK(shapeOverlay && shapeActions && btnShapeCommit);
    CHECK(std::abs(shapeOverlay->rotation() - 180.0) < 0.01);
    CHECK(std::abs(shapeActions->rotation()) < 0.01);
    CHECK(std::abs(btnShapeCommit->rotation()) < 0.01);
    canvasItem->cancelActiveShape();

    CHECK(canvasItem->selectCatalogSticker(0));
    canvasItem->setStickerRotation(180.0);
    QCoreApplication::processEvents();
    auto* stickerOverlay = findVisual(window->contentItem(), QStringLiteral("stickerBoxOverlay"));
    auto* stickerActions = findVisual(window->contentItem(), QStringLiteral("stickerActionsRow"));
    auto* btnStickerCommit = findVisual(window->contentItem(), QStringLiteral("btnStickerCommit"));
    CHECK(stickerOverlay && stickerActions && btnStickerCommit);
    CHECK(std::abs(stickerOverlay->rotation() - 180.0) < 0.01);
    CHECK(std::abs(stickerActions->rotation()) < 0.01);
    CHECK(std::abs(btnStickerCommit->rotation()) < 0.01);
    canvasItem->cancelActiveSticker();
}

void testPackagingArtifacts() {
    const QString root = QStringLiteral(REPO_SOURCE_DIR);
    QFile icoFile(root + QStringLiteral("/tools/packaging/windows/GoldenPaint.ico"));
    CHECK(icoFile.open(QIODevice::ReadOnly));
    const QByteArray icoBytes = icoFile.readAll();
    CHECK(icoBytes.size() > 1000);
    const uint16_t reserved = static_cast<uint8_t>(icoBytes[0]) | (static_cast<uint8_t>(icoBytes[1]) << 8);
    const uint16_t type = static_cast<uint8_t>(icoBytes[2]) | (static_cast<uint8_t>(icoBytes[3]) << 8);
    const uint16_t count = static_cast<uint8_t>(icoBytes[4]) | (static_cast<uint8_t>(icoBytes[5]) << 8);
    CHECK(reserved == 0 && type == 1 && count == 6);

    QFile rcFile(root + QStringLiteral("/tools/packaging/windows/golden_paint.rc"));
    CHECK(rcFile.open(QIODevice::ReadOnly));
    CHECK(QString::fromUtf8(rcFile.readAll()).contains(QStringLiteral("GoldenPaint.ico")));

    QFile desktopFile(root + QStringLiteral("/tools/packaging/linux/io.github.golden_paint.GoldenPaint.desktop"));
    CHECK(desktopFile.open(QIODevice::ReadOnly));
    const QString desktopText = QString::fromUtf8(desktopFile.readAll());
    CHECK(desktopText.contains(QStringLiteral("StartupWMClass=golden_paint")));
    CHECK(desktopText.contains(QStringLiteral("image/bmp")));
    CHECK(desktopText.contains(QStringLiteral("image/webp")));
    CHECK(desktopText.contains(QStringLiteral("image/tiff")));

    QFile metaFile(root + QStringLiteral("/tools/packaging/linux/io.github.golden_paint.GoldenPaint.metainfo.xml"));
    CHECK(metaFile.open(QIODevice::ReadOnly));
    const QString metaText = QString::fromUtf8(metaFile.readAll());
    CHECK(metaText.contains(QStringLiteral("<url type=\"homepage\">")));
    CHECK(metaText.contains(QStringLiteral("image/webp")));
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    setupGoldenPaintApplication(app);

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    CHECK(QTest::qWaitForWindowExposed(window));

    auto* canvasItem = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(canvasItem != nullptr);

    testStickersEffectsFontsAndZoom(window, canvasItem);
    testLayersBrushesHistoryTitleAndOverlays(window, canvasItem);
    testPackagingArtifacts();

    std::cout << "test_phase5_polish_packaging: todos os testes aprovados\n";
    return 0;
}
