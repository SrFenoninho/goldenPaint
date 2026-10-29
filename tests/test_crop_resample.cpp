#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
#include "check.h"
#include "canvas_item.h"

#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>

#if defined(__SANITIZE_ADDRESS__) || (defined(__has_feature) && __has_feature(address_sanitizer))
extern "C" const char* __lsan_default_suppressions() {
    return "leak:libfontconfig\n";
}
#endif

static void testCoreCropAndResample() {
    // 1. Pilha 7x5 (dimensoes impares) com 3 camadas (incluindo camada oculta)
    golden::LayerStack stack(7, 5, {255, 255, 255, 255});
    CHECK(stack.addLayer("Oculta"));
    CHECK(stack.addLayer("Topo"));
    stack.setLayerVisibility(1, false);
    stack.setLayerOpacity(1, 0.5f);
    stack.setLayerBlendMode(1, golden::BlendMode::Multiply);
    stack.setLayerOpacity(2, 0.8f);

    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 7; ++x) {
            stack.layer(0).canvas().setPixel(x, y, {
                static_cast<uint8_t>((x * 13 + y * 29) % 256),
                static_cast<uint8_t>((x * 7 + y * 11) % 256),
                100, 255
            });
            stack.layer(1).canvas().setPixel(x, y, {
                static_cast<uint8_t>(200 - x * 10),
                static_cast<uint8_t>(50 + y * 20),
                80, 180
            });
            stack.layer(2).canvas().setPixel(x, y, {
                static_cast<uint8_t>(x * 30),
                static_cast<uint8_t>(y * 40),
                static_cast<uint8_t>(x + y),
                255
            });
        }
    }

    std::vector<std::vector<uint8_t>> origLayers(3);
    for (size_t i = 0; i < 3; ++i) {
        origLayers[i] = stack.layer(i).canvas().rawData();
    }

    // Recusa retangulos vazios ou fora dos limites da tela 7x5
    CHECK(!stack.crop({-1, 0, 3, 3}));
    CHECK(!stack.crop({0, -1, 3, 3}));
    // Conta manual: 5 + 3 = 8 > 7 e 3 + 3 = 6 > 5
    CHECK(!stack.crop({5, 0, 3, 3}));
    CHECK(!stack.crop({0, 3, 3, 3}));
    CHECK(!stack.crop({2, 2, 0, 2}));
    CHECK(!stack.crop({2, 2, 2, 0}));
    CHECK(stack.width() == 7 && stack.height() == 5);

    // Recorte (2, 1, 3, 3) em tela 7x5 -> nova tela 3x3
    CHECK(stack.crop({2, 1, 3, 3}));
    CHECK(stack.width() == 3 && stack.height() == 3);
    CHECK(!stack.layer(1).isVisible());
    CHECK(stack.layer(1).opacityPercent() == 50);
    CHECK(stack.layer(1).blendMode() == golden::BlendMode::Multiply);

    // Conta manual para (1, 2) na tela recortada -> corresponde a (2 + 1, 1 + 2) = (3, 3) na original:
    // Camada 0: R = (3*13 + 3*29) % 256 = (39 + 87) = 126; G = (3*7 + 3*11) = 21 + 33 = 54
    // Camada 1: R = 200 - 3*10 = 170; G = 50 + 3*20 = 110; B = 80; A = 180
    CHECK(stack.layer(0).canvas().pixel(1, 2) == (golden::Color{126, 54, 100, 255}));
    CHECK(stack.layer(1).canvas().pixel(1, 2) == (golden::Color{170, 110, 80, 180}));

    std::vector<std::vector<uint8_t>> croppedLayers(3);
    for (size_t i = 0; i < 3; ++i) {
        croppedLayers[i] = stack.layer(i).canvas().rawData();
    }

    golden::UndoStack undo(stack);
    undo.push(std::make_unique<golden::CanvasTransformCommand>(
        golden::CanvasTransformCommand::Type::Crop, 7, 5, origLayers, 3, 3, croppedLayers));

    undo.undo();
    CHECK(stack.width() == 7 && stack.height() == 5);
    for (size_t i = 0; i < 3; ++i) {
        CHECK(stack.layer(i).canvas().rawData() == origLayers[i]);
    }

    undo.redo();
    CHECK(stack.width() == 3 && stack.height() == 3);
    for (size_t i = 0; i < 3; ++i) {
        CHECK(stack.layer(i).canvas().rawData() == croppedLayers[i]);
    }

    // Recorte unitario 1x1 a partir de (1, 2) na tela 3x3 -> preserva exatamente o pixel (1, 2)
    CHECK(stack.crop({1, 2, 1, 1}));
    CHECK(stack.width() == 1 && stack.height() == 1);
    CHECK(stack.layer(0).canvas().pixel(0, 0) == (golden::Color{126, 54, 100, 255}));
    CHECK(stack.layer(1).canvas().pixel(0, 0) == (golden::Color{170, 110, 80, 180}));

    // 2. Oraculo matematico bilinear em Canvas::resample (2x2 -> 3x3 impar)
    golden::Canvas c2(2, 2, {0, 0, 0, 255});
    c2.setPixel(0, 0, {0, 100, 200, 255});
    c2.setPixel(1, 0, {100, 200, 0, 255});
    c2.setPixel(0, 1, {200, 0, 100, 255});
    c2.setPixel(1, 1, {100, 100, 100, 255});

    CHECK(c2.resample(3, 3));
    CHECK(c2.width() == 3 && c2.height() == 3);

    // Conta manual (0, 0): srcX = clamp(0.5 * 2/3 - 0.5, 0, 1) = 0; srcY = 0 -> (0, 100, 200, 255)
    CHECK(c2.pixel(0, 0) == (golden::Color{0, 100, 200, 255}));
    // Conta manual (2, 0): srcX = clamp(2.5 * 2/3 - 0.5, 0, 1) = 1; srcY = 0 -> (100, 200, 0, 255)
    CHECK(c2.pixel(2, 0) == (golden::Color{100, 200, 0, 255}));
    // Conta manual (1, 0): srcX = 1.5 * 2/3 - 0.5 = 0.5, srcY = 0 -> R = 50, G = 150, B = 100
    CHECK(c2.pixel(1, 0) == (golden::Color{50, 150, 100, 255}));
    // Conta manual (1, 1): srcX = 0.5, srcY = 0.5 -> media exata dos 4 cantos:
    // R = (0 + 100 + 200 + 100)/4 = 100; G = (100 + 200 + 0 + 100)/4 = 100; B = (200 + 0 + 100 + 100)/4 = 100
    CHECK(c2.pixel(1, 1) == (golden::Color{100, 100, 100, 255}));

    // 3. Teto de memoria em LayerStack::resample (testado com limite configurado de 4096 bytes)
    golden::LayerStack memStack(4, 4);
    CHECK(memStack.addLayer("Extra"));
    memStack.setMaxMemoryBytes(4096);
    // Conta manual: 2 camadas * 20 * 20 * 4 = 3200 bytes <= 4096 -> aceite
    CHECK(memStack.resample(20, 20));
    CHECK(memStack.width() == 20 && memStack.height() == 20);
    // Conta manual: 2 camadas * 32 * 32 * 4 = 8192 bytes > 4096 -> recusado sem alterar dimensoes
    CHECK(!memStack.resample(32, 32));
    CHECK(memStack.width() == 20 && memStack.height() == 20);
    CHECK(!memStack.lastError().empty());
}

int main(int argc, char* argv[]) {
    testCoreCropAndResample();

    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);
    registerGoldenPaintTypes();

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    window->show();
    window->requestActivate();
    QTest::qWait(20);
    QCoreApplication::processEvents();

    auto* canvasItem = window->findChild<GoldenCanvasItem*>("canvasItem");
    CHECK(canvasItem != nullptr);

    auto clickItem = [&](const char* name) -> QQuickItem* {
        auto* item = window->findChild<QQuickItem*>(name);
        CHECK(item != nullptr);
        CHECK(item->isVisible());
        const QPoint pos = item->mapToScene(QPointF(item->width() / 2.0, item->height() / 2.0)).toPoint();
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, pos);
        QCoreApplication::processEvents();
        return item;
    };

    auto toWin = [&](int cx, int cy) -> QPoint {
        return canvasItem->mapToScene(QPointF(cx, cy)).toPoint();
    };

    // 1. Ativar modo de recorte na barra superior, testar as 8 alcas, limites e Escape
    clickItem("btnToolCrop");
    CHECK(canvasItem->cropActive());
    CHECK(canvasItem->cropRect() == QRect(0, 0, 800, 600));

    const char* handleNames[8] = {
        "cropHandleTL", "cropHandleT", "cropHandleTR", "cropHandleR",
        "cropHandleBR", "cropHandleB", "cropHandleBL", "cropHandleL"
    };
    for (const char* hn : handleNames) {
        auto* h = window->findChild<QQuickItem*>(hn);
        CHECK(h != nullptr && h->isVisible());
    }

    auto dragHandleTo = [&](const char* hn, int targetCanvasX, int targetCanvasY) {
        auto* h = window->findChild<QQuickItem*>(hn);
        CHECK(h != nullptr);
        const QPoint start = h->mapToScene(QPointF(h->width() / 2.0, h->height() / 2.0)).toPoint();
        const QPoint end = toWin(targetCanvasX, targetCanvasY);
        QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
        QTest::mouseMove(window, end);
        QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, end);
        QCoreApplication::processEvents();
    };

    // Conta manual: TL para (100, 80) e BR para (500, 400) -> x=100, y=80, w=500-100=400, h=400-80=320
    dragHandleTo("cropHandleTL", 100, 80);
    dragHandleTo("cropHandleBR", 500, 400);
    CHECK(canvasItem->cropRect() == QRect(100, 80, 400, 320));

    // Tentar expandir BR para fora da tela (950, 750) -> limitado a 800x600 (w = 800 - 100 = 700, h = 600 - 80 = 520)
    dragHandleTo("cropHandleBR", 950, 750);
    CHECK(canvasItem->cropRect() == QRect(100, 80, 700, 520));

    // Escape cancela sem alterar dimensoes nem historico
    QTest::keyClick(window, Qt::Key_Escape);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->cropActive());
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);
    CHECK(!canvasItem->canUndo());

    // 2. Desenhar marcador num ponto conhecido em 2 camadas, selecionar area, iniciar recorte, confirmar com Enter e desfazer
    canvasItem->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    canvasItem->setActiveColor(QColor(220, 30, 40, 255));
    canvasItem->startStroke(60, 70);
    canvasItem->endStroke();

    canvasItem->addLayer("Topo");
    canvasItem->startStroke(65, 75);
    canvasItem->endStroke();

    clickItem("btnToolSelect");
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, toWin(50, 60));
    QTest::mouseMove(window, toWin(249, 209));
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, toWin(249, 209));
    QCoreApplication::processEvents();
    // Conta manual: w = 249 - 50 + 1 = 200, h = 209 - 60 + 1 = 150
    CHECK(canvasItem->selectionRect() == QRect(50, 60, 200, 150));

    clickItem("btnToolCrop");
    CHECK(canvasItem->cropActive());
    CHECK(canvasItem->cropRect() == QRect(50, 60, 200, 150));

    QTest::keyClick(window, Qt::Key_Return);
    QCoreApplication::processEvents();
    CHECK(!canvasItem->cropActive());
    CHECK(!canvasItem->hasSelection());
    CHECK(canvasItem->canvasWidth() == 200 && canvasItem->canvasHeight() == 150);
    // Conta manual: (60, 70) deslocado por (-50, -60) passa a (10, 10) na camada 0; (65, 75) passa a (15, 15) na camada 1
    CHECK(canvasItem->layerStack().layer(0).canvas().pixel(10, 10) == (golden::Color{220, 30, 40, 255}));
    CHECK(canvasItem->layerStack().layer(1).canvas().pixel(15, 15) == (golden::Color{220, 30, 40, 255}));

    // Ctrl+Z restaura 800x600 e ambas as camadas
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);
    CHECK(canvasItem->layerStack().layer(0).canvas().pixel(60, 70) == (golden::Color{220, 30, 40, 255}));
    CHECK(canvasItem->layerStack().layer(1).canvas().pixel(65, 75) == (golden::Color{220, 30, 40, 255}));

    // 3. Painel de Tela: bloquear proporcoes, unidades em Percentagem e Ajustar imagem a tela
    clickItem("btnTabCanvas");
    auto* cbLock = window->findChild<QQuickItem*>("cbLockRatio");
    auto* cbResample = window->findChild<QQuickItem*>("cbResampleImage");
    auto* comboUnits = window->findChild<QQuickItem*>("comboResizeUnits");
    auto* inputW = window->findChild<QQuickItem*>("inputCanvasWidth");
    auto* inputH = window->findChild<QQuickItem*>("inputCanvasHeight");
    CHECK(cbLock != nullptr && cbResample != nullptr && comboUnits != nullptr);
    CHECK(inputW != nullptr && inputH != nullptr);

    clickItem("cbLockRatio");
    CHECK(cbLock->property("checked").toBool());

    inputW->setProperty("text", QStringLiteral("400"));
    QMetaObject::invokeMethod(inputW, "updateCoupledHeight");
    // Conta manual: 600 * 400 / 800 = 300
    CHECK(inputH->property("text").toString() == QStringLiteral("300"));

    // Mudar para Percentagem (indice 1) e aplicar 50 % com reamostragem bilinear ativa
    comboUnits->setProperty("currentIndex", 1);
    QMetaObject::invokeMethod(window->findChild<QQuickItem*>("canvasPanelLayout"), "syncDimensionInputs");
    CHECK(inputW->property("text").toString() == QStringLiteral("100"));

    clickItem("cbResampleImage");
    CHECK(cbResample->property("checked").toBool());

    inputW->setProperty("text", QStringLiteral("50"));
    QMetaObject::invokeMethod(inputW, "updateCoupledHeight");
    CHECK(inputH->property("text").toString() == QStringLiteral("50"));

    clickItem("btnApplyCanvasResize");
    // Conta manual: 800 * 50 / 100 = 400, 600 * 50 / 100 = 300
    CHECK(canvasItem->canvasWidth() == 400 && canvasItem->canvasHeight() == 300);

    // Ctrl+Z desfaz para 800x600 e Ctrl+Y refaz para 400x300
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 800 && canvasItem->canvasHeight() == 600);

    QTest::keyClick(window, Qt::Key_Y, Qt::ControlModifier);
    QCoreApplication::processEvents();
    CHECK(canvasItem->canvasWidth() == 400 && canvasItem->canvasHeight() == 300);

    // Interruptor Tela transparente
    clickItem("switchTransparentCanvas");
    CHECK(canvasItem->canvasTransparent());
    CHECK(canvasItem->layerStack().layer(0).canvas().pixel(0, 0).a == 0);

    return 0;
}
