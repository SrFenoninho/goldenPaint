#include <QGuiApplication>
#include <QPainter>
#include <algorithm>
#include "check.h"
#include <cmath>
#include <iostream>

#include "canvas_item.h"

void testZoomLimits(GoldenCanvasItem& item) {
    CHECK(std::abs(item.zoom() - 1.0) < 0.0001);

    // Conta: Limite inferior definido na tarefa e 0.01x (0.01).
    item.setZoom(0.0001);
    CHECK(std::abs(item.zoom() - 0.01) < 0.0001);

    // Conta: Limite superior definido na tarefa e 256.0x (256.0).
    item.setZoom(500.0);
    CHECK(std::abs(item.zoom() - 256.0) < 0.0001);

    item.setZoom(1.0);
    CHECK(std::abs(item.zoom() - 1.0) < 0.0001);
}

void testRenderAt16xNoBlur() {
    GoldenCanvasItem item;
    item.resizeCanvas(2, 1);
    item.setCurrentTool(GoldenCanvasItem::PixelPenTool);
    item.setBrushSize(1);
    item.setActiveColor(QColor(0, 0, 0, 255));
    item.startStroke(0.0, 0.0);
    item.endStroke();

    item.setActiveColor(QColor(255, 255, 255, 255));
    item.startStroke(1.0, 0.0);
    item.endStroke();

    item.setZoom(16.0);

    QImage img(32, 16, QImage::Format_ARGB32);
    img.fill(Qt::transparent);
    QPainter painter(&img);
    painter.scale(16.0, 16.0);
    item.paint(&painter);
    painter.end();

    // Conta: Em amostragem de vizinho mais proximo a 16x de 2x1, x=0..14 tem R=0 e x=17..31 tem R=255.
    for (int x = 0; x <= 14; ++x) {
        CHECK(qRed(img.pixel(x, 8)) == 0);
    }
    for (int x = 17; x <= 31; ++x) {
        CHECK(qRed(img.pixel(x, 8)) == 255);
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
