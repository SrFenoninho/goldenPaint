#include "golden/canvas.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace golden {

Canvas::Canvas(int width, int height, Color background)
    : m_width((width > 0 && height > 0) ? width : 0),
      m_height((width > 0 && height > 0) ? height : 0),
      m_pixels(static_cast<size_t>(m_width) * static_cast<size_t>(m_height) * 4ULL) {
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
    const size_t offset = (static_cast<size_t>(y) * static_cast<size_t>(m_width) + static_cast<size_t>(x)) * 4ULL;
    return Color{m_pixels[offset], m_pixels[offset + 1], m_pixels[offset + 2], m_pixels[offset + 3]};
}

void Canvas::setPixel(int x, int y, Color color) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
        return;
    }
    const size_t offset = (static_cast<size_t>(y) * static_cast<size_t>(m_width) + static_cast<size_t>(x)) * 4ULL;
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

bool Canvas::resize(int newWidth, int newHeight, Color background, int offsetX, int offsetY) {
    if (newWidth <= 0 || newHeight <= 0) {
        return false;
    }
    if (newWidth == m_width && newHeight == m_height && offsetX == 0 && offsetY == 0) {
        return true;
    }

    std::vector<uint8_t> newPixels(static_cast<size_t>(newWidth) * static_cast<size_t>(newHeight) * 4ULL);
    for (size_t i = 0; i < newPixels.size(); i += 4) {
        newPixels[i] = background.r;
        newPixels[i + 1] = background.g;
        newPixels[i + 2] = background.b;
        newPixels[i + 3] = background.a;
    }

    const int srcX0 = std::max(0, -offsetX);
    const int dstX0 = std::max(0, offsetX);
    const int srcY0 = std::max(0, -offsetY);
    const int dstY0 = std::max(0, offsetY);
    const int copyW = std::min(m_width - srcX0, newWidth - dstX0);
    const int copyH = std::min(m_height - srcY0, newHeight - dstY0);

    if (copyW > 0 && copyH > 0) {
        const size_t copyRowBytes = static_cast<size_t>(copyW) * 4ULL;
        for (int y = 0; y < copyH; ++y) {
            const size_t srcOffset = (static_cast<size_t>(srcY0 + y) * static_cast<size_t>(m_width) + static_cast<size_t>(srcX0)) * 4ULL;
            const size_t dstOffset = (static_cast<size_t>(dstY0 + y) * static_cast<size_t>(newWidth) + static_cast<size_t>(dstX0)) * 4ULL;
            std::memcpy(&newPixels[dstOffset], &m_pixels[srcOffset], copyRowBytes);
        }
    }

    m_width = newWidth;
    m_height = newHeight;
    m_pixels = std::move(newPixels);
    return true;
}

bool Canvas::crop(const Rect& rect) {
    if (rect.width <= 0 || rect.height <= 0 || rect.x < 0 || rect.y < 0 ||
        rect.x > m_width - rect.width || rect.y > m_height - rect.height) {
        return false;
    }
    if (rect.x == 0 && rect.y == 0 && rect.width == m_width && rect.height == m_height) {
        return true;
    }

    std::vector<uint8_t> newPixels(static_cast<size_t>(rect.width) * static_cast<size_t>(rect.height) * 4ULL);
    const size_t rowBytes = static_cast<size_t>(rect.width) * 4ULL;
    for (int y = 0; y < rect.height; ++y) {
        const size_t srcOffset = (static_cast<size_t>(rect.y + y) * static_cast<size_t>(m_width) + static_cast<size_t>(rect.x)) * 4ULL;
        const size_t dstOffset = static_cast<size_t>(y) * rowBytes;
        std::memcpy(&newPixels[dstOffset], &m_pixels[srcOffset], rowBytes);
    }

    m_width = rect.width;
    m_height = rect.height;
    m_pixels = std::move(newPixels);
    return true;
}

bool Canvas::resample(int newWidth, int newHeight, bool nearestNeighbor) {
    if (newWidth <= 0 || newHeight <= 0 || m_width <= 0 || m_height <= 0) {
        return false;
    }
    if (newWidth == m_width && newHeight == m_height) {
        return true;
    }

    std::vector<uint8_t> newPixels(static_cast<size_t>(newWidth) * static_cast<size_t>(newHeight) * 4ULL);
    if (nearestNeighbor) {
        for (int y = 0; y < newHeight; ++y) {
            const int srcY = std::min(static_cast<int>((static_cast<int64_t>(y) * m_height) / newHeight), m_height - 1);
            for (int x = 0; x < newWidth; ++x) {
                const int srcX = std::min(static_cast<int>((static_cast<int64_t>(x) * m_width) / newWidth), m_width - 1);
                const size_t srcIdx = (static_cast<size_t>(srcY) * static_cast<size_t>(m_width) + static_cast<size_t>(srcX)) * 4ULL;
                const size_t dstIdx = (static_cast<size_t>(y) * static_cast<size_t>(newWidth) + static_cast<size_t>(x)) * 4ULL;
                newPixels[dstIdx] = m_pixels[srcIdx];
                newPixels[dstIdx + 1] = m_pixels[srcIdx + 1];
                newPixels[dstIdx + 2] = m_pixels[srcIdx + 2];
                newPixels[dstIdx + 3] = m_pixels[srcIdx + 3];
            }
        }
        m_width = newWidth;
        m_height = newHeight;
        m_pixels = std::move(newPixels);
        return true;
    }

    const double scaleX = static_cast<double>(m_width) / static_cast<double>(newWidth);
    const double scaleY = static_cast<double>(m_height) / static_cast<double>(newHeight);

    for (int y = 0; y < newHeight; ++y) {
        const double srcY = std::clamp((static_cast<double>(y) + 0.5) * scaleY - 0.5, 0.0, static_cast<double>(m_height - 1));
        const int y0 = static_cast<int>(std::floor(srcY));
        const int y1 = std::min(y0 + 1, m_height - 1);
        const double fy = srcY - static_cast<double>(y0);
        const double invFy = 1.0 - fy;

        for (int x = 0; x < newWidth; ++x) {
            const double srcX = std::clamp((static_cast<double>(x) + 0.5) * scaleX - 0.5, 0.0, static_cast<double>(m_width - 1));
            const int x0 = static_cast<int>(std::floor(srcX));
            const int x1 = std::min(x0 + 1, m_width - 1);
            const double fx = srcX - static_cast<double>(x0);
            const double invFx = 1.0 - fx;

            const size_t idx00 = (static_cast<size_t>(y0) * static_cast<size_t>(m_width) + static_cast<size_t>(x0)) * 4ULL;
            const size_t idx10 = (static_cast<size_t>(y0) * static_cast<size_t>(m_width) + static_cast<size_t>(x1)) * 4ULL;
            const size_t idx01 = (static_cast<size_t>(y1) * static_cast<size_t>(m_width) + static_cast<size_t>(x0)) * 4ULL;
            const size_t idx11 = (static_cast<size_t>(y1) * static_cast<size_t>(m_width) + static_cast<size_t>(x1)) * 4ULL;
            const size_t dstIdx = (static_cast<size_t>(y) * static_cast<size_t>(newWidth) + static_cast<size_t>(x)) * 4ULL;

            const double w00 = invFx * invFy;
            const double w10 = fx * invFy;
            const double w01 = invFx * fy;
            const double w11 = fx * fy;

            const double a00 = static_cast<double>(m_pixels[idx00 + 3]) / 255.0;
            const double a10 = static_cast<double>(m_pixels[idx10 + 3]) / 255.0;
            const double a01 = static_cast<double>(m_pixels[idx01 + 3]) / 255.0;
            const double a11 = static_cast<double>(m_pixels[idx11 + 3]) / 255.0;

            const double interpA = w00 * a00 + w10 * a10 + w01 * a01 + w11 * a11;
            const uint8_t outA = static_cast<uint8_t>(std::clamp(std::lround(interpA * 255.0), 0L, 255L));
            if (outA == 0 || interpA <= 0.0) {
                newPixels[dstIdx] = 0;
                newPixels[dstIdx + 1] = 0;
                newPixels[dstIdx + 2] = 0;
                newPixels[dstIdx + 3] = 0;
            } else {
                for (size_t c = 0; c < 3; ++c) {
                    const double prem = w00 * static_cast<double>(m_pixels[idx00 + c]) * a00 +
                                        w10 * static_cast<double>(m_pixels[idx10 + c]) * a10 +
                                        w01 * static_cast<double>(m_pixels[idx01 + c]) * a01 +
                                        w11 * static_cast<double>(m_pixels[idx11 + c]) * a11;
                    newPixels[dstIdx + c] = static_cast<uint8_t>(std::clamp(std::lround(prem / interpA), 0L, 255L));
                }
                newPixels[dstIdx + 3] = outA;
            }
        }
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
    std::vector<uint8_t> newPixels(static_cast<size_t>(newWidth) * static_cast<size_t>(newHeight) * 4ULL);

    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            const int newX = clockwise ? (m_height - 1 - y) : y;
            const int newY = clockwise ? x : (m_width - 1 - x);
            const size_t srcIdx = (static_cast<size_t>(y) * static_cast<size_t>(m_width) + static_cast<size_t>(x)) * 4ULL;
            const size_t dstIdx = (static_cast<size_t>(newY) * static_cast<size_t>(newWidth) + static_cast<size_t>(newX)) * 4ULL;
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
            const size_t srcIdx = (static_cast<size_t>(y) * static_cast<size_t>(m_width) + static_cast<size_t>(x)) * 4ULL;
            const size_t dstIdx = (static_cast<size_t>(newY) * static_cast<size_t>(m_width) + static_cast<size_t>(newX)) * 4ULL;
            newPixels[dstIdx] = m_pixels[srcIdx];
            newPixels[dstIdx + 1] = m_pixels[srcIdx + 1];
            newPixels[dstIdx + 2] = m_pixels[srcIdx + 2];
            newPixels[dstIdx + 3] = m_pixels[srcIdx + 3];
        }
    }

    m_pixels = std::move(newPixels);
}

void Canvas::restore(int width, int height, const std::vector<uint8_t>& pixels) {
    if (width > 0 && height > 0 &&
        pixels.size() == static_cast<size_t>(width) * static_cast<size_t>(height) * 4ULL) {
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
