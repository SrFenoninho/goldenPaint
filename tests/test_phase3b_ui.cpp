#include <QApplication>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSignalSpy>
#include <QStringList>
#include <QTemporaryDir>
#include <QTest>
#include <cmath>
#include <iostream>

#include "app_setup.h"
#include "canvas_item.h"
#include "check.h"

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
    CHECK(item != nullptr && item->isVisible());
    const QPoint p = item->mapToScene(QPointF(item->width() * 0.5, item->height() * 0.5)).toPoint();
    QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, p);
    QCoreApplication::processEvents();
}

QSizeF sceneExtent(QQuickItem* item) {
    const QPointF p0 = item->mapToScene(QPointF(0.0, 0.0));
    const QPointF p1 = item->mapToScene(QPointF(item->width(), item->height()));
    return QSizeF(std::abs(p1.x() - p0.x()), std::abs(p1.y() - p0.y()));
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
    window->requestActivate();
    QTest::qWait(20);
    QCoreApplication::processEvents();

    auto* canvasItem = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(canvasItem != nullptr);

    // 1. Arranque limpo: barra horizontal oculta, conta-gotas quadrado (44x44), cor ativa na paleta e ortografia PT-PT
    {
        auto* hScroll = window->findChild<QQuickItem*>(QStringLiteral("workspaceHScrollBar"));
        CHECK(hScroll != nullptr);
        CHECK(!hScroll->isVisible());

        auto* eyeDropper = findVisual(window->contentItem(), QStringLiteral("btnToolEyeDropper"));
        CHECK(eyeDropper != nullptr);
        CHECK(std::abs(eyeDropper->width() - 44.0) <= 1.0);
        CHECK(std::abs(eyeDropper->height() - 44.0) <= 1.0);

        canvasItem->setActiveColor(QColor(QStringLiteral("#ec1c24")));
        QCoreApplication::processEvents();
        auto* swatch5 = findVisual(window->contentItem(), QStringLiteral("paletteSwatch_5"));
        auto* swatch0 = findVisual(window->contentItem(), QStringLiteral("paletteSwatch_0"));
        CHECK(swatch5 != nullptr && swatch0 != nullptr);
        QObject* border5 = swatch5->property("border").value<QObject*>();
        QObject* border0 = swatch0->property("border").value<QObject*>();
        CHECK(border5 != nullptr && border0 != nullptr);
        CHECK(border5->property("width").toInt() == 3);
        CHECK(border5->property("color").value<QColor>() == QColor(QStringLiteral("#0078d7")));
        CHECK(border0->property("width").toInt() == 1);

        auto* btnAddColor = findVisual(window->contentItem(), QStringLiteral("btnAddColor"));
        CHECK(btnAddColor != nullptr);
        CHECK(btnAddColor->property("text").toString() == QString(QChar(0xE3D4)));

        auto* comboUnits = window->findChild<QQuickItem*>(QStringLiteral("comboResizeUnits"));
        CHECK(comboUnits != nullptr);
        const QStringList model = comboUnits->property("model").toStringList();
        CHECK(!model.isEmpty() && model.first() == QStringLiteral("Pixels"));
    }

    // 2. Sinal historyChanged() nas 9 operacoes
    {
        canvasItem->newDocument(100, 80);
        QSignalSpy spy(canvasItem, &GoldenCanvasItem::historyChanged);

        // 2.1 Redimensionar
        CHECK(canvasItem->resizeOrResampleCanvas(120, 90, false));
        CHECK(spy.count() >= 1);
        spy.clear();

        // 2.2 Rodar
        canvasItem->rotateCanvas90(true);
        CHECK(spy.count() >= 1);
        spy.clear();

        // 2.3 Inverter
        canvasItem->flipCanvas(true);
        CHECK(spy.count() >= 1);
        spy.clear();

        // 2.4 Aplicar texto
        CHECK(canvasItem->beginTextBox(10, 10));
        canvasItem->setTextContent(QStringLiteral("Teste"));
        canvasItem->setActiveColor(QColor(10, 20, 30, 255));
        CHECK(canvasItem->commitTextBox());
        CHECK(spy.count() >= 1);
        spy.clear();

        // 2.5 Alternar transparencia
        canvasItem->setCanvasTransparent(true);
        CHECK(spy.count() >= 1);
        spy.clear();
        canvasItem->setCanvasTransparent(false);
        spy.clear();

        // 2.6 Recortar
        canvasItem->beginCrop();
        canvasItem->setCropRect(10, 10, 60, 50);
        CHECK(canvasItem->applyCrop());
        CHECK(spy.count() >= 1);
        spy.clear();

        // 2.7 Confirmar forma
        canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
        canvasItem->setShapeHasFill(true);
        canvasItem->setShapeFillColor(QColor(200, 40, 40, 255));
        CHECK(canvasItem->beginShapeBox(5, 5, 30, 30));
        CHECK(canvasItem->commitActiveShape());
        CHECK(spy.count() >= 1);
        spy.clear();

        // 2.8 Confirmar autocolante personalizado
        QTemporaryDir stickerTmp;
        CHECK(stickerTmp.isValid());
        const QString sPath = stickerTmp.filePath(QStringLiteral("custom.png"));
        QImage sImg(16, 16, QImage::Format_RGBA8888);
        sImg.fill(QColor(40, 120, 240, 255));
        CHECK(sImg.save(sPath, "PNG"));
        CHECK(canvasItem->addCustomSticker(sPath));
        CHECK(canvasItem->commitActiveSticker());
        CHECK(spy.count() >= 1);
        spy.clear();

        // 2.9 Aplicar efeito
        canvasItem->setEffectPreset(3);
        canvasItem->setEffectIntensity(100);
        CHECK(canvasItem->applyActiveEffect());
        CHECK(spy.count() >= 1);
    }

    // 3. Coalescing no deslizador de opacidade (multiplos passos -> 1 unico comando de Undo)
    {
        canvasItem->newDocument(64, 64);
        CHECK(canvasItem->addLayer(QStringLiteral("Topo")));
        const int baseHist = canvasItem->historyCount();
        CHECK(canvasItem->activeLayerOpacity() == 100);

        for (int v : {90, 75, 60, 45, 30}) {
            canvasItem->previewActiveLayerOpacity(v);
            CHECK(canvasItem->activeLayerOpacity() == v);
            CHECK(canvasItem->historyCount() == baseHist);
        }
        canvasItem->commitActiveLayerOpacity();
        CHECK(canvasItem->historyCount() == baseHist + 1);
        CHECK(canvasItem->activeLayerOpacity() == 30);

        canvasItem->undo();
        CHECK(canvasItem->activeLayerOpacity() == 100);
        canvasItem->redo();
        CHECK(canvasItem->activeLayerOpacity() == 30);
    }

    // 4. Destaque de CropTool via setCurrentTool e clique
    {
        canvasItem->newDocument(100, 100);
        auto* btnToolCrop = findVisual(window->contentItem(), QStringLiteral("btnToolCrop"));
        CHECK(btnToolCrop != nullptr);
        CHECK(!btnToolCrop->property("highlighted").toBool());

        canvasItem->setCurrentTool(GoldenCanvasItem::CropTool);
        QCoreApplication::processEvents();
        CHECK(canvasItem->cropActive());
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::CropTool);
        CHECK(btnToolCrop->property("highlighted").toBool());

        canvasItem->cancelCrop();
        QCoreApplication::processEvents();
        CHECK(!btnToolCrop->property("highlighted").toBool());
    }

    // 5. Caixa de texto: conta-gotas mantem caixa aberta + arrasto de textBoxDragHandle move caixa
    {
        canvasItem->newDocument(240, 180);
        canvasItem->setPanX(80.0);
        canvasItem->setPanY(60.0);
        canvasItem->setZoom(1.0);
        window->setProperty("activeTab", 3);
        canvasItem->setCurrentTool(GoldenCanvasItem::TextTool);
        QCoreApplication::processEvents();

        CHECK(canvasItem->beginTextBox(30, 30));
        canvasItem->setTextContent(QStringLiteral("Ola"));
        QCoreApplication::processEvents();

        auto* btnTextEye = findVisual(window->contentItem(), QStringLiteral("btnTextEyeDropper"));
        CHECK(btnTextEye != nullptr && btnTextEye->isVisible());
        clickVisual(window, btnTextEye);
        CHECK(canvasItem->currentTool() == GoldenCanvasItem::EyeDropperTool);
        CHECK(canvasItem->textBoxActive());

        auto* dragHandle = findVisual(window->contentItem(), QStringLiteral("textBoxDragHandle"));
        CHECK(dragHandle != nullptr && dragHandle->isVisible());
        const QPoint start = dragHandle->mapToScene(QPointF(dragHandle->width() * 0.5, dragHandle->height() * 0.5)).toPoint();
        const QPoint end(start.x() + 40, start.y() + 25);
        QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
        QTest::mouseMove(window, end);
        QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, end);
        QCoreApplication::processEvents();
        CHECK(canvasItem->textBoxRect().topLeft() == QPoint(70, 55));

        canvasItem->cancelTextBox();
    }

    // 6. Bloqueio de atalhos globais (Ctrl+Z, Delete) quando um campo de texto tem foco
    {
        canvasItem->newDocument(100, 100);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(3);
        canvasItem->setActiveColor(QColor(200, 10, 10, 255));
        canvasItem->startStroke(20, 20);
        canvasItem->endStroke();
        canvasItem->setSelection(15, 15, 20, 20);
        const int histBefore = canvasItem->historyIndex();

        window->setProperty("activeTab", 1);
        QCoreApplication::processEvents();
        auto* inputW = window->findChild<QQuickItem*>(QStringLiteral("inputCanvasWidth"));
        CHECK(inputW != nullptr);
        inputW->forceActiveFocus();
        QCoreApplication::processEvents();

        QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
        QTest::keyClick(window, Qt::Key_Delete);
        QCoreApplication::processEvents();

        CHECK(canvasItem->historyIndex() == histBefore);
        CHECK(canvasItem->pixelColor(20, 20) == QColor(200, 10, 10, 255));

        canvasItem->forceActiveFocus();
        canvasItem->clearSelection();
    }

    // 7. Overlays em espaco de ecra: tamanho constante a zoom 25 % e 400 % + rotacao + curvas 3/4 pontos
    {
        canvasItem->newDocument(400, 300);
        canvasItem->setPanX(120.0);
        canvasItem->setPanY(100.0);

        canvasItem->beginCrop();
        canvasItem->setCropRect(40, 40, 200, 140);
        auto* cropTL = findVisual(window->contentItem(), QStringLiteral("cropHandleTL"));
        CHECK(cropTL != nullptr);

        canvasItem->setZoom(0.25);
        QCoreApplication::processEvents();
        const QSizeF cropSize25 = sceneExtent(cropTL);
        CHECK(std::abs(cropSize25.width() - 10.0) <= 0.5);
        CHECK(std::abs(cropSize25.height() - 10.0) <= 0.5);

        canvasItem->setZoom(4.0);
        QCoreApplication::processEvents();
        const QSizeF cropSize400 = sceneExtent(cropTL);
        CHECK(std::abs(cropSize400.width() - 10.0) <= 0.5);
        CHECK(std::abs(cropSize400.height() - 10.0) <= 0.5);
        canvasItem->cancelCrop();

        // Forma: tamanho constante de alcas e botoes a 25 % e 400 %
        canvasItem->setShapeType(static_cast<int>(golden::ShapeType::Rectangle));
        CHECK(canvasItem->beginShapeBox(60, 60, 100, 80));
        auto* shapeBR = findVisual(window->contentItem(), QStringLiteral("shapeHandleBR"));
        auto* btnShapeCommit = findVisual(window->contentItem(), QStringLiteral("btnShapeCommit"));
        CHECK(shapeBR != nullptr && btnShapeCommit != nullptr);

        canvasItem->setZoom(0.25);
        QCoreApplication::processEvents();
        CHECK(std::abs(sceneExtent(shapeBR).width() - 10.0) <= 0.5);
        CHECK(std::abs(sceneExtent(btnShapeCommit).width() - 32.0) <= 0.5);

        canvasItem->setZoom(4.0);
        QCoreApplication::processEvents();
        CHECK(std::abs(sceneExtent(shapeBR).width() - 10.0) <= 0.5);
        CHECK(std::abs(sceneExtent(btnShapeCommit).width() - 32.0) <= 0.5);

        // Redimensionamento com rotacao 90 graus sem salto da borda oposta
        canvasItem->setZoom(1.0);
        canvasItem->setShapeBoxRect(100, 80, 60, 40);
        canvasItem->setShapeRotation(90.0);
        QCoreApplication::processEvents();
        auto* shapeR = findVisual(window->contentItem(), QStringLiteral("shapeHandleR"));
        CHECK(shapeR != nullptr && shapeR->isVisible());
        const QPoint rStart = shapeR->mapToScene(QPointF(shapeR->width() * 0.5, shapeR->height() * 0.5)).toPoint();
        const QPoint rEnd(rStart.x(), rStart.y() + 20);
        QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, rStart);
        QTest::mouseMove(window, rEnd);
        QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, rEnd);
        QCoreApplication::processEvents();
        CHECK(std::abs(canvasItem->shapeBoxRect().width() - 80) <= 2);
        CHECK(std::abs(canvasItem->shapeBoxRect().height() - 40) <= 2);
        canvasItem->cancelActiveShape();

        // Curva de 3 pontos com pegas interativas ligadas a useExplicitPoints
        canvasItem->setShapeType(static_cast<int>(golden::ShapeType::QuadraticCurve));
        canvasItem->setShapeHasStroke(true);
        canvasItem->setShapeStrokeWidth(6);
        canvasItem->setShapeStrokeColor(QColor(0, 150, 0, 255));
        CHECK(canvasItem->beginShapeBox(20, 20, 80, 40));
        QCoreApplication::processEvents();
        CHECK(canvasItem->shapeControlPoints().size() == 3);
        auto* ctrl1 = findVisual(window->contentItem(), QStringLiteral("curvePointHandle_1"));
        CHECK(ctrl1 != nullptr && ctrl1->isVisible());
        CHECK(!canvasItem->shapeUseExplicitPoints());
        canvasItem->setShapeControlPoint(1, 60.0, 100.0);
        CHECK(canvasItem->shapeUseExplicitPoints());
        CHECK(canvasItem->commitActiveShape());
        // B(0.5) = 0.25*(20,60) + 0.5*(60,100) + 0.25*(100,60) = (60, 80)
        CHECK(canvasItem->pixelColor(60, 80) == QColor(0, 150, 0, 255));
    }

    // 8. Pre-visualizacao de efeitos limitada a camada ativa
    {
        canvasItem->newDocument(64, 64);
        canvasItem->setCurrentTool(GoldenCanvasItem::FloodFillTool);
        canvasItem->setActiveColor(QColor(0, 0, 200, 255));
        canvasItem->startStroke(5, 5);

        CHECK(canvasItem->addLayer(QStringLiteral("Superior")));
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(6);
        canvasItem->setActiveColor(QColor(200, 100, 40, 255));
        canvasItem->startStroke(30, 30);
        canvasItem->endStroke();

        canvasItem->setEffectPreset(static_cast<int>(golden::EffectPreset::Invert));
        canvasItem->setEffectIntensity(100);

        // (5, 5) pertence apenas a camada 0 (azul), logo NAO deve ser invertido na pre-visualizacao
        CHECK(canvasItem->previewPixelColor(5, 5) == QColor(0, 0, 200, 255));
        // (30, 30) pertence a camada ativa (200, 100, 40) -> invertido para (55, 155, 215)
        const QColor previewTop = canvasItem->previewPixelColor(30, 30);
        CHECK(previewTop == QColor(55, 155, 215, 255));

        CHECK(canvasItem->applyActiveEffect());
        CHECK(canvasItem->pixelColor(5, 5) == QColor(0, 0, 200, 255));
        CHECK(canvasItem->pixelColor(30, 30) == previewTop);
    }

    // 9. Tela transparente: preserva tinta branca pintada pelo utilizador e sincroniza Undo/Redo na UI
    {
        canvasItem->newDocument(80, 60);
        canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
        canvasItem->setBrushSize(4);
        canvasItem->setActiveColor(QColor(255, 255, 255, 255));
        canvasItem->startStroke(30, 30);
        canvasItem->endStroke();

        canvasItem->setCanvasTransparent(true);
        QCoreApplication::processEvents();
        CHECK(canvasItem->canvasTransparent());
        CHECK(canvasItem->layerStack().layer(0).canvas().pixel(2, 2).a == 0);
        CHECK(canvasItem->layerStack().layer(0).canvas().pixel(30, 30) == (golden::Color{255, 255, 255, 255}));

        auto* switchTransp = window->findChild<QQuickItem*>(QStringLiteral("switchTransparentCanvas"));
        CHECK(switchTransp != nullptr);
        CHECK(switchTransp->property("checked").toBool());

        canvasItem->undo();
        QCoreApplication::processEvents();
        CHECK(!canvasItem->canvasTransparent());
        CHECK(!switchTransp->property("checked").toBool());
        CHECK(canvasItem->layerStack().layer(0).canvas().pixel(2, 2) == (golden::Color{255, 255, 255, 255}));

        canvasItem->redo();
        QCoreApplication::processEvents();
        CHECK(canvasItem->canvasTransparent());
        CHECK(switchTransp->property("checked").toBool());
        CHECK(canvasItem->layerStack().layer(0).canvas().pixel(2, 2).a == 0);
        CHECK(canvasItem->layerStack().layer(0).canvas().pixel(30, 30) == (golden::Color{255, 255, 255, 255}));
    }

    qInstallMessageHandler(g_prevHandler);
    if (!g_capturedWarnings.isEmpty()) {
        for (const QString& w : g_capturedWarnings) {
            std::cerr << "QML/Qt warning capturado: " << w.toStdString() << "\n";
        }
    }
    CHECK(g_capturedWarnings.isEmpty());

    std::cout << "test_phase3b_ui: todos os criterios da Fase 3B e 0 warnings QML validados\n";
    return 0;
}
