#include <QApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QImage>
#include <QImageWriter>
#include <QPainter>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest/QTest>
#include <cmath>
#include <iostream>

#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "file_dialog_provider.h"
#include "image_io.h"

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

void testCropWithFloatingSelection(GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(120, 100);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(10);
    canvasItem->setActiveColor(QColor(220, 20, 40, 255));
    canvasItem->startStroke(20, 20);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(20, 20) == QColor(220, 20, 40, 255));

    canvasItem->setCurrentTool(GoldenCanvasItem::SelectTool);
    canvasItem->setSelection(10, 10, 30, 30);

    QSignalSpy selSpy(canvasItem, &GoldenCanvasItem::selectionChanged);
    canvasItem->startStroke(20, 20);
    CHECK(canvasItem->hasFloatingSelection());
    CHECK(selSpy.count() >= 1);
    canvasItem->continueStroke(60, 50);
    canvasItem->endStroke();
    CHECK(canvasItem->hasFloatingSelection());
    CHECK(canvasItem->selectionRect() == QRect(50, 40, 30, 30));

    CHECK(canvasItem->cropToSelection());
    CHECK(!canvasItem->hasFloatingSelection());
    CHECK(canvasItem->canvasWidth() == 30);
    CHECK(canvasItem->canvasHeight() == 30);
    CHECK(canvasItem->pixelColor(10, 10) == QColor(220, 20, 40, 255));

    canvasItem->undo();
    CHECK(canvasItem->canvasWidth() == 120);
    CHECK(canvasItem->canvasHeight() == 100);
    CHECK(canvasItem->pixelColor(60, 50) == QColor(220, 20, 40, 255));

    canvasItem->undo();
    CHECK(canvasItem->pixelColor(20, 20) == QColor(220, 20, 40, 255));

    canvasItem->newDocument(100, 100);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(6);
    canvasItem->setActiveColor(QColor(15, 160, 60, 255));
    canvasItem->startStroke(15, 15);
    canvasItem->endStroke();
    canvasItem->setSelection(10, 10, 12, 12);
    canvasItem->copySelection();
    canvasItem->clearSelection();
    canvasItem->pasteSelection(800, 600);
    CHECK(canvasItem->hasFloatingSelection());
    const QRect pastedRect = canvasItem->selectionRect();
    CHECK(canvasItem->cropToSelection());
    CHECK(canvasItem->canvasWidth() == pastedRect.width());
    CHECK(canvasItem->canvasHeight() == pastedRect.height());
    CHECK(canvasItem->pixelColor(5, 5) == QColor(15, 160, 60, 255));
}

void testSaveFlowsAndFormats(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());

    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/desenho"),
              QStringLiteral("OpenRaster (*.ora)")) == QStringLiteral("/tmp/desenho.ora"));
    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/desenho"),
              QStringLiteral("Imagens PNG (*.png)")) == QStringLiteral("/tmp/desenho.png"));
    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/desenho"),
              QStringLiteral("Imagens JPEG (*.jpg *.jpeg)")) == QStringLiteral("/tmp/desenho.jpg"));
    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/pasta.v2/desenho"),
              QStringLiteral("Imagens PNG (*.png)")) == QStringLiteral("/tmp/pasta.v2/desenho.png"));
    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/desenho.png"),
              QStringLiteral("OpenRaster (*.ora)")) == QStringLiteral("/tmp/desenho.png"));

    canvasItem->newDocument(64, 64);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(8);
    canvasItem->setActiveColor(QColor(30, 90, 210, 255));
    canvasItem->startStroke(20, 20);
    canvasItem->endStroke();

    const QString pngPath = tmpDir.path() + QStringLiteral("/multi_ctrl_s.png");
    CHECK(canvasItem->saveFile(pngPath));
    CHECK(canvasItem->currentFilePath() == pngPath);

    CHECK(canvasItem->addLayer(QStringLiteral("Camada 2")));
    canvasItem->setActiveColor(QColor(210, 40, 30, 255));
    canvasItem->startStroke(40, 40);
    canvasItem->endStroke();

    auto* dialogFlatten = window->findChild<QQuickItem*>(QStringLiteral("dialogConfirmFlatten"));
    auto* btnCancelFlatten = window->findChild<QQuickItem*>(QStringLiteral("btnCancelFlatten"));
    auto* btnConfirmFlatten = window->findChild<QQuickItem*>(QStringLiteral("btnConfirmFlatten"));
    auto* flattenCard = window->findChild<QQuickItem*>(QStringLiteral("flattenCard"));
    CHECK(dialogFlatten && btnCancelFlatten && btnConfirmFlatten && flattenCard);

    QTest::keyClick(window, Qt::Key_S, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(dialogFlatten->isVisible());
    CHECK(flattenCard->height() >= 196.0);

    clickVisual(window, btnCancelFlatten);
    CHECK(!dialogFlatten->isVisible());
    {
        QImage oldImg(pngPath);
        CHECK(oldImg.pixelColor(40, 40) == QColor(255, 255, 255, 255));
    }

    QTest::keyClick(window, Qt::Key_S, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(dialogFlatten->isVisible());
    clickVisual(window, btnConfirmFlatten);
    CHECK(!dialogFlatten->isVisible());
    {
        QImage newImg(pngPath);
        CHECK(newImg.pixelColor(40, 40) == QColor(210, 40, 30, 255));
    }

    // saveFile() confirma Texto, Forma 2D e Autocolante ativos antes de gravar
    canvasItem->newDocument(120, 80);
    canvasItem->setCurrentTool(GoldenCanvasItem::TextTool);
    canvasItem->setActiveColor(QColor(10, 20, 30, 255));
    canvasItem->setTextOpaqueBackground(true);
    CHECK(canvasItem->beginTextBox(10, 10));
    canvasItem->setTextContent(QStringLiteral("ABC"));
    const QString textPng = tmpDir.path() + QStringLiteral("/save_commits_text.png");
    CHECK(canvasItem->saveFile(textPng));
    CHECK(!canvasItem->textBoxActive());
    {
        QImage img(textPng);
        bool foundDark = false;
        for (int y = 10; y < 60 && !foundDark; ++y) {
            for (int x = 10; x < 100; ++x) {
                if (img.pixelColor(x, y).red() < 120) {
                    foundDark = true;
                    break;
                }
            }
        }
        CHECK(foundDark);
    }

    canvasItem->newDocument(100, 100);
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
    canvasItem->setShapeHasFill(true);
    canvasItem->setShapeFillColor(QColor(12, 180, 44, 255));
    CHECK(canvasItem->beginShapeBox(20, 20, 40, 40));
    const QString shapePng = tmpDir.path() + QStringLiteral("/save_commits_shape.png");
    CHECK(canvasItem->saveFile(shapePng));
    CHECK(!canvasItem->shapeBoxActive());
    {
        QImage img(shapePng);
        CHECK(img.pixelColor(40, 40) == QColor(12, 180, 44, 255));
    }

    canvasItem->newDocument(100, 100);
    const QString customStickerSrc = tmpDir.path() + QStringLiteral("/custom_src.png");
    {
        QImage sImg(24, 24, QImage::Format_RGBA8888);
        sImg.fill(QColor(220, 40, 80, 255));
        CHECK(sImg.save(customStickerSrc, "PNG"));
    }
    CHECK(canvasItem->addCustomSticker(customStickerSrc));
    CHECK(canvasItem->stickerBoxActive());
    const QString stickerPng = tmpDir.path() + QStringLiteral("/save_commits_sticker.png");
    CHECK(canvasItem->saveFile(stickerPng));
    CHECK(!canvasItem->stickerBoxActive());
    {
        QImage img(stickerPng);
        bool foundNonWhite = false;
        for (int y = 0; y < img.height() && !foundNonWhite; ++y) {
            for (int x = 0; x < img.width(); ++x) {
                if (img.pixelColor(x, y) != QColor(255, 255, 255, 255)) {
                    foundNonWhite = true;
                    break;
                }
            }
        }
        CHECK(foundNonWhite);
    }

    // Formatos BMP / WebP / TIFF + detecao por conteudo (PNG guardado com extensao .jpg)
    const QString bmpPath = tmpDir.path() + QStringLiteral("/export.bmp");
    CHECK(canvasItem->saveFile(bmpPath));
    CHECK(QFile::exists(bmpPath));
    CHECK(canvasItem->openFile(bmpPath));

    if (QImageWriter::supportedImageFormats().contains("webp")) {
        const QString webpPath = tmpDir.path() + QStringLiteral("/export.webp");
        CHECK(canvasItem->saveFile(webpPath));
        CHECK(canvasItem->openFile(webpPath));
    }
    if (QImageWriter::supportedImageFormats().contains("tiff")) {
        const QString tiffPath = tmpDir.path() + QStringLiteral("/export.tiff");
        CHECK(canvasItem->saveFile(tiffPath));
        CHECK(canvasItem->openFile(tiffPath));
    }

    const QString disguisedPng = tmpDir.path() + QStringLiteral("/real_png_named_jpg.jpg");
    CHECK(QFile::copy(shapePng, disguisedPng));
    golden::Canvas loadedByContent(1, 1);
    CHECK(golden_app::loadCanvasFromImage(loadedByContent, disguisedPng));
    CHECK(loadedByContent.pixel(40, 40) == (golden::Color{12, 180, 44, 255}));
}

void testModalsEscapeAndFocus(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(400, 300);
    auto* workspace = window->findChild<QQuickItem*>(QStringLiteral("workspace"));
    CHECK(workspace != nullptr);
    canvasItem->resetView(workspace->width(), workspace->height());
    QCoreApplication::processEvents();

    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
    CHECK(canvasItem->beginShapeBox(60, 60, 100, 80));
    CHECK(canvasItem->shapeBoxActive());

    auto* colorDialog = window->findChild<QQuickItem*>(QStringLiteral("colorDialog"));
    CHECK(colorDialog != nullptr);
    QMetaObject::invokeMethod(colorDialog, "open", Q_ARG(QVariant, QColor("#0000FF")), Q_ARG(QVariant, false));
    QCoreApplication::processEvents();
    CHECK(colorDialog->isVisible());

    // Cliques fora da caixa do modal e atalhos globais sao bloqueados
    const qreal zoomBefore = canvasItem->zoom();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, QPoint(15, 120));
    QTest::keyClick(window, Qt::Key_Plus, Qt::ControlModifier);
    QTest::keyClick(window, Qt::Key_Return);
    QTest::keyClick(window, Qt::Key_N, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(colorDialog->isVisible());
    CHECK(canvasItem->shapeBoxActive());
    CHECK(std::abs(canvasItem->zoom() - zoomBefore) < 0.0001);

    // Escape fecha primeiro o modal sem cancelar a forma atras
    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(!colorDialog->isVisible());
    CHECK(canvasItem->shapeBoxActive());

    // Hierarquia: Menu -> Historico -> Forma -> Selecao
    window->setProperty("historyBarOpen", true);
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();

    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(!window->property("menuOpen").toBool());
    CHECK(window->property("historyBarOpen").toBool());
    CHECK(canvasItem->shapeBoxActive());

    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(!window->property("historyBarOpen").toBool());
    CHECK(canvasItem->shapeBoxActive());

    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->shapeBoxActive());

    canvasItem->setSelection(10, 10, 40, 40);
    CHECK(canvasItem->hasSelection());
    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->hasSelection());

    // Recuperacao de foco de Space e Shift apos clicar num botao do painel lateral
    window->setProperty("activeTab", 0);
    QCoreApplication::processEvents();
    auto* btnBrush = findVisual(window->contentItem(), QStringLiteral("btnToolPixelPen"));
    CHECK(btnBrush != nullptr);
    clickVisual(window, btnBrush);
    btnBrush->forceActiveFocus();
    QCoreApplication::processEvents();

    const QPoint canvasCenter = canvasItem->mapToScene(QPointF(200, 150)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, canvasCenter);
    QCoreApplication::processEvents();

    QTest::keyPress(window, Qt::Key_Space);
    QCoreApplication::processEvents();
    CHECK(window->property("spacePressed").toBool());
    QTest::keyRelease(window, Qt::Key_Space);
    QCoreApplication::processEvents();
    CHECK(!window->property("spacePressed").toBool());

    QTest::keyPress(window, Qt::Key_Shift);
    QCoreApplication::processEvents();
    CHECK(canvasItem->shiftPressed());
    QTest::keyRelease(window, Qt::Key_Shift);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->shiftPressed());

    // ZoomControls bloqueia cliques para nao pintar na tela por tras
    canvasItem->newDocument(1000, 800);
    canvasItem->resetView(workspace->width(), workspace->height());
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(6);
    canvasItem->setActiveColor(QColor(255, 0, 255, 255));
    const auto bytesBeforeZoomClick = canvasItem->layerStack().layer(0).canvas().rawData();
    auto* zoomControls = findVisual(window->contentItem(), QStringLiteral("zoomControls"));
    CHECK(zoomControls != nullptr);
    const QPoint zcPad = zoomControls->mapToScene(QPointF(2, 2)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, zcPad);
    QCoreApplication::processEvents();
    CHECK(canvasItem->layerStack().layer(0).canvas().rawData() == bytesBeforeZoomClick);
}

void testColorDialogCanvasPanelToolsAndCli(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    // 1. ColorDialogModal: sem overflow horizontal, SpinBox editavel, preservacao da matiz em cinzentos
    auto* colorDialog = window->findChild<QQuickItem*>(QStringLiteral("colorDialog"));
    CHECK(colorDialog != nullptr);
    QMetaObject::invokeMethod(colorDialog, "open", Q_ARG(QVariant, QColor("#0000FF")), Q_ARG(QVariant, false));
    QCoreApplication::processEvents();

    auto* box = findVisual(colorDialog, QStringLiteral("colorDialogBox"));
    auto* hueBar = findVisual(colorDialog, QStringLiteral("hueBar"));
    auto* spinR = findVisual(colorDialog, QStringLiteral("spinR"));
    auto* spinG = findVisual(colorDialog, QStringLiteral("spinG"));
    auto* spinB = findVisual(colorDialog, QStringLiteral("spinB"));
    auto* hexInput = findVisual(colorDialog, QStringLiteral("hexInput"));
    CHECK(box && hueBar && spinR && spinG && spinB && hexInput);

    const QRectF boxScene(box->mapToScene(QPointF(0, 0)), QSizeF(box->width(), box->height()));
    const QRectF hueScene(hueBar->mapToScene(QPointF(0, 0)), QSizeF(hueBar->width(), hueBar->height()));
    const QRectF hexScene(hexInput->mapToScene(QPointF(0, 0)), QSizeF(hexInput->width(), hexInput->height()));
    const QRectF spinRScene(spinR->mapToScene(QPointF(0, 0)), QSizeF(spinR->width(), spinR->height()));

    CHECK(hueScene.right() < spinRScene.left());
    CHECK(hexScene.right() <= boxScene.right() - 4.0);
    CHECK(spinR->property("editable").toBool());
    CHECK(spinG->property("editable").toBool());
    CHECK(spinB->property("editable").toBool());

    const double blueHue = colorDialog->property("hueVal").toDouble();
    CHECK(std::abs(blueHue - 240.0) < 2.0);
    QMetaObject::invokeMethod(colorDialog, "updateFromHex", Q_ARG(QVariant, QStringLiteral("#808080")));
    QCoreApplication::processEvents();
    CHECK(std::abs(colorDialog->property("hueVal").toDouble() - blueHue) < 2.0);
    QMetaObject::invokeMethod(colorDialog, "close");
    QCoreApplication::processEvents();

    // 2. CanvasPanel: sem resize involuntario ao sair do campo e sem chamada dupla em Enter
    canvasItem->newDocument(800, 600);
    window->setProperty("activeTab", 1);
    QCoreApplication::processEvents();
    auto* inputW = findVisual(window->contentItem(), QStringLiteral("inputCanvasWidth"));
    auto* inputH = findVisual(window->contentItem(), QStringLiteral("inputCanvasHeight"));
    auto* comboUnits = findVisual(window->contentItem(), QStringLiteral("comboResizeUnits"));
    auto* cbLock = findVisual(window->contentItem(), QStringLiteral("cbLockRatio"));
    CHECK(inputW && inputH && comboUnits && cbLock);

    cbLock->setProperty("checked", false);
    inputW->forceActiveFocus();
    inputW->setProperty("text", QStringLiteral("400"));
    inputH->forceActiveFocus();
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800);
    CHECK(canvasItem->canvasHeight() == 600);

    comboUnits->setProperty("currentIndex", 1);
    QCoreApplication::processEvents();
    inputW->forceActiveFocus();
    inputW->setProperty("text", QStringLiteral("50"));
    inputH->setProperty("text", QStringLiteral("50"));
    QTest::keyClick(window, Qt::Key_Return);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 400);
    CHECK(canvasItem->canvasHeight() == 300);

    comboUnits->setProperty("currentIndex", 0);
    QCoreApplication::processEvents();

    // 3. Conta-gotas sobre transparente ou fora da tela nunca produz alpha == 0 + TextPanel retorna a TextTool
    canvasItem->newDocument(100, 100);
    canvasItem->setCanvasTransparent(true);
    canvasItem->setActiveColor(QColor(220, 30, 50, 255));
    canvasItem->setCurrentTool(GoldenCanvasItem::EyeDropperTool);
    canvasItem->startStroke(50, 50);
    CHECK(canvasItem->activeColor() == QColor(220, 30, 50, 255));
    canvasItem->startStroke(-10, -10);
    CHECK(canvasItem->activeColor() == QColor(220, 30, 50, 255));
    canvasItem->quickEyedropper(50, 50);
    CHECK(canvasItem->activeColor() == QColor(220, 30, 50, 255));

    canvasItem->newDocument(100, 100);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(10);
    canvasItem->setActiveColor(QColor(20, 180, 90, 255));
    canvasItem->startStroke(30, 30);
    canvasItem->endStroke();

    window->setProperty("activeTab", 3);
    canvasItem->setCurrentTool(GoldenCanvasItem::TextTool);
    canvasItem->setActiveColor(QColor(0, 0, 0, 255));
    QCoreApplication::processEvents();
    auto* btnTextEye = findVisual(window->contentItem(), QStringLiteral("btnTextEyeDropper"));
    CHECK(btnTextEye != nullptr);
    clickVisual(window, btnTextEye);
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::EyeDropperTool);
    canvasItem->startStroke(30, 30);
    CHECK(canvasItem->activeColor() == QColor(20, 180, 90, 255));
    CHECK(canvasItem->currentTool() == GoldenCanvasItem::TextTool);

    // 4. Borracha em tela opaca nao deixa buracos transparentes e exporta PNG opaco
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    canvasItem->newDocument(80, 80);
    CHECK(!canvasItem->canvasTransparent());
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(10);
    canvasItem->setActiveColor(QColor(200, 20, 20, 255));
    canvasItem->startStroke(40, 40);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(40, 40) == QColor(200, 20, 20, 255));

    canvasItem->setCurrentTool(GoldenCanvasItem::EraserTool);
    canvasItem->setEraserSize(8);
    canvasItem->startStroke(40, 40);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(40, 40) == QColor(255, 255, 255, 255));

    const QString opaquePng = tmpDir.path() + QStringLiteral("/opaque_erase.png");
    CHECK(canvasItem->saveFile(opaquePng));
    {
        QImage img(opaquePng);
        CHECK(img.pixelColor(40, 40) == QColor(255, 255, 255, 255));
        CHECK(img.pixelColor(40, 40).alpha() == 255);
    }
    canvasItem->setCanvasTransparent(true);
    CHECK(canvasItem->pixelColor(40, 40).alpha() == 0);
    canvasItem->undo();
    CHECK(!canvasItem->canvasTransparent());
    CHECK(canvasItem->pixelColor(40, 40) == QColor(255, 255, 255, 255));
    canvasItem->undo();
    CHECK(canvasItem->pixelColor(40, 40) == QColor(200, 20, 20, 255));

    // 5. Pegas direita/inferior da selecao nao destroem a selecao + guarda Shape/Sticker apos EyeDropper + showCanvas=true em openFile
    canvasItem->newDocument(200, 200);
    canvasItem->setZoom(1.0);
    canvasItem->setCurrentTool(GoldenCanvasItem::SelectTool);
    canvasItem->setSelection(50, 50, 80, 60);
    canvasItem->startStroke(130, 110);
    canvasItem->endStroke();
    CHECK(canvasItem->hasSelection());

    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
    CHECK(canvasItem->beginShapeBox(20, 20, 40, 40));
    canvasItem->setCurrentTool(GoldenCanvasItem::EyeDropperTool);
    CHECK(canvasItem->shapeBoxActive());
    canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
    CHECK(!canvasItem->shapeBoxActive());

    canvasItem->setShowCanvas(false);
    CHECK(!canvasItem->showCanvas());
    CHECK(canvasItem->openFile(opaquePng));
    CHECK(canvasItem->showCanvas());

    // 6. Clamp <= 100 e preview Shift+Hover rapido com PixelPen size=100
    canvasItem->setBrushSize(500);
    CHECK(canvasItem->brushSize() == 100);
    canvasItem->setEraserSize(500);
    CHECK(canvasItem->eraserSize() == 100);

    auto* overlay = window->findChild<GoldenViewportOverlay*>(QStringLiteral("viewportOverlay"));
    CHECK(overlay != nullptr);
    canvasItem->newDocument(800, 600);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(100);
    canvasItem->startStroke(20, 20);
    canvasItem->endStroke();
    canvasItem->setShiftPressed(true);
    canvasItem->updateHoverPixel(780, 580);
    QImage overlayImg(800, 600, QImage::Format_ARGB32);
    overlayImg.fill(Qt::transparent);
    QElapsedTimer timer;
    timer.start();
    {
        QPainter p(&overlayImg);
        overlay->paint(&p);
    }
    CHECK(timer.elapsed() < 200);
    canvasItem->setShiftPressed(false);

    // 7. Abertura via argumento CLI preserva fitToWindow() mesmo apos centerInitialView()
    const QString bigPng = tmpDir.path() + QStringLiteral("/cli_big_2400x1800.png");
    {
        QImage big(2400, 1800, QImage::Format_RGBA8888);
        big.fill(QColor(40, 100, 180, 255));
        CHECK(big.save(bigPng, "PNG"));
    }

    QQmlApplicationEngine cliEngine;
    cliEngine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!cliEngine.rootObjects().isEmpty());
    auto* cliWin = qobject_cast<QQuickWindow*>(cliEngine.rootObjects().first());
    CHECK(cliWin != nullptr);
    auto* cliCanvas = cliWin->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(cliCanvas != nullptr);

    const QStringList cliArgs{QStringLiteral("golden_paint"), bigPng};
    CHECK(openStartupFileFromArgs(cliArgs, cliCanvas));
    cliWin->show();
    CHECK(QTest::qWaitForWindowExposed(cliWin));
    QCoreApplication::processEvents();
    CHECK(cliCanvas->canvasWidth() == 2400);
    CHECK(cliCanvas->canvasHeight() == 1800);
    CHECK(cliCanvas->zoom() < 0.8);
    cliWin->close();
}

void testHiddenLayerAndEffectsLifecycle(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(120, 120);
    QSignalSpy blockedSpy(canvasItem, &GoldenCanvasItem::hiddenLayerActionBlocked);

    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
    CHECK(canvasItem->beginShapeBox(20, 20, 40, 40));
    CHECK(canvasItem->setLayerVisibility(0, false));
    CHECK(!canvasItem->commitActiveShape());
    CHECK(canvasItem->shapeBoxActive());
    CHECK(blockedSpy.count() == 1);
    auto* hiddenBanner = findVisual(window->contentItem(), QStringLiteral("bannerHiddenLayer"));
    CHECK(hiddenBanner != nullptr && hiddenBanner->isVisible());
    CHECK(canvasItem->setLayerVisibility(0, true));
    CHECK(canvasItem->commitActiveShape());
    CHECK(!canvasItem->shapeBoxActive());

    CHECK(canvasItem->selectCatalogSticker(0));
    CHECK(canvasItem->setLayerVisibility(0, false));
    CHECK(!canvasItem->commitActiveSticker());
    CHECK(canvasItem->stickerBoxActive());
    CHECK(blockedSpy.count() == 2);
    CHECK(canvasItem->setLayerVisibility(0, true));
    CHECK(canvasItem->commitActiveSticker());
    CHECK(!canvasItem->stickerBoxActive());

    canvasItem->setCurrentTool(GoldenCanvasItem::TextTool);
    CHECK(canvasItem->beginTextBox(15, 15));
    canvasItem->setTextContent(QStringLiteral("Teste"));
    CHECK(canvasItem->setLayerVisibility(0, false));
    CHECK(!canvasItem->commitTextBox());
    CHECK(canvasItem->textBoxActive());
    CHECK(blockedSpy.count() == 3);
    CHECK(canvasItem->setLayerVisibility(0, true));
    CHECK(canvasItem->commitTextBox());
    CHECK(!canvasItem->textBoxActive());

    // Sair do separador Efeitos sem aplicar limpa a pre-visualizacao e mudar camada sincroniza
    canvasItem->newDocument(64, 64);
    canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
    canvasItem->setActiveColor(QColor(100, 150, 50, 255));
    canvasItem->startStroke(10, 10);
    CHECK(canvasItem->addLayer(QStringLiteral("Topo")));
    canvasItem->setActiveColor(QColor(40, 80, 200, 255));
    canvasItem->startStroke(10, 10);

    window->setProperty("activeTab", 6);
    QCoreApplication::processEvents();
    canvasItem->setEffectPreset(3);
    canvasItem->setEffectIntensity(100);
    QCoreApplication::processEvents();
    const QColor topSepia = canvasItem->previewPixelColor(10, 10);
    CHECK(topSepia != QColor(40, 80, 200, 255));

    CHECK(canvasItem->selectLayer(0));
    QCoreApplication::processEvents();
    CHECK(canvasItem->previewPixelColor(10, 10) == QColor(40, 80, 200, 255));

    window->setProperty("activeTab", 0);
    QCoreApplication::processEvents();
    CHECK(canvasItem->effectPreset() == 0);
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

    testCropWithFloatingSelection(canvasItem);
    testSaveFlowsAndFormats(window, canvasItem);
    testModalsEscapeAndFocus(window, canvasItem);
    testColorDialogCanvasPanelToolsAndCli(window, canvasItem);
    testHiddenLayerAndEffectsLifecycle(window, canvasItem);

    std::cout << "test_phase4b_app_modals: todos os testes aprovados\n";
    return 0;
}
