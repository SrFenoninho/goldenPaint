#include <QGuiApplication>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

#include "canvas_item.h"

void testZoomLimits(GoldenCanvasItem& item) {
    assert(std::abs(item.zoom() - 1.0) < 0.0001);

    item.setZoom(0.01);
    assert(std::abs(item.zoom() - 0.125) < 0.0001);

    item.setZoom(20.0);
    assert(std::abs(item.zoom() - 8.0) < 0.0001);

    item.setZoom(1.0);
    assert(std::abs(item.zoom() - 1.0) < 0.0001);
}

void testZoomAnchoring(GoldenCanvasItem& item) {
    item.setPanX(50.0);
    item.setPanY(30.0);
    item.setZoom(1.0);

    const qreal mouseX = 200.0;
    const qreal mouseY = 150.0;

    const qreal canvasXBefore = (mouseX - item.panX()) / item.zoom();
    const qreal canvasYBefore = (mouseY - item.panY()) / item.zoom();

    item.setZoomAnchored(2.0, mouseX, mouseY);
    assert(std::abs(item.zoom() - 2.0) < 0.0001);

    const qreal canvasXAfter = (mouseX - item.panX()) / item.zoom();
    const qreal canvasYAfter = (mouseY - item.panY()) / item.zoom();

    assert(std::abs(canvasXBefore - canvasXAfter) < 0.0001);
    assert(std::abs(canvasYBefore - canvasYAfter) < 0.0001);
}

void testPanAndReset(GoldenCanvasItem& item) {
    item.panBy(5000.0, -10000.0);
    assert(item.panX() > 1000.0);
    assert(item.panY() < -1000.0);

    item.resetView(960.0, 740.0);
    assert(std::abs(item.zoom() - 1.0) < 0.0001);
    assert(std::abs(item.panX() - (960.0 - item.canvasWidth()) / 2.0) < 0.0001);
    assert(std::abs(item.panY() - (740.0 - item.canvasHeight()) / 2.0) < 0.0001);
}

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);

    GoldenCanvasItem item;
    testZoomLimits(item);
    testZoomAnchoring(item);
    testPanAndReset(item);

    std::cout << "test_viewport: testes no GoldenCanvasItem concluidos com sucesso\n";
    return 0;
}
