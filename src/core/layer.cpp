#include "golden/layer.h"

#include <algorithm>
#include <cmath>

namespace golden {

const char* blendModeToString(BlendMode mode) {
    switch (mode) {
    case BlendMode::Normal:
        return "svg:src-over";
    case BlendMode::Multiply:
        return "svg:multiply";
    case BlendMode::Screen:
        return "svg:screen";
    case BlendMode::Overlay:
        return "svg:overlay";
    case BlendMode::Darken:
        return "svg:darken";
    case BlendMode::Lighten:
        return "svg:lighten";
    case BlendMode::Difference:
        return "svg:difference";
    }
    return "svg:src-over";
}

BlendMode blendModeFromString(const std::string& str) {
    if (str == "svg:multiply") {
        return BlendMode::Multiply;
    }
    if (str == "svg:screen") {
        return BlendMode::Screen;
    }
    if (str == "svg:overlay") {
        return BlendMode::Overlay;
    }
    if (str == "svg:darken") {
        return BlendMode::Darken;
    }
    if (str == "svg:lighten") {
        return BlendMode::Lighten;
    }
    if (str == "svg:difference") {
        return BlendMode::Difference;
    }
    return BlendMode::Normal;
}

Layer::Layer(int width, int height, std::string name, Color background)
    : m_canvas(width, height, background),
      m_name(name.empty() ? "Camada" : std::move(name)) {
}

const Canvas& Layer::canvas() const {
    return m_canvas;
}

Canvas& Layer::canvas() {
    return m_canvas;
}

const std::string& Layer::name() const {
    return m_name;
}

void Layer::setName(const std::string& name) {
    m_name = name.empty() ? "Camada" : name;
}

bool Layer::isVisible() const {
    return m_visible;
}

void Layer::setVisible(bool visible) {
    m_visible = visible;
}

float Layer::opacity() const {
    return m_opacity;
}

void Layer::setOpacity(float opacity) {
    if (!std::isfinite(opacity)) {
        return;
    }
    m_opacity = std::clamp(opacity, 0.0f, 1.0f);
}

int Layer::opacityPercent() const {
    return static_cast<int>(std::round(m_opacity * 100.0f));
}

void Layer::setOpacityPercent(int percent) {
    m_opacity = std::clamp(static_cast<float>(percent) / 100.0f, 0.0f, 1.0f);
}

BlendMode Layer::blendMode() const {
    return m_blendMode;
}

void Layer::setBlendMode(BlendMode mode) {
    m_blendMode = mode;
}

bool Layer::resize(int newWidth, int newHeight, Color background) {
    return m_canvas.resize(newWidth, newHeight, background);
}

} // namespace golden
