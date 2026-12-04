#include <QApplication>
#include <QClipboard>
#include <QFile>
#include <QImage>
#include <QMetaObject>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QStringList>
#include <QTemporaryDir>
#include <QTest>
#include <QUrl>
#include <iostream>

#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "file_dialog_provider.h"

namespace {

QStringList g_capturedWarnings;
QtMessageHandler g_prevHandler = nullptr;

void captureQmlWarnings(QtMsgType type, const QMessageLogContext& ctx, const QString& msg) {
    if (type == QtWarningMsg || type == QtCriticalMsg || type == QtFatalMsg) {
        if (!msg.contains(QStringLiteral("This plugin does not support"))) {
            g_capturedWarnings.append(msg);
        }
    }
    if (g_prevHandler) {
        g_prevHandler(type, ctx, msg);
    }
}

void clickItem(QQuickWindow* window, const char* objectName) {
    auto* item = window->findChild<QQuickItem*>(QString::fromLatin1(objectName));
    CHECK(item != nullptr);
    const QPoint center = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5)).toPoint();
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, center);
    QCoreApplication::processEvents();
}

} // namespace

int main(int argc, char* argv[]) {
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }

    g_prevHandler = qInstallMessageHandler(captureQmlWarnings);

    QApplication app(argc, argv);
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

    // 1. Reutilizacao de QSGTexture em pan e zoom (zero re-uploads sem alteracao de pixeis)
    {
        canvasItem->newDocument(200, 150);
        canvasItem->setPanX(80.0);
        canvasItem->setPanY(60.0);
        canvasItem->setZoom(1.0);
        QCoreApplication::processEvents();
        CHECK(!window->grabWindow().isNull());

        const uint64_t uploadsAfterInit = canvasItem->textureUploadCount();
        CHECK(uploadsAfterInit >= 1);

        canvasItem->setPanX(140.0);
        canvasItem->setPanY(110.0);
        canvasItem->panBy(-25.0, 18.0);
        QCoreApplication::processEvents();
        CHECK(!window->grabWindow().isNull());
        CHECK(canvasItem->textureUploadCount() == uploadsAfterInit);

        for (const qreal z : {2.0, 8.0, 0.5, 1.0}) {
            canvasItem->setZoom(z);
            QCoreApplication::processEvents();
            CHECK(!window->grabWindow().isNull());
            CHECK(canvasItem->textureUploadCount() == uploadsAfterInit);
        }

        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(2);
        canvasItem->setActiveColor(QColor(20, 40, 200, 255));
        canvasItem->startStroke(20.0, 20.0);
        canvasItem->endStroke();
        QCoreApplication::processEvents();
        CHECK(!window->grabWindow().isNull());
        CHECK(canvasItem->textureUploadCount() == uploadsAfterInit + 1);
    }

    // 2. Cache incremental de miniaturas por camada em layersList()
    {
        canvasItem->newDocument(80, 60);
        CHECK(canvasItem->addLayer(QStringLiteral("Camada 2")));
        CHECK(canvasItem->addLayer(QStringLiteral("Camada 3")));
        CHECK(canvasItem->addLayer(QStringLiteral("Camada 4")));
        CHECK(canvasItem->layerCount() == 4);

        CHECK(canvasItem->layersList().size() == 4);
        const uint64_t rendersAfterInit = canvasItem->thumbRenderCount();
        CHECK(rendersAfterInit >= 4);

        CHECK(canvasItem->layersList().size() == 4);
        CHECK(canvasItem->thumbRenderCount() == rendersAfterInit);

        CHECK(canvasItem->selectLayer(1));
        CHECK(canvasItem->renameLayer(1, QStringLiteral("Renomeada")));
        CHECK(canvasItem->setLayerVisibility(2, false));
        CHECK(canvasItem->setLayerBlendMode(2, static_cast<int>(golden::BlendMode::Multiply)));
        CHECK(canvasItem->layersList().size() == 4);
        CHECK(canvasItem->thumbRenderCount() == rendersAfterInit);

        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(2);
        canvasItem->setActiveColor(QColor(180, 40, 20, 255));
        canvasItem->startStroke(12.0, 12.0);
        canvasItem->endStroke();
        CHECK(canvasItem->layersList().size() == 4);
        CHECK(canvasItem->thumbRenderCount() == rendersAfterInit + 1);
    }

    // 3. Selecao flutuante: colar + mover sem destruir fundo + confirmar com Enter
    {
        QApplication::clipboard()->clear();
        canvasItem->newDocument(100, 100);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(10);

        canvasItem->setActiveColor(QColor(0, 0, 220, 255));
        canvasItem->startStroke(15.0, 15.0);
        canvasItem->endStroke();

        canvasItem->setActiveColor(QColor(220, 0, 0, 255));
        canvasItem->startStroke(50.0, 50.0);
        canvasItem->endStroke();

        CHECK(canvasItem->pixelColor(15, 15) == QColor(0, 0, 220, 255));
        CHECK(canvasItem->pixelColor(50, 50) == QColor(220, 0, 0, 255));

        canvasItem->setSelection(10, 10, 11, 11);
        canvasItem->copySelection();
        canvasItem->clearSelection();
        canvasItem->pasteSelection();
        CHECK(canvasItem->hasFloatingSelection());

        const QRect startRect = canvasItem->selectionRect();
        canvasItem->moveSelection(45 - startRect.x(), 45 - startRect.y());
        CHECK(canvasItem->pixelColor(50, 50) == QColor(0, 0, 220, 255));
        CHECK(canvasItem->layerStack().activeLayer().canvas().pixel(50, 50) == (golden::Color{220, 0, 0, 255}));

        canvasItem->moveSelection(30, 0);
        CHECK(canvasItem->pixelColor(50, 50) == QColor(220, 0, 0, 255));
        CHECK(canvasItem->pixelColor(80, 50) == QColor(0, 0, 220, 255));

        QTest::keyClick(window, Qt::Key_Return);
        QCoreApplication::processEvents();
        CHECK(!canvasItem->hasFloatingSelection());
        CHECK(canvasItem->layerStack().activeLayer().canvas().pixel(80, 50) == (golden::Color{0, 0, 220, 255}));
        CHECK(canvasItem->layerStack().activeLayer().canvas().pixel(50, 50) == (golden::Color{220, 0, 0, 255}));

        canvasItem->undo();
        CHECK(canvasItem->layerStack().activeLayer().canvas().pixel(80, 50) == (golden::Color{255, 255, 255, 255}));
        CHECK(canvasItem->layerStack().activeLayer().canvas().pixel(50, 50) == (golden::Color{220, 0, 0, 255}));
    }

    // 4. Expandir tela ao colar/inserir gera exatamente 1 passo no Undo
    {
        QTemporaryDir tmpDir;
        CHECK(tmpDir.isValid());
        const QString bigPng = tmpDir.path() + QStringLiteral("/grande.png");
        QImage bigImg(80, 60, QImage::Format_RGBA8888);
        bigImg.fill(QColor(0, 180, 220, 255));
        CHECK(bigImg.save(bigPng, "PNG"));

        canvasItem->newDocument(40, 30);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->setActiveColor(QColor(10, 190, 20, 255));
        canvasItem->startStroke(5.0, 5.0);
        canvasItem->endStroke();

        CHECK(canvasItem->insertImageAsSelection(bigPng, 800.0, 600.0));
        CHECK(canvasItem->canvasWidth() == 80);
        CHECK(canvasItem->canvasHeight() == 60);
        CHECK(canvasItem->hasFloatingSelection());

        canvasItem->undo();
        CHECK(!canvasItem->hasFloatingSelection());
        CHECK(canvasItem->canvasWidth() == 40);
        CHECK(canvasItem->canvasHeight() == 30);
        CHECK(canvasItem->pixelColor(5, 5) == QColor(10, 190, 20, 255));

        CHECK(canvasItem->insertImageAsSelection(bigPng, 800.0, 600.0));
        CHECK(canvasItem->canvasWidth() == 80);
        CHECK(canvasItem->canvasHeight() == 60);
        canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
        CHECK(!canvasItem->hasFloatingSelection());
        CHECK(canvasItem->pixelColor(70, 50) == QColor(0, 180, 220, 255));

        canvasItem->undo();
        CHECK(canvasItem->canvasWidth() == 40);
        CHECK(canvasItem->canvasHeight() == 30);
        CHECK(canvasItem->pixelColor(5, 5) == QColor(10, 190, 20, 255));
    }

    // 5. Colar da area de transferencia do sistema nao reutiliza m_clipboardMasked de laco anterior
    {
        canvasItem->newDocument(80, 80);
        canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
        canvasItem->setActiveColor(QColor(200, 0, 0, 255));
        canvasItem->startStroke(1.0, 1.0);

        const QVariantList poly = {QPoint(10, 10), QPoint(30, 10), QPoint(30, 30), QPoint(10, 30)};
        CHECK(canvasItem->setLassoSelection(poly));
        canvasItem->copySelection();
        canvasItem->clearSelection();

        QImage semi(20, 20, QImage::Format_RGBA8888);
        semi.fill(QColor(0, 200, 0, 128));
        QApplication::clipboard()->setImage(semi);

        canvasItem->pasteSelection();
        CHECK(canvasItem->hasFloatingSelection());
        const QPoint probe = canvasItem->selectionRect().center();
        CHECK(canvasItem->commitFloatingSelection());

        const QColor blended = canvasItem->pixelColor(probe.x(), probe.y());
        CHECK(blended.alpha() == 255);
        CHECK(blended.red() > 70 && blended.red() < 130);
        CHECK(blended.green() > 70 && blended.green() < 130);

        QApplication::clipboard()->clear();
    }

    // 6. LassoTool::continueStroke mostra pre-visualizacao ao arrastar selecao de laco
    {
        canvasItem->newDocument(100, 100);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(3);
        canvasItem->setActiveColor(QColor(0, 80, 220, 255));
        canvasItem->startStroke(20.0, 20.0);
        canvasItem->endStroke();

        canvasItem->setCurrentTool(GoldenCanvasItem::LassoTool);
        const QVariantList poly = {QPoint(10, 10), QPoint(30, 10), QPoint(30, 30), QPoint(10, 30)};
        CHECK(canvasItem->setLassoSelection(poly));

        canvasItem->startStroke(20.0, 20.0);
        canvasItem->continueStroke(40.0, 35.0);
        CHECK(canvasItem->hasFloatingSelection());
        CHECK(canvasItem->selectionRect().topLeft() == QPoint(30, 25));
        CHECK(!canvasItem->lassoPolygon().empty());
        CHECK(canvasItem->lassoPolygon().front().x == 30 && canvasItem->lassoPolygon().front().y == 25);
        CHECK(canvasItem->pixelColor(40, 35) == QColor(0, 80, 220, 255));
        CHECK(canvasItem->layerStack().activeLayer().canvas().pixel(40, 35) == (golden::Color{255, 255, 255, 255}));

        canvasItem->endStroke();
        CHECK(canvasItem->hasFloatingSelection());
        canvasItem->startStroke(90.0, 90.0);
        canvasItem->endStroke();
        CHECK(!canvasItem->hasFloatingSelection());
        CHECK(canvasItem->layerStack().activeLayer().canvas().pixel(40, 35) == (golden::Color{0, 80, 220, 255}));
    }

    // 7. Undo de selecao guarda sub-retangulo (mantem historico longo sem estourar limite de memoria)
    {
        canvasItem->newDocument(500, 500);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->setActiveColor(QColor(40, 40, 40, 255));
        for (int i = 0; i < 140; ++i) {
            const int x = 10 + (i % 40) * 10;
            const int y = 10 + (i / 40) * 10;
            canvasItem->startStroke(x, y);
            canvasItem->endStroke();
            canvasItem->setSelection(x - 2, y - 2, 6, 6);
            canvasItem->deleteSelection();
        }
        CHECK(canvasItem->historyCount() >= 250);
    }

    // 8. Erros expostos na UI, normalizacao file:// em saveFile(.ora), limite 64 camadas e aviso de achatamento
    {
        QTemporaryDir tmpDir;
        CHECK(tmpDir.isValid());

        auto* bannerError = window->findChild<QQuickItem*>(QStringLiteral("bannerError"));
        CHECK(bannerError != nullptr);
        CHECK(!bannerError->isVisible());

        CHECK(!canvasItem->openFile(tmpDir.path() + QStringLiteral("/inexistente.ora")));
        QCoreApplication::processEvents();
        CHECK(!canvasItem->lastError().isEmpty());
        CHECK(bannerError->isVisible());

        clickItem(window, "btnDismissError");
        CHECK(canvasItem->lastError().isEmpty());
        CHECK(!bannerError->isVisible());

        canvasItem->newDocument(64, 48);
        CHECK(canvasItem->addLayer(QStringLiteral("Topo")));
        const QString oraPath = tmpDir.path() + QStringLiteral("/via_file_url.ora");
        CHECK(canvasItem->saveFile(QUrl::fromLocalFile(oraPath).toString()));
        CHECK(QFile::exists(oraPath));
        CHECK(canvasItem->currentFilePath() == oraPath);

        auto mock = std::make_shared<MockFileDialogProvider>();
        mock->nextSaveFile = tmpDir.path() + QStringLiteral("/exportar_achatado.png");
        GoldenCanvasItem::setFileDialogProvider(mock);

        auto* dialogFlatten = window->findChild<QQuickItem*>(QStringLiteral("dialogConfirmFlatten"));
        CHECK(dialogFlatten != nullptr);
        CHECK(!dialogFlatten->isVisible());

        QVariant res;
        CHECK(QMetaObject::invokeMethod(window, "triggerSaveAs", Q_RETURN_ARG(QVariant, res)));
        QCoreApplication::processEvents();
        CHECK(dialogFlatten->isVisible());
        clickItem(window, "btnCancelFlatten");
        CHECK(!dialogFlatten->isVisible());
        GoldenCanvasItem::setFileDialogProvider(nullptr);

        while (canvasItem->layerCount() < 64) {
            CHECK(canvasItem->addLayer());
        }
        CHECK(!canvasItem->addLayer());
        CHECK(!canvasItem->lastError().isEmpty());
        canvasItem->clearError();
    }

    qInstallMessageHandler(g_prevHandler);
    if (!g_capturedWarnings.isEmpty()) {
        for (const QString& w : g_capturedWarnings) {
            std::cerr << "QML/Qt warning capturado: " << w.toStdString() << "\n";
        }
    }
    CHECK(g_capturedWarnings.isEmpty());

    std::cout << "test_phase3a_app: todos os criterios da Fase 3A e 0 warnings QML validados\n";
    return 0;
}
