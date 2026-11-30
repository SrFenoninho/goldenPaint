#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "file_dialog_provider.h"
#include "golden/shapes.h"
#include "image_io.h"

#include <QApplication>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileInfo>
#include <QFocusEvent>
#include <QImage>
#include <QPointer>
#include <QPointingDevice>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTabletEvent>
#include <QTemporaryDir>
#include <QTest>
#include <QUrl>
#include <cmath>
#include <iostream>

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
    const auto children = root->childItems();
    for (QQuickItem* ch : children) {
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

void testB1ExportBoundsAndNullGuards(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(16, 128);
    QCoreApplication::processEvents();

    auto* exportDialog = findVisual(window->contentItem(), QStringLiteral("exportDialog"));
    CHECK(exportDialog != nullptr);
    QMetaObject::invokeMethod(exportDialog, "open");
    QCoreApplication::processEvents();
    CHECK(exportDialog->isVisible());

    auto* inputW = findVisual(exportDialog, QStringLiteral("inputExportWidth"));
    CHECK(inputW != nullptr);
    inputW->setProperty("text", QStringLiteral("8192"));
    QMetaObject::invokeMethod(inputW, "textEdited");
    QCoreApplication::processEvents();

    const int ew = exportDialog->property("exportWidth").toInt();
    const int eh = exportDialog->property("exportHeight").toInt();
    CHECK(ew >= 1 && ew <= 8192);
    CHECK(eh >= 1 && eh <= 8192);
    CHECK(eh == 8192);
    CHECK(ew == 1024);

    QMetaObject::invokeMethod(exportDialog, "close");
    QCoreApplication::processEvents();

    const QVariantMap pv = canvasItem->prepareExportPreview(0, 90, ew, eh, true, QColor(255, 255, 255));
    CHECK(pv.value(QStringLiteral("estimatedBytes")).toLongLong() > 0);
    CHECK(pv.value(QStringLiteral("previewUrl")).toString().startsWith(QStringLiteral("data:image/png;base64,")));

    golden::Canvas small(16, 128, {200, 100, 50, 255});
    golden_app::ExportOptions hugeRgba;
    hugeRgba.format = golden_app::ImageFormat::Png;
    hugeRgba.width = 8192;
    hugeRgba.height = 65536;
    hugeRgba.preserveTransparency = true;
    CHECK(golden_app::buildExportImage(small, hugeRgba).isNull());

    golden_app::ExportOptions hugeFlat = hugeRgba;
    hugeFlat.preserveTransparency = false;
    CHECK(golden_app::buildExportImage(small, hugeFlat).isNull());
}

void testB2CurveControlContinuousDrag(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(400, 300);
    canvasItem->resetView(950, 660);
    QCoreApplication::processEvents();

    const int curveTypes[3] = {
        static_cast<int>(golden::ShapeType::QuadraticCurve),
        static_cast<int>(golden::ShapeType::CubicCurve),
        static_cast<int>(golden::ShapeType::FivePointCurve)
    };

    for (int st : curveTypes) {
        canvasItem->setCurrentTool(GoldenCanvasItem::ShapeTool);
        canvasItem->setShapeType(st);
        CHECK(canvasItem->beginShapeBox(80, 80, 160, 100));
        QCoreApplication::processEvents();

        auto* handle = findVisual(window->contentItem(), QStringLiteral("curvePointHandle_1"));
        CHECK(handle != nullptr);
        QTRY_VERIFY_WITH_TIMEOUT(handle->isVisible() && handle->width() >= 8.0, 500);
        QPointer<QQuickItem> handleGuard(handle);

        const QVariantList ptsBefore = canvasItem->shapeControlPoints();
        CHECK(ptsBefore.size() >= 3);
        const QPointF p1Before = ptsBefore[1].toPointF();

        const QPoint startScene = handle->mapToScene(QPointF(handle->width() * 0.5, handle->height() * 0.5)).toPoint();
        QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, startScene);
        QCoreApplication::processEvents();
        for (int step = 1; step <= 4; ++step) {
            const QPoint nextScene = startScene + QPoint(step * 8, step * 5);
            QTest::mouseMove(window, nextScene);
            QCoreApplication::processEvents();
            CHECK(!handleGuard.isNull());
        }
        QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, startScene + QPoint(32, 20));
        QCoreApplication::processEvents();
        CHECK(!handleGuard.isNull());

        const QPointF p1After = canvasItem->shapeControlPoints()[1].toPointF();
        CHECK(p1After.x() > p1Before.x() + 15.0);
        CHECK(p1After.y() > p1Before.y() + 8.0);
        canvasItem->cancelActiveShape();
        QCoreApplication::processEvents();
    }
}

void testB3AndB8RecoveryOwnershipAndFloatingSnapshot() {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    const QString iniPath = tmpDir.filePath(QStringLiteral("p7a_rec.ini"));
    const QString recDir = tmpDir.filePath(QStringLiteral("recovery"));
    const QString cliImg = tmpDir.filePath(QStringLiteral("cli.png"));
    {
        QImage img(40, 40, QImage::Format_RGBA8888);
        img.fill(QColor(10, 20, 220, 255));
        CHECK(img.save(cliImg, "PNG"));
    }

    GoldenCanvasItem::setSettingsFileOverride(iniPath);
    GoldenCanvasItem::setRecoveryDirOverride(recDir);
    const QString recFile = QDir(recDir).filePath(QStringLiteral("autosave.ora"));

    // 1. Sessao 1 levanta uma selecao flutuante e grava snapshot de recuperacao
    {
        GoldenCanvasItem s1;
        s1.newDocument(100, 80);
        s1.setCurrentTool(GoldenCanvasItem::PixelPenTool);
        s1.setBrushSize(6);
        s1.setActiveColor(QColor(220, 30, 30, 255));
        s1.startStroke(20, 20);
        s1.endStroke();
        s1.setSelection(14, 14, 14, 14);
        s1.moveSelection(30, 10);
        CHECK(s1.hasFloatingSelection());
        CHECK(s1.saveRecoverySnapshot());
        CHECK(QFileInfo::exists(recFile));
    }

    // 2. B3: Fechar com RecoveryModal pendente nao apaga autosave.ora
    {
        GoldenCanvasItem s2;
        CHECK(s2.checkRecoverySession());
        CHECK(s2.hasRecoverySession());
        s2.clearRecoveryOnCleanExit();
        CHECK(QFileInfo::exists(recFile));
    }

    // 3. B8: Sessao CLI (sem checkRecoverySession) abre ficheiro e fecha sem apagar autosave.ora
    {
        GoldenCanvasItem sCli;
        CHECK(sCli.openFile(cliImg));
        sCli.clearRecoveryOnCleanExit();
        CHECK(QFileInfo::exists(recFile));
    }

    // 4. B8: Parsing de argumentos CLI com --screenshot e separador --
    CHECK(extractStartupFilePath({QStringLiteral("golden_paint"), QStringLiteral("--screenshot"),
                                  QStringLiteral("--foo"), QStringLiteral("--"), QStringLiteral("-arte.png")}) ==
          QStringLiteral("-arte.png"));
    CHECK(extractStartupFilePath({QStringLiteral("golden_paint"), QStringLiteral("--screenshot"),
                                  QStringLiteral("/tmp/out")}).isEmpty());

    // 5. B8: Restaurar recupera os pixeis flutuantes movidos para (50, 30)
    {
        GoldenCanvasItem s3;
        CHECK(s3.checkRecoverySession());
        CHECK(s3.restoreRecoverySession());
        CHECK(!QFileInfo::exists(recFile));
        const QColor movedPx = s3.pixelColor(50, 30);
        CHECK(movedPx.red() > 180 && movedPx.green() < 60 && movedPx.blue() < 60);

        // Apos restaurar, esta sessao detem o auto-save: openFile descarta snapshot obsoleto
        CHECK(s3.saveRecoverySnapshot());
        CHECK(QFileInfo::exists(recFile));
        CHECK(s3.openFile(cliImg));
        CHECK(!QFileInfo::exists(recFile));
    }
}

void testB4TabletStuckStrokeAndZeroPressure(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    canvasItem->newDocument(200, 140);
    canvasItem->resetView(950, 660);
    canvasItem->setCurrentTool(GoldenCanvasItem::GraphitePencilTool);
    canvasItem->setBrushSize(6);
    canvasItem->setActiveColor(QColor(0, 0, 0, 255));
    QCoreApplication::processEvents();

    QPointingDevice tabletDev(
        QStringLiteral("TestStylus"), 42, QInputDevice::DeviceType::Stylus,
        QPointingDevice::PointerType::Pen,
        QInputDevice::Capability::Position | QInputDevice::Capability::Pressure,
        1, 3);

    const QPointF pStart = canvasItem->mapToScene(QPointF(30, 30));
    const QPointF pMid = canvasItem->mapToScene(QPointF(60, 30));
    const QPointF pHover = canvasItem->mapToScene(QPointF(150, 100));

    // Press com pressao 0.0 nao deve saltar para 1.0
    QTabletEvent pressEv(QEvent::TabletPress, &tabletDev, pStart, pStart, 0.0, 0, 0, 0.0, 0.0, 0.0,
                         Qt::NoModifier, Qt::LeftButton, Qt::LeftButton);
    QCoreApplication::sendEvent(window, &pressEv);
    CHECK(canvasItem->lastPressure() <= 0.02);

    QTabletEvent moveEv1(QEvent::TabletMove, &tabletDev, pMid, pMid, 0.25, 0, 0, 0.0, 0.0, 0.0,
                         Qt::NoModifier, Qt::NoButton, Qt::LeftButton);
    QCoreApplication::sendEvent(window, &moveEv1);
    CHECK(std::abs(canvasItem->lastPressure() - 0.25) < 0.02);

    // Perda de foco a meio do traco encerra o traco (sem TabletRelease)
    QFocusEvent focusOut(QEvent::FocusOut, Qt::ActiveWindowFocusReason);
    QCoreApplication::sendEvent(window, &focusOut);

    const QColor beforeHover = canvasItem->pixelColor(150, 100);
    QTabletEvent hoverMove(QEvent::TabletMove, &tabletDev, pHover, pHover, 0.8, 0, 0, 0.0, 0.0, 0.0,
                           Qt::NoModifier, Qt::NoButton, Qt::NoButton);
    QCoreApplication::sendEvent(window, &hoverMove);
    CHECK(canvasItem->pixelColor(150, 100) == beforeHover);
}

void testB7PrintToPdfCommitsOverlayAndReportsErrors(GoldenCanvasItem* canvasItem) {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());

    canvasItem->newDocument(160, 100);
    canvasItem->setCurrentTool(GoldenCanvasItem::ShapeTool);
    canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
    canvasItem->setShapeHasFill(true);
    canvasItem->setShapeFillColor(QColor(220, 40, 40, 255));
    CHECK(canvasItem->beginShapeBox(20, 20, 80, 60));
    CHECK(canvasItem->shapeBoxActive());

    const QString pdfPath = tmpDir.filePath(QStringLiteral("out_7a.pdf"));
    CHECK(canvasItem->printToPdf(pdfPath));
    CHECK(!canvasItem->shapeBoxActive());
    CHECK(canvasItem->lastError().isEmpty());
    QFile f(pdfPath);
    CHECK(f.exists() && f.size() > 500);
    CHECK(f.open(QIODevice::ReadOnly));
    CHECK(f.read(5) == "%PDF-");
    f.close();

    CHECK(!canvasItem->printToPdf(QString()));
    CHECK(!canvasItem->lastError().isEmpty());
    canvasItem->clearError();
}

void testB9BaseBackgroundMaskIntegrity(GoldenCanvasItem* canvasItem) {
    // 1. cutSelection em Camada 0 opaca limpa para branco (255,255,255,255) e atualiza mascara
    canvasItem->newDocument(100, 100);
    CHECK(!canvasItem->canvasTransparent());
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(30);
    canvasItem->setActiveColor(QColor(220, 20, 20, 255));
    canvasItem->startStroke(50, 50);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(50, 50) == QColor(220, 20, 20, 255));

    canvasItem->setSelection(45, 45, 10, 10);
    canvasItem->cutSelection();
    CHECK(canvasItem->pixelColor(50, 50) == QColor(255, 255, 255, 255));
    canvasItem->setCanvasTransparent(true);
    CHECK(canvasItem->pixelColor(50, 50).alpha() == 0);
    CHECK(canvasItem->pixelColor(38, 50) == QColor(220, 20, 20, 255));

    // 2. Borracha e deleteSelection em Camada 0 transparente repoe mascara ao voltar a opaco
    canvasItem->setCurrentTool(GoldenCanvasItem::EraserTool);
    canvasItem->setEraserSize(8);
    canvasItem->startStroke(38, 50);
    canvasItem->endStroke();
    CHECK(canvasItem->pixelColor(38, 50).alpha() == 0);

    canvasItem->setSelection(56, 46, 6, 6);
    canvasItem->deleteSelection();
    CHECK(canvasItem->pixelColor(58, 48).alpha() == 0);

    canvasItem->setCanvasTransparent(false);
    CHECK(canvasItem->pixelColor(38, 50) == QColor(255, 255, 255, 255));
    CHECK(canvasItem->pixelColor(58, 48) == QColor(255, 255, 255, 255));

    // 3. applyActiveEffect + Ctrl+Z preserva mascara para Tela transparente
    canvasItem->newDocument(80, 80);
    CHECK(!canvasItem->canvasTransparent());
    canvasItem->setEffectPreset(15);
    canvasItem->setEffectIntensity(100);
    CHECK(canvasItem->applyActiveEffect());
    CHECK(canvasItem->pixelColor(40, 40) == QColor(0, 0, 0, 255));
    canvasItem->undo();
    CHECK(canvasItem->pixelColor(40, 40) == QColor(255, 255, 255, 255));
    canvasItem->setCanvasTransparent(true);
    CHECK(canvasItem->pixelColor(40, 40).alpha() == 0);
}

void testB11ToB15ModalsDnDHistoryBannerAndSuffix(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    GoldenCanvasItem::setSettingsFileOverride(tmpDir.filePath(QStringLiteral("b11_b15.ini")));
    GoldenCanvasItem::setRecoveryDirOverride(tmpDir.filePath(QStringLiteral("b11_b15_rec")));

    // B11: urlToLocalPath + bloqueio atrás de modal + fechar Menu no insert
    CHECK(canvasItem->urlToLocalPath(QStringLiteral("file:///tmp/minha%20arte.png")) ==
          QStringLiteral("/tmp/minha arte.png"));
    CHECK(canvasItem->urlToLocalPath(QStringLiteral("file://localhost/tmp/teste.ora")) ==
          QStringLiteral("/tmp/teste.ora"));

    const QString dropImg = tmpDir.filePath(QStringLiteral("drop%20ok.png"));
    {
        QImage img(24, 24, QImage::Format_RGBA8888);
        img.fill(QColor(20, 180, 220, 255));
        CHECK(img.save(dropImg, "PNG"));
    }

    canvasItem->newDocument(120, 100);
    auto* unsavedDlg = findVisual(window->contentItem(), QStringLiteral("dialogConfirmUnsaved"));
    auto* dropArea = findVisual(window->contentItem(), QStringLiteral("windowDropArea"));
    CHECK(unsavedDlg != nullptr && dropArea != nullptr);
    QMetaObject::invokeMethod(unsavedDlg, "open");
    QCoreApplication::processEvents();
    CHECK(!dropArea->isEnabled());
    QVariant dropRes;
    CHECK(QMetaObject::invokeMethod(window, "handleDroppedFile", Q_RETURN_ARG(QVariant, dropRes),
                                    Q_ARG(QVariant, QUrl::fromLocalFile(dropImg).toString())));
    CHECK(!dropRes.toBool());
    QMetaObject::invokeMethod(unsavedDlg, "close");
    QCoreApplication::processEvents();
    CHECK(dropArea->isEnabled());

    // Modificar + menu aberto -> largar imagem insere e fecha o menu
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(4);
    canvasItem->startStroke(10, 10);
    canvasItem->endStroke();
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    QVariant dropRes2;
    CHECK(QMetaObject::invokeMethod(window, "handleDroppedFile", Q_RETURN_ARG(QVariant, dropRes2),
                                    Q_ARG(QVariant, QUrl::fromLocalFile(dropImg).toString())));
    CHECK(dropRes2.toBool());
    CHECK(!window->property("menuOpen").toBool());
    CHECK(canvasItem->hasFloatingSelection());
    canvasItem->cancelFloatingSelection();

    // B12: Escape com RecoveryModal nao atravessa para historyBarOpen
    window->setProperty("historyBarOpen", true);
    CHECK(canvasItem->saveRecoverySnapshot());
    CHECK(canvasItem->checkRecoverySession());
    QCoreApplication::processEvents();
    auto* recoveryDlg = findVisual(window->contentItem(), QStringLiteral("recoveryDialog"));
    CHECK(recoveryDlg != nullptr && recoveryDlg->isVisible());
    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(recoveryDlg->isVisible());
    CHECK(window->property("historyBarOpen").toBool());
    canvasItem->discardRecoverySession();
    window->setProperty("historyBarOpen", false);
    QCoreApplication::processEvents();

    // B12: ConfirmFlattenModal falha em saveFile limpa pendingAction e pendingOpenPath
    auto* flattenDlg = findVisual(window->contentItem(), QStringLiteral("dialogConfirmFlatten"));
    CHECK(flattenDlg != nullptr);
    window->setProperty("pendingAction", QStringLiteral("close"));
    window->setProperty("pendingOpenPath", QStringLiteral("/tmp/old.ora"));
    flattenDlg->setProperty("targetPath", tmpDir.filePath(QStringLiteral("inexistente_dir/sub/falha.png")));
    QMetaObject::invokeMethod(flattenDlg, "open");
    QCoreApplication::processEvents();
    auto* btnConfirmFlatten = findVisual(flattenDlg, QStringLiteral("btnConfirmFlatten"));
    CHECK(btnConfirmFlatten != nullptr);
    clickVisual(window, btnConfirmFlatten);
    CHECK(window->property("pendingAction").toString().isEmpty());
    CHECK(window->property("pendingOpenPath").toString().isEmpty());
    canvasItem->clearError();

    // B13: historyPlaybackTimer para ao pintar + undo de resize cancela m_cropActive
    canvasItem->newDocument(120, 100);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(4);
    for (int i = 0; i < 6; ++i) {
        canvasItem->startStroke(15 + i * 15, 20);
        canvasItem->endStroke();
    }
    window->setProperty("historyBarOpen", true);
    auto* historyBar = findVisual(window->contentItem(), QStringLiteral("historyBar"));
    auto* btnPlay = findVisual(window->contentItem(), QStringLiteral("btnHistoryPlay"));
    auto* playbackTimer = window->findChild<QObject*>(QStringLiteral("historyPlaybackTimer"));
    CHECK(historyBar != nullptr && btnPlay != nullptr && playbackTimer != nullptr);
    QTRY_VERIFY_WITH_TIMEOUT(historyBar->isVisible() && historyBar->height() >= 30.0 &&
                             btnPlay->isVisible() && btnPlay->isEnabled() &&
                             btnPlay->width() >= 20.0 && btnPlay->height() >= 20.0 &&
                             btnPlay->x() > 20.0 &&
                             btnPlay->mapToScene(QPointF(0, 0)).y() >= 60.0, 2000);
    QCoreApplication::processEvents();
    clickVisual(window, btnPlay);
    CHECK(playbackTimer->property("running").toBool());

    const QPoint clickCanvas = canvasItem->mapToScene(QPointF(60, 50)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, clickCanvas);
    QCoreApplication::processEvents();
    CHECK(!playbackTimer->property("running").toBool());
    window->setProperty("historyBarOpen", false);

    canvasItem->resizeCanvas(200, 160);
    canvasItem->beginCrop();
    CHECK(canvasItem->cropActive());
    canvasItem->undo();
    CHECK(!canvasItem->cropActive());
    CHECK(canvasItem->canvasWidth() == 120 && canvasItem->canvasHeight() == 100);

    // B14: bannerError z > 100 (acima de MainMenuOverlay) e remove recente inexistente
    auto* bannerError = findVisual(window->contentItem(), QStringLiteral("bannerError"));
    CHECK(bannerError != nullptr);
    CHECK(bannerError->z() > 100.0);

    const QString ghostPath = tmpDir.filePath(QStringLiteral("ghost_recent.png"));
    {
        QImage g(16, 16, QImage::Format_RGBA8888);
        g.fill(Qt::green);
        CHECK(g.save(ghostPath, "PNG"));
    }
    canvasItem->addRecentFile(ghostPath);
    CHECK(canvasItem->recentFiles().contains(QFileInfo(ghostPath).absoluteFilePath()));
    CHECK(QFile::remove(ghostPath));
    CHECK(!canvasItem->openFile(ghostPath));
    CHECK(!canvasItem->lastError().isEmpty());
    CHECK(!canvasItem->recentFiles().contains(QFileInfo(ghostPath).absoluteFilePath()));
    canvasItem->clearError();

    // B15: applyDefaultSaveSuffix em nomes com ponto e sufixo vazio
    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/arte.v2"), QStringLiteral("OpenRaster (*.ora)"), QStringLiteral("projeto.ora")) ==
          QStringLiteral("/tmp/arte.v2.ora"));
    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/foto.2026"), QStringLiteral("Imagens PNG (*.png)"), QStringLiteral("imagem.png")) ==
          QStringLiteral("/tmp/foto.2026.png"));
    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/desenho."), QStringLiteral("OpenRaster (*.ora)"), QStringLiteral("projeto.ora")) ==
          QStringLiteral("/tmp/desenho.ora"));
    CHECK(DefaultFileDialogProvider::applyDefaultSaveSuffix(
              QStringLiteral("/tmp/desenho.png"), QStringLiteral("OpenRaster (*.ora)"), QStringLiteral("projeto.ora")) ==
          QStringLiteral("/tmp/desenho.png"));
}

} // namespace

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    g_prevHandler = qInstallMessageHandler(captureWarnings);

    QApplication app(argc, argv);
    setupGoldenPaintApplication(app);

    QTemporaryDir initTmp;
    CHECK(initTmp.isValid());
    GoldenCanvasItem::setSettingsFileOverride(initTmp.filePath(QStringLiteral("init.ini")));
    GoldenCanvasItem::setRecoveryDirOverride(initTmp.filePath(QStringLiteral("init_rec")));
    GoldenCanvasItem::setCustomStickersDirOverride(initTmp.filePath(QStringLiteral("init_stickers")));

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    CHECK(QTest::qWaitForWindowExposed(window));

    auto* canvasItem = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(canvasItem != nullptr);
    canvasItem->setLanguageChosen(true);
    QCoreApplication::processEvents();

    testB1ExportBoundsAndNullGuards(window, canvasItem);
    testB2CurveControlContinuousDrag(window, canvasItem);
    testB3AndB8RecoveryOwnershipAndFloatingSnapshot();
    testB4TabletStuckStrokeAndZeroPressure(window, canvasItem);
    testB7PrintToPdfCommitsOverlayAndReportsErrors(canvasItem);
    testB9BaseBackgroundMaskIntegrity(canvasItem);
    testB11ToB15ModalsDnDHistoryBannerAndSuffix(window, canvasItem);

    GoldenCanvasItem::setSettingsFileOverride(QString());
    GoldenCanvasItem::setRecoveryDirOverride(QString());
    GoldenCanvasItem::setCustomStickersDirOverride(QString());

    qInstallMessageHandler(g_prevHandler);
    if (!g_warnings.isEmpty()) {
        for (const QString& w : g_warnings) {
            std::cerr << "QML/Qt warning: " << w.toStdString() << "\n";
        }
    }
    CHECK(g_warnings.isEmpty());

    std::cout << "test_phase7a_critical_integrity: todos os testes do Lote 7A aprovados com 0 warnings\n";
    return 0;
}
