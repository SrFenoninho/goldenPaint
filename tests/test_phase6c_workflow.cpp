#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "file_dialog_provider.h"
#include "image_io.h"

#include <QApplication>
#include <QDir>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QImageWriter>
#include <QMimeData>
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

void testExportOptionsAndPrintPdf(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());

    canvasItem->newDocument(200, 100);
    canvasItem->setCanvasTransparent(true);
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(20);
    canvasItem->setActiveColor(QColor(220, 30, 40, 255));
    canvasItem->startStroke(40, 50);
    canvasItem->continueStroke(70, 50);
    canvasItem->endStroke();
    // Adicionar gradiente/ruido para testar compressao JPEG/WebP
    for (int y = 5; y < 95; y += 3) {
        canvasItem->setActiveColor(QColor((y * 7) % 255, (y * 13) % 255, (y * 19) % 255, 255));
        canvasItem->setBrushSize(2);
        canvasItem->startStroke(10 + (y % 70), y);
        canvasItem->endStroke();
    }

    // 1. Pre-visualizacao e estimativa de tamanho
    const QVariantMap pv = canvasItem->prepareExportPreview(0, 90, 100, 50, true, QColor(255, 255, 255));
    CHECK(pv.value(QStringLiteral("previewUrl")).toString().startsWith(QStringLiteral("data:image/png;base64,")));
    CHECK(pv.value(QStringLiteral("estimatedBytes")).toLongLong() > 0);

    // 2. Exportar PNG redimensionado mantendo transparencia
    const QString pngAlphaPath = tmpDir.filePath(QStringLiteral("out_alpha.png"));
    CHECK(canvasItem->exportImage(pngAlphaPath, 0, 90, 100, 50, true, QColor(255, 255, 255)));
    QImage loadedAlpha(pngAlphaPath);
    CHECK(!loadedAlpha.isNull());
    CHECK(loadedAlpha.width() == 100 && loadedAlpha.height() == 50);
    CHECK(loadedAlpha.pixelColor(95, 25).alpha() == 0);

    // 3. Exportar PNG redimensionado achatando transparencia sobre cor personalizada #104080
    const QString pngFlatPath = tmpDir.filePath(QStringLiteral("out_flat.png"));
    CHECK(canvasItem->exportImage(pngFlatPath, 0, 90, 100, 50, false, QColor(0x10, 0x40, 0x80)));
    QImage loadedFlat(pngFlatPath);
    CHECK(!loadedFlat.isNull());
    CHECK(loadedFlat.width() == 100 && loadedFlat.height() == 50);
    CHECK(loadedFlat.pixelColor(95, 25) == QColor(0x10, 0x40, 0x80, 255));

    // 4. Exportar JPEG com qualidade baixa vs alta e achatamento sobre fundo personalizado
    const QString jpgLow = tmpDir.filePath(QStringLiteral("out_low.jpg"));
    const QString jpgHigh = tmpDir.filePath(QStringLiteral("out_high.jpg"));
    CHECK(canvasItem->exportImage(jpgLow, 1, 15, 200, 100, false, QColor(0x20, 0x90, 0x40)));
    CHECK(canvasItem->exportImage(jpgHigh, 1, 98, 200, 100, false, QColor(0x20, 0x90, 0x40)));
    CHECK(QFileInfo(jpgLow).size() > 0);
    CHECK(QFileInfo(jpgHigh).size() > QFileInfo(jpgLow).size());
    QImage loadedJpg(jpgHigh);
    CHECK(!loadedJpg.isNull() && loadedJpg.width() == 200 && loadedJpg.height() == 100);
    const QColor jpgBg = loadedJpg.pixelColor(190, 50);
    CHECK(std::abs(jpgBg.red() - 0x20) <= 6 && std::abs(jpgBg.green() - 0x90) <= 6 && std::abs(jpgBg.blue() - 0x40) <= 6);

    // 5. Exportar WebP se suportado pelo Qt local
    if (QImageWriter::supportedImageFormats().contains("webp")) {
        const QString webpLow = tmpDir.filePath(QStringLiteral("out_low.webp"));
        const QString webpHigh = tmpDir.filePath(QStringLiteral("out_high.webp"));
        CHECK(canvasItem->exportImage(webpLow, 2, 20, 200, 100, true, QColor(255, 255, 255)));
        CHECK(canvasItem->exportImage(webpHigh, 2, 95, 200, 100, true, QColor(255, 255, 255)));
        CHECK(QFileInfo(webpLow).size() > 0 && QFileInfo(webpHigh).size() > 0);
    }

    // 6. ExportDialogModal via atalho Ctrl+Shift+E + redimensionamento proporcional + exportacao
    auto mockProv = std::make_shared<MockFileDialogProvider>();
    const QString modalExportPath = tmpDir.filePath(QStringLiteral("from_modal.png"));
    mockProv->nextSaveFile = modalExportPath;
    GoldenCanvasItem::setFileDialogProvider(mockProv);

    QTest::keyClick(window, Qt::Key_E, Qt::ControlModifier | Qt::ShiftModifier);
    QCoreApplication::processEvents();
    auto* exportDialog = findVisual(window->contentItem(), QStringLiteral("exportDialog"));
    CHECK(exportDialog != nullptr && exportDialog->isVisible());
    exportDialog->setProperty("exportWidth", 120);
    exportDialog->setProperty("exportHeight", 60);
    auto* btnConfirmExport = findVisual(window->contentItem(), QStringLiteral("btnConfirmExport"));
    clickVisual(window, btnConfirmExport);
    CHECK(!exportDialog->isVisible());
    QImage modalOut(modalExportPath);
    CHECK(!modalOut.isNull() && modalOut.width() == 120 && modalOut.height() == 60);
    GoldenCanvasItem::setFileDialogProvider(nullptr);

    // 7. Impressao via Qt6::PrintSupport (saida PDF valida)
    const QString pdfPath = tmpDir.filePath(QStringLiteral("print_check.pdf"));
    CHECK(canvasItem->printToPdf(pdfPath));
    QFile pdfFile(pdfPath);
    CHECK(pdfFile.open(QIODevice::ReadOnly));
    CHECK(pdfFile.read(5) == "%PDF-");
    CHECK(pdfFile.size() > 500);
}

void testSettingsPersistencePaletteAndRecents(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    const QString iniPath = tmpDir.filePath(QStringLiteral("golden_test_settings.ini"));
    const QString recDir = tmpDir.filePath(QStringLiteral("recovery_settings"));
    GoldenCanvasItem::setSettingsFileOverride(iniPath);
    GoldenCanvasItem::setRecoveryDirOverride(recDir);

    const QString sampleImgPath = tmpDir.filePath(QStringLiteral("recent_sample.png"));
    {
        QImage img(40, 30, QImage::Format_RGBA8888);
        img.fill(QColor(10, 120, 230, 255));
        CHECK(img.save(sampleImgPath, "PNG"));
    }

    {
        GoldenCanvasItem writer;
        writer.addColorToPalette(QColor(0x12, 0x34, 0x56));
        writer.setDefaultCanvasWidth(640);
        writer.setDefaultCanvasHeight(480);
        writer.setDefaultCanvasTransparent(true);
        writer.setShowPixelGridSetting(false);
        writer.setAutoSaveIntervalSec(120);
        CHECK(writer.openFile(sampleImgPath));
        CHECK(writer.recentFiles().contains(QFileInfo(sampleImgPath).absoluteFilePath()));
    }

    // Nova instancia recarrega paleta personalizada, recentes e definicoes do ficheiro QSettings
    {
        GoldenCanvasItem reader;
        bool hasCustomColor = false;
        for (const QVariant& v : reader.paletteColors()) {
            if (v.toString().compare(QStringLiteral("#123456"), Qt::CaseInsensitive) == 0) {
                hasCustomColor = true;
            }
        }
        CHECK(hasCustomColor);
        CHECK(reader.recentFiles().contains(QFileInfo(sampleImgPath).absoluteFilePath()));
        CHECK(reader.defaultCanvasWidth() == 640);
        CHECK(reader.defaultCanvasHeight() == 480);
        CHECK(reader.defaultCanvasTransparent());
        CHECK(!reader.showPixelGridSetting());
        CHECK(reader.autoSaveIntervalSec() == 120);
        CHECK(reader.canvasWidth() == 640 && reader.canvasHeight() == 480);
        CHECK(reader.canvasTransparent());
        reader.setZoom(16.0);
        CHECK(!reader.pixelGridVisible());
    }

    // Modal de Definicoes na UI
    window->setProperty("menuOpen", true);
    QCoreApplication::processEvents();
    auto* btnMenuSettings = findVisual(window->contentItem(), QStringLiteral("btnMenuSettings"));
    CHECK(btnMenuSettings != nullptr && btnMenuSettings->isVisible());
    clickVisual(window, btnMenuSettings);
    auto* settingsDialog = findVisual(window->contentItem(), QStringLiteral("settingsDialog"));
    CHECK(settingsDialog != nullptr && settingsDialog->isVisible());
    auto* btnCancelSettings = findVisual(window->contentItem(), QStringLiteral("btnCancelSettings"));
    clickVisual(window, btnCancelSettings);
    CHECK(!settingsDialog->isVisible());

    canvasItem->resetDefaultSettings();
}

void testAutoSaveAndCrashRecovery() {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    const QString iniPath = tmpDir.filePath(QStringLiteral("recovery_settings.ini"));
    const QString recDir = tmpDir.filePath(QStringLiteral("recovery"));
    GoldenCanvasItem::setSettingsFileOverride(iniPath);
    GoldenCanvasItem::setRecoveryDirOverride(recDir);

    // 1. Sem modificacoes -> auto-save nao escreve ficheiro de recuperacao
    {
        GoldenCanvasItem session1;
        session1.newDocument(120, 90);
        CHECK(!session1.isModified());
        CHECK(!session1.saveRecoverySnapshot());
        CHECK(!QFileInfo::exists(QDir(recDir).filePath(QStringLiteral("autosave.ora"))));

        // Pintar pixel verde -> grava snapshot de recuperacao
        session1.setCurrentTool(GoldenCanvasItem::PixelPenTool);
        session1.setBrushSize(6);
        session1.setActiveColor(QColor(20, 200, 60, 255));
        session1.startStroke(50, 45);
        session1.endStroke();
        CHECK(session1.isModified());
        CHECK(session1.saveRecoverySnapshot());
        CHECK(QFileInfo::exists(QDir(recDir).filePath(QStringLiteral("autosave.ora"))));
    }

    // 2. Simular reinicio apos crash: deteta e restaura a sessao
    {
        GoldenCanvasItem session2;
        CHECK(session2.checkRecoverySession());
        CHECK(session2.hasRecoverySession());
        CHECK(session2.restoreRecoverySession());
        CHECK(!session2.hasRecoverySession());
        CHECK(session2.canvasWidth() == 120 && session2.canvasHeight() == 90);
        CHECK(session2.pixelColor(50, 45) == QColor(20, 200, 60, 255));
        CHECK(session2.currentFilePath().isEmpty());
        CHECK(session2.isModified());
        CHECK(!QFileInfo::exists(QDir(recDir).filePath(QStringLiteral("autosave.ora"))));

        // 3. Fecho limpo remove qualquer auto-save pendente
        CHECK(session2.saveRecoverySnapshot());
        CHECK(QFileInfo::exists(QDir(recDir).filePath(QStringLiteral("autosave.ora"))));
        session2.clearRecoveryOnCleanExit();
        CHECK(!QFileInfo::exists(QDir(recDir).filePath(QStringLiteral("autosave.ora"))));
    }

    {
        GoldenCanvasItem session3;
        CHECK(!session3.checkRecoverySession());
        CHECK(!session3.hasRecoverySession());
    }
}

void testProductivityDropPanelStatusHistoryAndTablet(QQuickWindow* window, GoldenCanvasItem* canvasItem) {
    QTemporaryDir tmpDir;
    CHECK(tmpDir.isValid());
    GoldenCanvasItem::setSettingsFileOverride(tmpDir.filePath(QStringLiteral("ui_settings.ini")));
    GoldenCanvasItem::setRecoveryDirOverride(tmpDir.filePath(QStringLiteral("ui_recovery")));

    // 1. Drag-and-Drop: tela limpa abre imagem; tela modificada insere como selecao flutuante
    const QString dropImg1 = tmpDir.filePath(QStringLiteral("drop1.png"));
    const QString dropImg2 = tmpDir.filePath(QStringLiteral("drop2.png"));
    {
        QImage i1(64, 48, QImage::Format_RGBA8888);
        i1.fill(QColor(240, 180, 20, 255));
        CHECK(i1.save(dropImg1, "PNG"));

        QImage i2(20, 20, QImage::Format_RGBA8888);
        i2.fill(QColor(30, 60, 240, 255));
        CHECK(i2.save(dropImg2, "PNG"));
    }

    canvasItem->newDocument(200, 150);
    CHECK(!canvasItem->isModified());
    QVariant ok1;
    CHECK(QMetaObject::invokeMethod(window, "handleDroppedFile", Q_RETURN_ARG(QVariant, ok1),
                                    Q_ARG(QVariant, QUrl::fromLocalFile(dropImg1).toString())));
    CHECK(ok1.toBool());
    CHECK(canvasItem->canvasWidth() == 64 && canvasItem->canvasHeight() == 48);
    CHECK(canvasItem->pixelColor(10, 10) == QColor(240, 180, 20, 255));

    // Modificar tela e largar segunda imagem -> insere como selecao flutuante
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(2);
    canvasItem->setActiveColor(QColor(255, 0, 0, 255));
    canvasItem->startStroke(5, 5);
    canvasItem->endStroke();
    CHECK(canvasItem->isModified());

    QVariant ok2;
    CHECK(QMetaObject::invokeMethod(window, "handleDroppedFile", Q_RETURN_ARG(QVariant, ok2),
                                    Q_ARG(QVariant, dropImg2)));
    CHECK(ok2.toBool());
    CHECK(canvasItem->hasFloatingSelection());
    CHECK(canvasItem->selectionRect().width() == 20 && canvasItem->selectionRect().height() == 20);
    canvasItem->cancelFloatingSelection();

    // 2. Recolher / expandir painel lateral com atalho Tab e botao discreto
    auto* sidePanel = findVisual(window->contentItem(), QStringLiteral("sidePanel"));
    auto* workspace = findVisual(window->contentItem(), QStringLiteral("workspace"));
    auto* btnToggleSidePanel = findVisual(window->contentItem(), QStringLiteral("btnToggleSidePanel"));
    CHECK(sidePanel != nullptr && workspace != nullptr && btnToggleSidePanel != nullptr);
    CHECK(sidePanel->isVisible());
    const qreal widthExpanded = workspace->width();
    const qreal panExpanded = canvasItem->panX();

    QTest::keyClick(window, Qt::Key_Tab);
    QTRY_VERIFY_WITH_TIMEOUT(!sidePanel->isVisible() && workspace->width() > widthExpanded + 250.0, 500);
    const qreal panCollapsed = canvasItem->panX();
    CHECK(std::abs((panCollapsed - panExpanded) - (workspace->width() - widthExpanded) * 0.5) <= 2.0);

    QTest::keyClick(window, Qt::Key_Tab);
    QTRY_VERIFY_WITH_TIMEOUT(sidePanel->isVisible() && std::abs(workspace->width() - widthExpanded) <= 2.0, 500);
    CHECK(std::abs(canvasItem->panX() - panExpanded) <= 2.0);

    clickVisual(window, btnToggleSidePanel);
    QTRY_VERIFY_WITH_TIMEOUT(!sidePanel->isVisible() && workspace->width() > widthExpanded + 250.0, 500);
    clickVisual(window, btnToggleSidePanel);
    QTRY_VERIFY_WITH_TIMEOUT(sidePanel->isVisible() && std::abs(workspace->width() - widthExpanded) <= 2.0, 500);

    // 3. Barra de estado (coordenadas, dimensoes, camada ativa)
    canvasItem->newDocument(200, 150);
    QCoreApplication::processEvents();
    auto* statusBar = findVisual(window->contentItem(), QStringLiteral("statusBar"));
    auto* lblCoords = findVisual(window->contentItem(), QStringLiteral("lblStatusCoords"));
    auto* lblDims = findVisual(window->contentItem(), QStringLiteral("lblStatusDimensions"));
    auto* lblLayer = findVisual(window->contentItem(), QStringLiteral("lblStatusLayer"));
    CHECK(statusBar != nullptr && statusBar->isVisible());
    CHECK(lblCoords != nullptr && lblDims != nullptr && lblLayer != nullptr);
    CHECK(lblDims->property("text").toString().contains(QStringLiteral("200 × 150 px")));
    CHECK(lblLayer->property("text").toString().contains(canvasItem->activeLayerName()));

    canvasItem->updateHoverPixel(42.0, 77.0);
    QCoreApplication::processEvents();
    CHECK(lblCoords->property("text").toString() == QStringLiteral("42, 77 px"));

    // 4. Reproducao do historico (Play/Pause)
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setBrushSize(4);
    canvasItem->setActiveColor(QColor(200, 20, 20, 255));
    canvasItem->startStroke(20, 20);
    canvasItem->endStroke();
    canvasItem->startStroke(40, 20);
    canvasItem->endStroke();
    canvasItem->startStroke(60, 20);
    canvasItem->endStroke();
    CHECK(canvasItem->historyCount() == 3 && canvasItem->historyIndex() == 3);

    window->setProperty("historyBarOpen", true);
    auto* btnPlay = findVisual(window->contentItem(), QStringLiteral("btnHistoryPlay"));
    CHECK(btnPlay != nullptr);
    QTRY_VERIFY_WITH_TIMEOUT(btnPlay->isVisible() && btnPlay->isEnabled() &&
                             btnPlay->width() >= 20.0 && btnPlay->height() >= 20.0 &&
                             btnPlay->mapToScene(QPointF(0, 0)).y() >= 60.0, 500);
    clickVisual(window, btnPlay);
    // Rebobinou para 0 e iniciou reproducao automatica
    CHECK(canvasItem->historyIndex() == 0);
    QTRY_VERIFY_WITH_TIMEOUT(canvasItem->historyIndex() == 3, 2500);
    window->setProperty("historyBarOpen", false);
    QCoreApplication::processEvents();

    // 5. Pressao de mesa digitalizadora (baixa pressao vs pressao total)
    canvasItem->newDocument(140, 80);
    canvasItem->setCurrentTool(GoldenCanvasItem::GraphitePencilTool);
    canvasItem->setBrushSize(12);
    canvasItem->setBrushOpacity(100);
    canvasItem->setActiveColor(QColor(0, 0, 0, 255));

    // Traco com pressao baixa (0.15) em y=20
    canvasItem->startStroke(20, 20, 0.15);
    canvasItem->continueStroke(100, 20, 0.15);
    canvasItem->endStroke();
    CHECK(std::abs(canvasItem->lastPressure() - 0.15) < 0.01);

    // Traco com pressao total (1.0) em y=55
    canvasItem->startStroke(20, 55, 1.0);
    canvasItem->continueStroke(100, 55, 1.0);
    canvasItem->endStroke();
    CHECK(std::abs(canvasItem->lastPressure() - 1.0) < 0.01);

    long darkLow = 0;
    long darkHigh = 0;
    for (int x = 20; x <= 100; ++x) {
        for (int dy = -10; dy <= 10; ++dy) {
            darkLow += 255 - canvasItem->pixelColor(x, 20 + dy).red();
            darkHigh += 255 - canvasItem->pixelColor(x, 55 + dy).red();
        }
    }
    CHECK(darkLow > 0);
    CHECK(darkHigh > darkLow);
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

    testExportOptionsAndPrintPdf(window, canvasItem);
    testSettingsPersistencePaletteAndRecents(window, canvasItem);
    testAutoSaveAndCrashRecovery();
    testProductivityDropPanelStatusHistoryAndTablet(window, canvasItem);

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

    std::cout << "test_phase6c_workflow: todos os testes da Fase 6C aprovados com 0 warnings\n";
    return 0;
}
