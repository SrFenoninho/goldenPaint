#pragma once

#include "canvas.h"
#include <string>

namespace golden {

enum class BlendMode {
    Normal,
    Multiply,
    Screen,
    Overlay,
    Darken,
    Lighten,
    Difference
};

const char* blendModeToString(BlendMode mode);
BlendMode blendModeFromString(const std::string& str);

class Layer {
public:
    explicit Layer(int width, int height, std::string name = "Camada", Color background = {0, 0, 0, 0});

    const Canvas& canvas() const;
    Canvas& canvas();

    const std::string& name() const;
    void setName(const std::string& name);

    bool isVisible() const;
    void setVisible(bool visible);

    float opacity() const;
    void setOpacity(float opacity);

    int opacityPercent() const;
    void setOpacityPercent(int percent);

    BlendMode blendMode() const;
    void setBlendMode(BlendMode mode);

    bool resize(int newWidth, int newHeight, Color background = {0, 0, 0, 0});

private:
    Canvas m_canvas;
    std::string m_name;
    bool m_visible{true};
    float m_opacity{1.0f};
    BlendMode m_blendMode{BlendMode::Normal};
};

} // namespace golden
