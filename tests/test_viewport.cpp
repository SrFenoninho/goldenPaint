#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <algorithm>
#include "check.h"
#include <cmath>
#include <iostream>

#include "canvas_item.h"

void testZoomLimits(GoldenCanvasItem& item) {
    CHECK(std::abs(item.zoom() - 1.0) < 0.0001);

    // Conta: Vista padrao 960x720 e tela 800x600 => fitZ = min(960/800, 720/600) = 1.2;
    // minZoom = clamp(1.2 * 0.25, 0.01, 1.0) = 0.30; maxZoom = floor(720 * 0.85) = 612.0.
    CHECK(std::abs(item.minZoom() - 0.30) < 0.0001);
    CHECK(std::abs(item.maxZoom() - 612.0) < 0.0001);

    item.setZoom(0.0001);
    CHECK(std::abs(item.zoom() - item.minZoom()) < 0.0001);

    item.setZoom(5000.0);
    CHECK(std::abs(item.zoom() - item.maxZoom()) < 0.0001);

    // Conta: Redimensionar vista para 500x400 e tela para 2000x1000 =>
    // fitZ = min(500/2000, 400/1000) = 0.25 => minZoom = 0.0625; maxZoom = floor(400 * 0.85) = 340.0.
    item.setViewportWidth(500.0);
    item.setViewportHeight(400.0);
    item.resizeCanvas(2000, 1000);
    CHECK(std::abs(item.minZoom() - 0.0625) < 0.0001);
    CHECK(std::abs(item.maxZoom() - 340.0) < 0.0001);
    // O zoom anterior (612.0) foi re-limitado automaticamente para 340.0.
    CHECK(std::abs(item.zoom() - 340.0) < 0.0001);

    // Repor vista e documento padrao
    item.setViewportWidth(960.0);
    item.setViewportHeight(720.0);
    item.newDocument(800, 600);
    item.setZoom(1.0);
    CHECK(std::abs(item.zoom() - 1.0) < 0.0001);
}

void testRenderAt16xNoBlur() {
    registerGoldenPaintTypes();
    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    CHECK(!engine.rootObjects().isEmpty());

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window != nullptr);
    auto* item = window->findChild<GoldenCanvasItem*>(QStringLiteral("canvasItem"));
    CHECK(item != nullptr);

    window->show();
    QCoreApplication::processEvents();

    item->resizeCanvas(2, 1);
    item->setCurrentTool(GoldenCanvasItem::PixelPenTool);
    item->setBrushSize(1);
    item->setActiveColor(QColor(0, 0, 0, 255));
    item->startStroke(0.0, 0.0);
    item->endStroke();

    item->setActiveColor(QColor(255, 255, 255, 255));
    item->startStroke(1.0, 0.0);
    item->endStroke();

    item->setPanX(64.0);
    item->setPanY(64.0);
    item->setZoom(16.0);
    QCoreApplication::processEvents();

    const QImage grab = window->grabWindow();
    CHECK(!grab.isNull());
    const qreal dpr = window->devicePixelRatio();
    const QPointF origin = item->mapToScene(QPointF(0.0, 0.0));
    const int ox = qRound(origin.x() * dpr);
    const int oy = qRound(origin.y() * dpr);
    const int step = qRound(16.0 * dpr);
    const int midY = oy + step / 2;

    for (int x = 2; x < step - 2; ++x) {
        CHECK(grab.pixelColor(ox + x, midY).red() == 0);
        CHECK(grab.pixelColor(ox + step + x, midY).red() == 255);
    }
}

void testMouseAt256xPrecision() {
    GoldenCanvasItem item;
    item.resizeCanvas(10, 10);
    item.setZoom(256.0);

    item.setCurrentTool(GoldenCanvasItem::PixelPenTool);
    item.setBrushSize(1);
    item.setActiveColor(QColor(255, 0, 0, 255));

    // Conta: floor(3.999) = 3; floor(4.85) = 4. O clique mapeia estritamente para o pixel (3, 4).
    item.startStroke(3.999, 4.85);
    item.endStroke();

    CHECK(item.pixelColor(3, 4) == QColor(255, 0, 0, 255));
    // Conta: Pixeis vizinhos permanecem com fundo branco original (255, 255, 255, 255).
    CHECK(item.pixelColor(2, 4) == QColor(255, 255, 255, 255));
    CHECK(item.pixelColor(4, 4) == QColor(255, 255, 255, 255));
}

void testPixelGridAt8x() {
    GoldenCanvasItem item;

    // Conta: Limiar da grelha de pixeis e 8.0x. A 7.99x esta inativa (false).
    item.setZoom(7.99);
    CHECK(!item.pixelGridVisible());

    // Conta: A 8.0x a grelha de delimitacao torna-se visivel (true).
    item.setZoom(8.0);
    CHECK(item.pixelGridVisible());

    item.setZoom(16.0);
    CHECK(item.pixelGridVisible());
}

void testAnchoringAndShortcuts(GoldenCanvasItem& item) {
    item.setPanX(50.0);
    item.setPanY(40.0);
    item.setZoom(1.5);

    const qreal mouseX = 300.0;
    const qreal mouseY = 200.0;

    // Conta: docX = (300.0 - 50.0) / 1.5 = 166.666667. Novo zoom 3.0 => panX = 300.0 - 166.666667 * 3.0 = -200.0.
    item.setZoomAnchored(3.0, mouseX, mouseY);
    CHECK(std::abs(item.panX() - (-200.0)) < 0.001);
    CHECK(std::abs((mouseX - item.panX()) / item.zoom() - (250.0 / 1.5)) < 0.001);

    item.newDocument(800, 600);
    // Conta: Em janela 1000x800 com tela 800x600, min(1000/800, 800/600) = min(1.25, 1.333333) = 1.25.
    item.fitToWindow(1000.0, 800.0);
    CHECK(std::abs(item.zoom() - 1.25) < 0.0001);
    // Conta: Centrado horizontal: (1000 - 800 * 1.25) / 2 = 0.0.
    CHECK(std::abs(item.panX() - 0.0) < 0.0001);
    // Conta: Centrado vertical: (800 - 600 * 1.25) / 2 = 25.0.
    CHECK(std::abs(item.panY() - 25.0) < 0.0001);

    // Conta: resetView repoem zoom a 1.0 e centra na area: (1000-800)/2 = 100.0, (800-600)/2 = 100.0.
    item.resetView(1000.0, 800.0);
    CHECK(std::abs(item.zoom() - 1.0) < 0.0001);
    CHECK(std::abs(item.panX() - 100.0) < 0.0001);
    CHECK(std::abs(item.panY() - 100.0) < 0.0001);
}

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);

    GoldenCanvasItem item;
    testZoomLimits(item);
    testRenderAt16xNoBlur();
    testMouseAt256xPrecision();
    testPixelGridAt8x();
    testAnchoringAndShortcuts(item);

    std::cout << "test_viewport: testes no GoldenCanvasItem concluidos com sucesso\n";
    return 0;
}
