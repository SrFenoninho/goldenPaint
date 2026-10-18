#include "golden/canvas.h"

namespace golden {

Canvas::Canvas(int width, int height, Color background)
    : m_width(width), m_height(height), m_pixels(static_cast<size_t>(width * height * 4)) {
    clear(background);
}

int Canvas::width() const {
    return m_width;
}

int Canvas::height() const {
    return m_height;
}

Color Canvas::pixel(int x, int y) const {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
        return {0, 0, 0, 0};
    }
    const size_t offset = static_cast<size_t>((y * m_width + x) * 4);
    return Color{m_pixels[offset], m_pixels[offset + 1], m_pixels[offset + 2], m_pixels[offset + 3]};
}

void Canvas::setPixel(int x, int y, Color color) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
        return;
    }
    const size_t offset = static_cast<size_t>((y * m_width + x) * 4);
    m_pixels[offset] = color.r;
    m_pixels[offset + 1] = color.g;
    m_pixels[offset + 2] = color.b;
    m_pixels[offset + 3] = color.a;
}

void Canvas::clear(Color color) {
    for (size_t i = 0; i < m_pixels.size(); i += 4) {
        m_pixels[i] = color.r;
        m_pixels[i + 1] = color.g;
        m_pixels[i + 2] = color.b;
        m_pixels[i + 3] = color.a;
    }
}

const std::vector<uint8_t>& Canvas::rawData() const {
    return m_pixels;
}

std::vector<uint8_t>& Canvas::rawData() {
    return m_pixels;
}

} // namespace golden
