#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

struct Viewport {
    float zoom{1.0f};
    float panX{0.0f};
    float panY{0.0f};

    static constexpr float MinZoom = 0.125f;
    static constexpr float MaxZoom = 8.0f;

    void setZoomAnchored(float newZoom, float mouseX, float mouseY) {
        newZoom = std::clamp(newZoom, MinZoom, MaxZoom);
        if (std::abs(newZoom - zoom) < 0.0001f) {
            return;
        }
        const float canvasX = (mouseX - panX) / zoom;
        const float canvasY = (mouseY - panY) / zoom;

        zoom = newZoom;
        panX = mouseX - canvasX * zoom;
        panY = mouseY - canvasY * zoom;
    }

    void reset() {
        zoom = 1.0f;
        panX = 0.0f;
        panY = 0.0f;
    }
};

void testZoomLimits() {
    Viewport vp;
    assert(vp.zoom == 1.0f);

    vp.setZoomAnchored(0.01f, 100, 100);
    assert(std::abs(vp.zoom - 0.125f) < 0.0001f);

    vp.setZoomAnchored(20.0f, 100, 100);
    assert(std::abs(vp.zoom - 8.0f) < 0.0001f);
}

void testZoomAnchoring() {
    Viewport vp;
    vp.panX = 50.0f;
    vp.panY = 30.0f;
    vp.zoom = 1.0f;

    const float mouseX = 200.0f;
    const float mouseY = 150.0f;

    const float canvasXBefore = (mouseX - vp.panX) / vp.zoom;
    const float canvasYBefore = (mouseY - vp.panY) / vp.zoom;

    vp.setZoomAnchored(2.0f, mouseX, mouseY);
    assert(std::abs(vp.zoom - 2.0f) < 0.0001f);

    const float canvasXAfter = (mouseX - vp.panX) / vp.zoom;
    const float canvasYAfter = (mouseY - vp.panY) / vp.zoom;

    assert(std::abs(canvasXBefore - canvasXAfter) < 0.001f);
    assert(std::abs(canvasYBefore - canvasYAfter) < 0.001f);
}

void testPanOutsideBounds() {
    Viewport vp;
    vp.panX = 100000.0f;
    vp.panY = -100000.0f;
    vp.setZoomAnchored(0.5f, 0, 0);
    assert(std::abs(vp.zoom - 0.5f) < 0.0001f);
    assert(!std::isnan(vp.panX));
    assert(!std::isnan(vp.panY));

    vp.reset();
    assert(vp.zoom == 1.0f);
    assert(vp.panX == 0.0f);
    assert(vp.panY == 0.0f);
}

int main() {
    testZoomLimits();
    testZoomAnchoring();
    testPanOutsideBounds();
    std::cout << "test_viewport: todos os testes passaram\n";
    return 0;
}
