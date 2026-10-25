#include "golden/canvas.h"

#include <algorithm>
#include <cstring>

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

bool Canvas::resize(int newWidth, int newHeight, Color background) {
    if (newWidth <= 0 || newHeight <= 0) {
        return false;
    }
    if (newWidth == m_width && newHeight == m_height) {
        return true;
    }

    std::vector<uint8_t> newPixels(static_cast<size_t>(newWidth * newHeight * 4));
    for (size_t i = 0; i < newPixels.size(); i += 4) {
        newPixels[i] = background.r;
        newPixels[i + 1] = background.g;
        newPixels[i + 2] = background.b;
        newPixels[i + 3] = background.a;
    }

    const int copyW = std::min(m_width, newWidth);
    const int copyH = std::min(m_height, newHeight);
    const size_t copyRowBytes = static_cast<size_t>(copyW * 4);

    for (int y = 0; y < copyH; ++y) {
        const size_t srcOffset = static_cast<size_t>(y * m_width * 4);
        const size_t dstOffset = static_cast<size_t>(y * newWidth * 4);
        std::memcpy(&newPixels[dstOffset], &m_pixels[srcOffset], copyRowBytes);
    }

    m_width = newWidth;
    m_height = newHeight;
    m_pixels = std::move(newPixels);
    return true;
}

void Canvas::rotate90(bool clockwise) {
    if (m_width <= 0 || m_height <= 0 || m_pixels.empty()) {
        return;
    }
    const int newWidth = m_height;
    const int newHeight = m_width;
    std::vector<uint8_t> newPixels(static_cast<size_t>(newWidth * newHeight * 4));

    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            const int newX = clockwise ? (m_height - 1 - y) : y;
            const int newY = clockwise ? x : (m_width - 1 - x);
            const size_t srcIdx = static_cast<size_t>((y * m_width + x) * 4);
            const size_t dstIdx = static_cast<size_t>((newY * newWidth + newX) * 4);
            newPixels[dstIdx] = m_pixels[srcIdx];
            newPixels[dstIdx + 1] = m_pixels[srcIdx + 1];
            newPixels[dstIdx + 2] = m_pixels[srcIdx + 2];
            newPixels[dstIdx + 3] = m_pixels[srcIdx + 3];
        }
    }

    m_width = newWidth;
    m_height = newHeight;
    m_pixels = std::move(newPixels);
}

void Canvas::flip(bool horizontal) {
    if (m_width <= 0 || m_height <= 0 || m_pixels.empty()) {
        return;
    }
    std::vector<uint8_t> newPixels(m_pixels.size());

    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            const int newX = horizontal ? (m_width - 1 - x) : x;
            const int newY = horizontal ? y : (m_height - 1 - y);
            const size_t srcIdx = static_cast<size_t>((y * m_width + x) * 4);
            const size_t dstIdx = static_cast<size_t>((newY * m_width + newX) * 4);
            newPixels[dstIdx] = m_pixels[srcIdx];
            newPixels[dstIdx + 1] = m_pixels[srcIdx + 1];
            newPixels[dstIdx + 2] = m_pixels[srcIdx + 2];
            newPixels[dstIdx + 3] = m_pixels[srcIdx + 3];
        }
    }

    m_pixels = std::move(newPixels);
}

void Canvas::restore(int width, int height, const std::vector<uint8_t>& pixels) {
    if (width > 0 && height > 0 && pixels.size() == static_cast<size_t>(width * height * 4)) {
        m_width = width;
        m_height = height;
        m_pixels = pixels;
    }
}

const std::vector<uint8_t>& Canvas::rawData() const {
    return m_pixels;
}

std::vector<uint8_t>& Canvas::rawData() {
    return m_pixels;
}

} // namespace golden
