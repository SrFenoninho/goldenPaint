#include <QApplication>
#include <QFile>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QStringList>
#include <QTemporaryDir>
#include <QTest>
#include <iostream>

#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"
#include "file_dialog_provider.h"
#include "ora_io.h"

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

int countBlueSelectionPixels(const QImage& grab, const QRect& region) {
    const QRect bounds = region.intersected(grab.rect());
    int count = 0;
    for (int y = bounds.top(); y <= bounds.bottom(); ++y) {
        for (int x = bounds.left(); x <= bounds.right(); ++x) {
            const QColor c = grab.pixelColor(x, y);
            if (c.blue() > 150 && c.red() < 80) {
                ++count;
            }
        }
    }
    return count;
}

int countWhitePixels(const QImage& grab, const QRect& region) {
    const QRect bounds = region.intersected(grab.rect());
    int count = 0;
    for (int y = bounds.top(); y <= bounds.bottom(); ++y) {
        for (int x = bounds.left(); x <= bounds.right(); ++x) {
            const QColor c = grab.pixelColor(x, y);
            if (c.red() > 210 && c.green() > 210 && c.blue() > 210) {
                ++count;
            }
        }
    }
    return count;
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

    // C1: Selecao retangular e laco visiveis no framebuffer real (grabWindow)
    {
        canvasItem->newDocument(400, 300);
        canvasItem->setPanX(80.0);
        canvasItem->setPanY(60.0);
        canvasItem->setZoom(1.0);
        canvasItem->setSelection(50, 40, 120, 80);
        QCoreApplication::processEvents();

        const QImage grabWhite = window->grabWindow();
        CHECK(!grabWhite.isNull());
        const qreal dpr = window->devicePixelRatio();
        const QPointF tl = canvasItem->mapToScene(QPointF(50.0, 40.0));
        const QPointF br = canvasItem->mapToScene(QPointF(170.0, 120.0));
        const QRect topEdge(qRound(tl.x() * dpr) - 6, qRound(tl.y() * dpr) - 6,
                            qRound((br.x() - tl.x()) * dpr) + 12, 12);
        CHECK(countBlueSelectionPixels(grabWhite, topEdge) >= 20);

        canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
        canvasItem->setActiveColor(QColor(0, 0, 0, 255));
        canvasItem->startStroke(10.0, 10.0);
        canvasItem->setSelection(50, 40, 120, 80);
        QCoreApplication::processEvents();

        const QImage grabBlack = window->grabWindow();
        CHECK(countWhitePixels(grabBlack, topEdge) >= 20);
        CHECK(countBlueSelectionPixels(grabBlack, topEdge) >= 20);

        canvasItem->newDocument(400, 300);
        canvasItem->setPanX(80.0);
        canvasItem->setPanY(60.0);
        canvasItem->setZoom(1.0);
        const QVariantList poly = {
            QPoint(60, 60), QPoint(180, 60), QPoint(180, 160), QPoint(60, 160)
        };
        CHECK(canvasItem->setLassoSelection(poly));
        QCoreApplication::processEvents();

        const QImage grabLasso = window->grabWindow();
        const QPointF ltl = canvasItem->mapToScene(QPointF(60.0, 60.0));
        const QPointF lbr = canvasItem->mapToScene(QPointF(180.0, 60.0));
        const QRect lassoTop(qRound(ltl.x() * dpr) - 6, qRound(ltl.y() * dpr) - 6,
                             qRound((lbr.x() - ltl.x()) * dpr) + 12, 12);
        CHECK(countBlueSelectionPixels(grabLasso, lassoTop) >= 20);

        canvasItem->clearSelection();
        canvasItem->setCurrentTool(GoldenCanvasItem::LassoTool);
        canvasItem->startStroke(70.0, 90.0);
        canvasItem->continueStroke(190.0, 90.0);
        QCoreApplication::processEvents();

        const QImage grabLiveLasso = window->grabWindow();
        const QPointF p0 = canvasItem->mapToScene(QPointF(70.0, 90.0));
        const QPointF p1 = canvasItem->mapToScene(QPointF(190.0, 90.0));
        const QRect liveStrip(qRound(p0.x() * dpr) - 4, qRound(p0.y() * dpr) - 6,
                              qRound((p1.x() - p0.x()) * dpr) + 8, 12);
        CHECK(countBlueSelectionPixels(grabLiveLasso, liveStrip) >= 20);
        canvasItem->endStroke();
        canvasItem->clearSelection();
    }

    // C4: layersList expoe "Diferenca" para BlendMode::Difference
    {
        canvasItem->newDocument(64, 64);
        CHECK(canvasItem->addLayer(QStringLiteral("Camada Diff")));
        CHECK(canvasItem->setLayerBlendMode(1, static_cast<int>(golden::BlendMode::Difference)));
        const QVariantList list = canvasItem->layersList();
        CHECK(list.size() == 2);
        const QVariantMap topLayer = list.first().toMap();
        CHECK(topLayer.value(QStringLiteral("blendMode")).toInt() == static_cast<int>(golden::BlendMode::Difference));
        CHECK(topLayer.value(QStringLiteral("blendModeName")).toString() == QStringLiteral("Difference"));
    }

    // C5: textStrike funcional em TextPanel.qml e GoldenCanvasItem sem warnings QML
    {
        window->setProperty("activeTab", 3);
        canvasItem->setCurrentTool(GoldenCanvasItem::TextTool);
        QCoreApplication::processEvents();

        CHECK(!canvasItem->textStrike());
        clickItem(window, "btnTextStrike");
        CHECK(canvasItem->textStrike());

        CHECK(canvasItem->beginTextBox(20, 20));
        canvasItem->setTextContent(QStringLiteral("Rasurado"));
        QCoreApplication::processEvents();
        CHECK(canvasItem->commitTextBox());

        clickItem(window, "btnTextStrike");
        CHECK(!canvasItem->textStrike());
    }

    // C6: Atalhos L e U abrem separador 4 (Formas 2D)
    {
        window->setProperty("activeTab", 0);
        canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
        QCoreApplication::processEvents();

        QTest::keyClick(window, Qt::Key_L);
        QCoreApplication::processEvents();
        CHECK(window->property("activeTab").toInt() == 4);
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::ShapeTool);

        window->setProperty("activeTab", 0);
        canvasItem->setCurrentTool(GoldenCanvasItem::MarkerTool);
        QCoreApplication::processEvents();

        QTest::keyClick(window, Qt::Key_U);
        QCoreApplication::processEvents();
        CHECK(window->property("activeTab").toInt() == 4);
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::ShapeTool);
    }

    // C7: Abertura de ficheiro por argumentos CLI (%f)
    {
        QTemporaryDir tmpDir;
        CHECK(tmpDir.isValid());

        const QString oraPath = tmpDir.path() + QStringLiteral("/cli_teste.ora");
        golden::LayerStack srcStack(48, 36, {10, 20, 30, 255});
        CHECK(srcStack.addLayer("DiffCLI", {50, 60, 70, 255}));
        srcStack.setLayerBlendMode(1, golden::BlendMode::Difference);
        CHECK(golden_app::saveLayerStackToOra(srcStack, oraPath));

        const QStringList argsWithFlag = {
            QStringLiteral("golden_paint"),
            QStringLiteral("--screenshot"),
            tmpDir.path(),
            oraPath
        };
        CHECK(extractStartupFilePath(argsWithFlag) == oraPath);
        CHECK(openStartupFileFromArgs(argsWithFlag, canvasItem));
        CHECK(canvasItem->canvasWidth() == 48);
        CHECK(canvasItem->canvasHeight() == 36);
        CHECK(canvasItem->layerCount() == 2);
        CHECK(canvasItem->layerStack().layer(1).blendMode() == golden::BlendMode::Difference);
        CHECK(canvasItem->currentFilePath() == oraPath);
        CHECK(!canvasItem->isModified());
    }

    // C3: Cancelar Guardar como e fecho de janela (onClosing) com alteracoes por guardar
    {
        QTemporaryDir tmpDir;
        CHECK(tmpDir.isValid());

        auto mock = std::make_shared<MockFileDialogProvider>();
        GoldenCanvasItem::setFileDialogProvider(mock);

        canvasItem->newDocument(100, 100);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(1);
        canvasItem->setActiveColor(QColor(220, 20, 40, 255));
        canvasItem->startStroke(15.0, 15.0);
        canvasItem->endStroke();
        QCoreApplication::processEvents();

        CHECK(canvasItem->isModified());
        CHECK(canvasItem->currentFilePath().isEmpty());
        CHECK(canvasItem->pixelColor(15, 15) == QColor(220, 20, 40, 255));

        auto* dialogUnsaved = window->findChild<QQuickItem*>(QStringLiteral("dialogConfirmUnsaved"));
        CHECK(dialogUnsaved != nullptr);

        // Cancelar "Guardar como" a partir de Novo nao pode descartar alteracoes
        mock->nextSaveFile = QString();
        window->setProperty("menuOpen", true);
        QCoreApplication::processEvents();
        clickItem(window, "btnMenuNew");
        CHECK(dialogUnsaved->isVisible());

        clickItem(window, "btnConfirmSave");
        CHECK(!dialogUnsaved->isVisible());
        CHECK(canvasItem->isModified());
        CHECK(canvasItem->pixelColor(15, 15) == QColor(220, 20, 40, 255));
        window->setProperty("menuOpen", false);
        QCoreApplication::processEvents();

        // Fechar janela com alteracoes por guardar deve bloquear fecho e abrir modal
        window->close();
        QCoreApplication::processEvents();
        CHECK(window->isVisible());
        CHECK(dialogUnsaved->isVisible());

        // Cancelar Guardar como durante o fecho mantem janela aberta e dados intactos
        mock->nextSaveFile = QString();
        clickItem(window, "btnConfirmSave");
        CHECK(!dialogUnsaved->isVisible());
        CHECK(window->isVisible());
        CHECK(canvasItem->isModified());
        CHECK(canvasItem->pixelColor(15, 15) == QColor(220, 20, 40, 255));

        // Guardar com caminho valido durante o fecho grava o ficheiro e fecha a janela
        const QString savedOnClose = tmpDir.path() + QStringLiteral("/guardado_fecho.ora");
        mock->nextSaveFile = savedOnClose;
        window->close();
        QCoreApplication::processEvents();
        CHECK(dialogUnsaved->isVisible());
        clickItem(window, "btnConfirmSave");
        QCoreApplication::processEvents();
        CHECK(QFile::exists(savedOnClose));
        CHECK(!canvasItem->isModified());
        CHECK(!window->isVisible());

        // Reabrir janela e validar "Nao guardar" ao fechar
        window->setProperty("forceClosing", false);
        window->show();
        QCoreApplication::processEvents();
        canvasItem->startStroke(20.0, 20.0);
        canvasItem->endStroke();
        CHECK(canvasItem->isModified());

        window->close();
        QCoreApplication::processEvents();
        CHECK(window->isVisible());
        CHECK(dialogUnsaved->isVisible());
        clickItem(window, "btnConfirmDiscard");
        QCoreApplication::processEvents();
        CHECK(!window->isVisible());

        GoldenCanvasItem::setFileDialogProvider(nullptr);
    }

    qInstallMessageHandler(g_prevHandler);
    if (!g_capturedWarnings.isEmpty()) {
        for (const QString& w : g_capturedWarnings) {
            std::cerr << "QML/Qt warning capturado: " << w.toStdString() << "\n";
        }
    }
    CHECK(g_capturedWarnings.isEmpty());

    std::cout << "test_phase1_critical: todos os criterios C1-C7 e 0 warnings QML validados\n";
    return 0;
}
