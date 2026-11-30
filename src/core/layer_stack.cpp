#include "golden/layer_stack.h"

#include <algorithm>
#include <cmath>

namespace golden {

namespace {

float blendChannel(BlendMode mode, float cb, float ct) {
  switch (mode) {
  case BlendMode::Normal:
    return ct;
  case BlendMode::Multiply:
    return (ct * cb) / 255.0f;
  case BlendMode::Screen:
    return 255.0f - ((255.0f - ct) * (255.0f - cb)) / 255.0f;
  case BlendMode::Overlay:
    if (cb < 128.0f) {
      return (2.0f * ct * cb) / 255.0f;
    } else {
      return 255.0f - (2.0f * (255.0f - ct) * (255.0f - cb)) / 255.0f;
    }
  case BlendMode::Difference:
    return std::abs(cb - ct);
  case BlendMode::Darken:
    return std::min(ct, cb);
  case BlendMode::Lighten:
    return std::max(ct, cb);
  }
  return ct;
}

void compositeOver(uint8_t *dst, const uint8_t *src, float layerOpacity,
                   BlendMode mode) {
  const float srcA = static_cast<float>(src[3]);
  if (srcA <= 0.0f || layerOpacity <= 0.0f) {
    return;
  }

  const float a_t = (srcA / 255.0f) * layerOpacity;
  const float a_b = static_cast<float>(dst[3]) / 255.0f;
  const float a_o = a_t + a_b * (1.0f - a_t);

  if (a_o <= 0.0f) {
    dst[0] = dst[1] = dst[2] = dst[3] = 0;
    return;
  }

  for (int c = 0; c < 3; ++c) {
    const float ct = static_cast<float>(src[c]);
    const float cb = static_cast<float>(dst[c]);
    const float cm = blendChannel(mode, cb, ct);
    const float co =
        (a_t * (1.0f - a_b) * ct + a_t * a_b * cm + (1.0f - a_t) * a_b * cb) /
        a_o;
    dst[c] = static_cast<uint8_t>(std::clamp(std::round(co), 0.0f, 255.0f));
  }
  const uint8_t outAlpha =
      static_cast<uint8_t>(std::clamp(std::round(a_o * 255.0f), 0.0f, 255.0f));
  if (outAlpha == 0) {
    dst[0] = dst[1] = dst[2] = dst[3] = 0;
  } else {
    dst[3] = outAlpha;
  }
}

bool exceedsMemoryLimit(int width, int height, size_t layerCount,
                        size_t maxBytes) {
  if (width <= 0 || height <= 0 || layerCount == 0) {
    return false;
  }
  const size_t maxBytesPerLayer = maxBytes / layerCount;
  const size_t maxPixelsPerLayer = maxBytesPerLayer / 4ULL;
  return static_cast<size_t>(width) >
         maxPixelsPerLayer / static_cast<size_t>(height);
}

} // namespace

LayerStack::LayerStack(int width, int height, Color background)
    : m_width(std::max(1, width)), m_height(std::max(1, height)),
      m_compositeCache(m_width, m_height, background) {
  m_layers.emplace_back(m_width, m_height, "Fundo", background);
  m_cacheDirty = false;
  m_dirtyRect = {0, 0, 0, 0};
  m_lastCompositePixelCount = static_cast<size_t>(m_width) * m_height;
}

int LayerStack::width() const { return m_width; }

int LayerStack::height() const { return m_height; }

size_t LayerStack::layerCount() const { return m_layers.size(); }

int LayerStack::activeIndex() const { return m_activeIndex; }

bool LayerStack::setActiveIndex(int index) {
  if (index < 0 || index >= static_cast<int>(m_layers.size())) {
    return false;
  }
  m_activeIndex = index;
  return true;
}

Layer &LayerStack::activeLayer() { return m_layers[m_activeIndex]; }

const Layer &LayerStack::activeLayer() const { return m_layers[m_activeIndex]; }

Layer &LayerStack::layer(size_t index) { return m_layers[index]; }

const Layer &LayerStack::layer(size_t index) const { return m_layers[index]; }

size_t LayerStack::maxMemoryBytes() const { return m_maxMemoryBytes; }

void LayerStack::setMaxMemoryBytes(size_t bytes) { m_maxMemoryBytes = bytes; }

size_t LayerStack::bytesPerLayer() const {
  return static_cast<size_t>(m_width) * static_cast<size_t>(m_height) * 4ULL;
}

size_t LayerStack::memoryUsage() const {
  return m_layers.size() * bytesPerLayer();
}

size_t LayerStack::maxAllowedLayers() const {
  const size_t bpl = bytesPerLayer();
  if (bpl == 0) {
    return 1ULL;
  }
  const size_t calculated = m_maxMemoryBytes / bpl;
  const size_t dynamicLimit = std::max<size_t>(1ULL, calculated);
  return std::min<size_t>(MAX_LAYERS_LIMIT, dynamicLimit);
}

bool LayerStack::canAddLayer() const {
  if (m_layers.size() >= maxAllowedLayers()) {
    return false;
  }
  if ((m_layers.size() + 1) * bytesPerLayer() > m_maxMemoryBytes) {
    return false;
  }
  return true;
}

bool LayerStack::addLayer(const std::string &name, Color background) {
  if (!canAddLayer()) {
    m_lastError = "Limite de memória de camadas atingido (1 GiB)";
    return false;
  }
  const size_t insertIndex = static_cast<size_t>(m_activeIndex + 1);
  std::string layerName =
      name.empty() ? ("Camada " + std::to_string(m_layers.size() + 1)) : name;
  m_layers.emplace(m_layers.begin() + insertIndex, m_width, m_height,
                   std::move(layerName), background);
  m_activeIndex = static_cast<int>(insertIndex);
  invalidate();
  return true;
}

bool LayerStack::insertLayer(size_t index, Layer layer) {
  if (!canAddLayer()) {
    m_lastError = "Limite de memória de camadas atingido (1 GiB)";
    return false;
  }
  if (layer.canvas().width() != m_width || layer.canvas().height() != m_height ||
      layer.canvas().rawData().size() != bytesPerLayer()) {
    m_lastError = "Dimensões da camada incompatíveis com a pilha";
    return false;
  }
  if (index > m_layers.size()) {
    index = m_layers.size();
  }
  m_layers.insert(m_layers.begin() + index, std::move(layer));
  if (m_activeIndex >= static_cast<int>(index)) {
    m_activeIndex++;
  }
  invalidate();
  return true;
}

bool LayerStack::removeLayer(size_t index) {
  if (m_layers.size() <= 1) {
    m_lastError = "Não é permitido eliminar a única camada restante";
    return false;
  }
  if (index >= m_layers.size()) {
    return false;
  }
  m_layers.erase(m_layers.begin() + index);
  if (static_cast<int>(index) < m_activeIndex) {
    m_activeIndex--;
  } else if (m_activeIndex >= static_cast<int>(m_layers.size())) {
    m_activeIndex = static_cast<int>(m_layers.size()) - 1;
  }
  invalidate();
  return true;
}

bool LayerStack::removeActiveLayer() {
  return removeLayer(static_cast<size_t>(m_activeIndex));
}

bool LayerStack::duplicateLayer(size_t index) {
    if (!canAddLayer()) {
        m_lastError = "Limite de memória de camadas atingido (1 GiB)";
        return false;
    }
    if (index >= m_layers.size()) {
        return false;
    }
    Layer clone = m_layers[index];
    clone.setName(m_layers[index].name() + " (cópia)");
    const size_t insertIndex = index + 1;
    m_layers.insert(m_layers.begin() + insertIndex, std::move(clone));
    m_activeIndex = static_cast<int>(insertIndex);
    invalidate();
    return true;
}

bool LayerStack::duplicateActiveLayer() {
  return duplicateLayer(static_cast<size_t>(m_activeIndex));
}

bool LayerStack::reorderLayer(size_t fromIndex, size_t toIndex) {
  if (fromIndex >= m_layers.size() || toIndex >= m_layers.size()) {
    return false;
  }
  if (fromIndex == toIndex) {
    return true;
  }
  Layer moved = std::move(m_layers[fromIndex]);
  m_layers.erase(m_layers.begin() + fromIndex);
  m_layers.insert(m_layers.begin() + toIndex, std::move(moved));

  if (m_activeIndex == static_cast<int>(fromIndex)) {
    m_activeIndex = static_cast<int>(toIndex);
  } else if (fromIndex < static_cast<size_t>(m_activeIndex) &&
             toIndex >= static_cast<size_t>(m_activeIndex)) {
    m_activeIndex--;
  } else if (fromIndex > static_cast<size_t>(m_activeIndex) &&
             toIndex <= static_cast<size_t>(m_activeIndex)) {
    m_activeIndex++;
  }
  invalidate();
  return true;
}

bool LayerStack::moveLayerUp(size_t index) {
  if (index + 1 >= m_layers.size()) {
    return false;
  }
  return reorderLayer(index, index + 1);
}

bool LayerStack::moveLayerDown(size_t index) {
  if (index == 0 || index >= m_layers.size()) {
    return false;
  }
  return reorderLayer(index, index - 1);
}

bool LayerStack::mergeDown(size_t index) {
  if (index == 0 || index >= m_layers.size()) {
    return false;
  }

  Layer &botLayer = m_layers[index - 1];
  const Layer &topLayer = m_layers[index];
  const bool topActive = topLayer.isVisible() && topLayer.opacity() > 0.0f;

  if (!botLayer.isVisible()) {
    if (topActive) {
      botLayer.canvas() = topLayer.canvas();
      botLayer.setVisible(true);
      botLayer.setOpacity(topLayer.opacity());
      botLayer.setBlendMode(topLayer.blendMode());
    }
  } else if (topActive) {
    const float botOpacity = botLayer.opacity();
    const size_t totalPixels = static_cast<size_t>(m_width) * static_cast<size_t>(m_height);
    const auto &topData = topLayer.canvas().rawData();

    if (botLayer.blendMode() != BlendMode::Normal) {
      if (index - 1 == 0) {
        if (botOpacity < 1.0f) {
          auto &botData = botLayer.canvas().rawData();
          for (size_t i = 0; i < totalPixels; ++i) {
            const uint8_t newA = static_cast<uint8_t>(
                std::clamp(std::round(static_cast<float>(botData[i * 4 + 3]) * botOpacity), 0.0f, 255.0f));
            if (newA == 0) {
              botData[i * 4 + 0] = botData[i * 4 + 1] = botData[i * 4 + 2] = botData[i * 4 + 3] = 0;
            } else {
              botData[i * 4 + 3] = newA;
            }
          }
          botLayer.setOpacity(1.0f);
        }
        auto &botData = botLayer.canvas().rawData();
        for (size_t i = 0; i < totalPixels; ++i) {
          compositeOver(&botData[i * 4], &topData[i * 4], topLayer.opacity(), topLayer.blendMode());
        }
        botLayer.setBlendMode(BlendMode::Normal);
      } else {
        std::vector<uint8_t> belowData(totalPixels * 4ULL, 0);
        for (size_t li = 0; li + 1 < index; ++li) {
          const auto &l = m_layers[li];
          if (!l.isVisible() || l.opacity() <= 0.0f) {
            continue;
          }
          const auto &srcData = l.canvas().rawData();
          for (size_t i = 0; i < totalPixels; ++i) {
            compositeOver(&belowData[i * 4ULL], &srcData[i * 4ULL], l.opacity(), l.blendMode());
          }
        }
        auto &botData = botLayer.canvas().rawData();
        const BlendMode botMode = botLayer.blendMode();
        for (size_t i = 0; i < totalPixels; ++i) {
          const size_t off = i * 4ULL;
          const bool botHas = (botData[off + 3] > 0 && botOpacity > 0.0f);
          const bool topHas = (topData[off + 3] > 0);
          if (!botHas && !topHas) {
            botData[off + 0] = botData[off + 1] = botData[off + 2] = botData[off + 3] = 0;
            continue;
          }
          uint8_t px[4] = {belowData[off], belowData[off + 1], belowData[off + 2], belowData[off + 3]};
          if (botHas) {
            compositeOver(px, &botData[off], botOpacity, botMode);
          }
          if (topHas) {
            compositeOver(px, &topData[off], topLayer.opacity(), topLayer.blendMode());
          }
          if (belowData[off + 3] > 0 && belowData[off + 3] < 255) {
            const float aB = static_cast<float>(belowData[off + 3]) / 255.0f;
            const float aO = static_cast<float>(px[3]) / 255.0f;
            const float denom = 1.0f - aB;
            const float aM = (denom > 1e-6f) ? std::clamp((aO - aB) / denom, 0.0f, 1.0f) : 1.0f;
            if (aM <= 1e-6f) {
              botData[off + 0] = botData[off + 1] = botData[off + 2] = botData[off + 3] = 0;
            } else {
              const float invAM = 1.0f - aM;
              for (int c = 0; c < 3; ++c) {
                const float cO = static_cast<float>(px[c]);
                const float cB = static_cast<float>(belowData[off + c]);
                const float cM = (aO * cO - invAM * aB * cB) / aM;
                botData[off + c] = static_cast<uint8_t>(std::clamp(std::round(cM), 0.0f, 255.0f));
              }
              botData[off + 3] = static_cast<uint8_t>(std::clamp(std::round(aM * 255.0f), 0.0f, 255.0f));
            }
          } else {
            botData[off + 0] = px[0];
            botData[off + 1] = px[1];
            botData[off + 2] = px[2];
            botData[off + 3] = px[3];
          }
        }
        botLayer.setOpacity(1.0f);
        botLayer.setBlendMode(BlendMode::Normal);
      }
    } else {
      if (botOpacity < 1.0f) {
        auto &botData = botLayer.canvas().rawData();
        for (size_t i = 0; i < totalPixels; ++i) {
          const uint8_t newA = static_cast<uint8_t>(
              std::clamp(std::round(static_cast<float>(botData[i * 4 + 3]) * botOpacity), 0.0f, 255.0f));
          if (newA == 0) {
            botData[i * 4 + 0] = botData[i * 4 + 1] = botData[i * 4 + 2] = botData[i * 4 + 3] = 0;
          } else {
            botData[i * 4 + 3] = newA;
          }
        }
        botLayer.setOpacity(1.0f);
      }

      auto &botData = botLayer.canvas().rawData();
      for (size_t i = 0; i < totalPixels; ++i) {
        compositeOver(&botData[i * 4], &topData[i * 4], topLayer.opacity(),
                      topLayer.blendMode());
      }
    }
  }

  m_layers.erase(m_layers.begin() + index);
  if (m_activeIndex >= static_cast<int>(index)) {
    m_activeIndex--;
  }
  invalidate();
  return true;
}

bool LayerStack::mergeActiveDown() {
  return mergeDown(static_cast<size_t>(m_activeIndex));
}

bool LayerStack::resize(int newWidth, int newHeight, Color background, int offsetX, int offsetY) {
  if (newWidth <= 0 || newHeight <= 0) {
    return false;
  }
  if (exceedsMemoryLimit(newWidth, newHeight, m_layers.size(), m_maxMemoryBytes)) {
    m_lastError = "Limite de memória de camadas atingido (1 GiB)";
    return false;
  }
  std::vector<Canvas> staged;
  staged.reserve(m_layers.size());
  for (size_t i = 0; i < m_layers.size(); ++i) {
    Canvas copy = m_layers[i].canvas();
    const Color bg = (i == 0) ? background : Color{0, 0, 0, 0};
    copy.resize(newWidth, newHeight, bg, offsetX, offsetY);
    staged.push_back(std::move(copy));
  }
  Canvas nextCache(newWidth, newHeight, {0, 0, 0, 0});
  for (size_t i = 0; i < m_layers.size(); ++i) {
    m_layers[i].canvas() = std::move(staged[i]);
  }
  m_width = newWidth;
  m_height = newHeight;
  m_compositeCache = std::move(nextCache);
  invalidate();
  return true;
}

bool LayerStack::crop(const Rect &rect) {
  if (rect.width <= 0 || rect.height <= 0 || rect.x < 0 || rect.y < 0 ||
      rect.x > m_width - rect.width || rect.y > m_height - rect.height) {
    m_lastError = "Retângulo de recorte inválido ou fora dos limites da tela";
    return false;
  }
  if (exceedsMemoryLimit(rect.width, rect.height, m_layers.size(), m_maxMemoryBytes)) {
    m_lastError = "Limite de memória de camadas atingido (1 GiB)";
    return false;
  }
  std::vector<Canvas> staged;
  staged.reserve(m_layers.size());
  for (const auto &layer : m_layers) {
    Canvas copy = layer.canvas();
    if (!copy.crop(rect)) {
      return false;
    }
    staged.push_back(std::move(copy));
  }
  Canvas nextCache(rect.width, rect.height, {0, 0, 0, 0});
  for (size_t i = 0; i < m_layers.size(); ++i) {
    m_layers[i].canvas() = std::move(staged[i]);
  }
  m_width = rect.width;
  m_height = rect.height;
  m_compositeCache = std::move(nextCache);
  invalidate();
  return true;
}

bool LayerStack::resample(int newWidth, int newHeight, bool nearestNeighbor) {
  if (newWidth <= 0 || newHeight <= 0) {
    m_lastError = "Dimensões inválidas para reamostragem";
    return false;
  }
  if (exceedsMemoryLimit(newWidth, newHeight, m_layers.size(), m_maxMemoryBytes)) {
    m_lastError = "Limite de memória de camadas atingido (1 GiB)";
    return false;
  }
  std::vector<Canvas> staged;
  staged.reserve(m_layers.size());
  for (const auto &layer : m_layers) {
    Canvas copy = layer.canvas();
    if (!copy.resample(newWidth, newHeight, nearestNeighbor)) {
      return false;
    }
    staged.push_back(std::move(copy));
  }
  Canvas nextCache(newWidth, newHeight, {0, 0, 0, 0});
  for (size_t i = 0; i < m_layers.size(); ++i) {
    m_layers[i].canvas() = std::move(staged[i]);
  }
  m_width = newWidth;
  m_height = newHeight;
  m_compositeCache = std::move(nextCache);
  invalidate();
  return true;
}

void LayerStack::restoreDimensions(
    int width, int height,
    const std::vector<std::vector<uint8_t>> &layerPixels) {
  if (width <= 0 || height <= 0 || layerPixels.size() != m_layers.size()) {
    return;
  }
  const size_t expectedBytes =
      static_cast<size_t>(width) * static_cast<size_t>(height) * 4ULL;
  for (const auto &pixels : layerPixels) {
    if (pixels.size() != expectedBytes) {
      return;
    }
  }
  m_width = width;
  m_height = height;
  for (size_t i = 0; i < m_layers.size(); ++i) {
    m_layers[i].canvas().restore(width, height, layerPixels[i]);
  }
  m_compositeCache.resize(width, height, {0, 0, 0, 0});
  invalidate();
}

void LayerStack::rotate90(bool clockwise) {
  if (m_width <= 0 || m_height <= 0 || m_layers.empty()) {
    return;
  }
  for (auto &layer : m_layers) {
    layer.canvas().rotate90(clockwise);
  }
  std::swap(m_width, m_height);
  m_compositeCache.resize(m_width, m_height, {0, 0, 0, 0});
  invalidate();
}

void LayerStack::flip(bool horizontal) {
  if (m_width <= 0 || m_height <= 0 || m_layers.empty()) {
    return;
  }
  for (auto &layer : m_layers) {
    layer.canvas().flip(horizontal);
  }
  invalidate();
}

void LayerStack::renderComposite(Canvas &target) const {
  const size_t totalPixels =
      static_cast<size_t>(m_width) * static_cast<size_t>(m_height);
  if (m_width <= 0 || m_height <= 0 || target.width() != m_width ||
      target.height() != m_height ||
      target.rawData().size() < totalPixels * 4ULL) {
    m_lastCompositePixelCount = 0;
    return;
  }
  target.clear({0, 0, 0, 0});
  auto &dstData = target.rawData();

  for (const auto &layer : m_layers) {
    if (!layer.isVisible() || layer.opacity() <= 0.0f) {
      continue;
    }
    const auto &srcData = layer.canvas().rawData();
    if (srcData.size() < totalPixels * 4ULL) {
      continue;
    }
    const float opacity = layer.opacity();
    const BlendMode mode = layer.blendMode();

    for (size_t i = 0; i < totalPixels; ++i) {
      compositeOver(&dstData[i * 4ULL], &srcData[i * 4ULL], opacity, mode);
    }
  }
  m_lastCompositePixelCount = totalPixels;
}

void LayerStack::renderCompositeWithOverride(Canvas &target, size_t overrideIndex,
                                             const Canvas &overrideCanvas) const {
  const size_t totalPixels =
      static_cast<size_t>(m_width) * static_cast<size_t>(m_height);
  if (m_width <= 0 || m_height <= 0 || target.width() != m_width ||
      target.height() != m_height ||
      target.rawData().size() < totalPixels * 4ULL) {
    m_lastCompositePixelCount = 0;
    return;
  }
  target.clear({0, 0, 0, 0});
  auto &dstData = target.rawData();
  const bool validOverride =
      overrideCanvas.width() == m_width && overrideCanvas.height() == m_height &&
      overrideCanvas.rawData().size() == totalPixels * 4ULL;

  for (size_t li = 0; li < m_layers.size(); ++li) {
    const auto &layer = m_layers[li];
    if (!layer.isVisible() || layer.opacity() <= 0.0f) {
      continue;
    }
    const auto &srcData =
        (li == overrideIndex && validOverride) ? overrideCanvas.rawData() : layer.canvas().rawData();
    if (srcData.size() < totalPixels * 4ULL) {
      continue;
    }
    const float opacity = layer.opacity();
    const BlendMode mode = layer.blendMode();

    for (size_t i = 0; i < totalPixels; ++i) {
      compositeOver(&dstData[i * 4ULL], &srcData[i * 4ULL], opacity, mode);
    }
  }
  m_lastCompositePixelCount = totalPixels;
}

Canvas LayerStack::renderComposite() const {
  Canvas target(m_width, m_height, {0, 0, 0, 0});
  renderComposite(target);
  return target;
}

Color LayerStack::compositePixel(int x, int y) const {
  if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
    return {0, 0, 0, 0};
  }
  uint8_t pixel[4] = {0, 0, 0, 0};
  const size_t offset = (static_cast<size_t>(y) * m_width + x) * 4;

  for (const auto &layer : m_layers) {
    if (!layer.isVisible() || layer.opacity() <= 0.0f) {
      continue;
    }
    const auto &srcData = layer.canvas().rawData();
    compositeOver(pixel, &srcData[offset], layer.opacity(), layer.blendMode());
  }
  return {pixel[0], pixel[1], pixel[2], pixel[3]};
}

Color LayerStack::compositePixelWithOverride(int x, int y, size_t overrideIndex,
                                             Color overridePixel) const {
  if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
    return {0, 0, 0, 0};
  }
  uint8_t pixel[4] = {0, 0, 0, 0};
  const size_t offset = (static_cast<size_t>(y) * static_cast<size_t>(m_width) + static_cast<size_t>(x)) * 4ULL;
  const uint8_t overrideBytes[4] = {overridePixel.r, overridePixel.g, overridePixel.b, overridePixel.a};

  for (size_t li = 0; li < m_layers.size(); ++li) {
    const auto &layer = m_layers[li];
    if (!layer.isVisible() || layer.opacity() <= 0.0f) {
      continue;
    }
    const uint8_t *srcPtr = (li == overrideIndex) ? overrideBytes : &layer.canvas().rawData()[offset];
    compositeOver(pixel, srcPtr, layer.opacity(), layer.blendMode());
  }
  return {pixel[0], pixel[1], pixel[2], pixel[3]};
}

void LayerStack::updateCompositeCache() const {
  if (!m_cacheDirty) {
    return;
  }
  const Rect bounds{0, 0, m_width, m_height};
  const Rect clipped = m_dirtyRect.intersect(bounds);
  if (m_dirtyRect.isEmpty() || clipped == bounds) {
    renderComposite(m_compositeCache);
  } else {
    renderCompositeRegionToCache(clipped);
  }
  m_cacheDirty = false;
  m_dirtyRect = {0, 0, 0, 0};
}

const Canvas &LayerStack::composite() {
  updateCompositeCache();
  return m_compositeCache;
}

const Canvas &LayerStack::composite() const {
  updateCompositeCache();
  return m_compositeCache;
}

Rect LayerStack::renderCompositeRegionToCache(const Rect &rect) const {
  const Rect bounds{0, 0, m_width, m_height};
  const Rect valid = rect.intersect(bounds);
  if (valid.isEmpty()) {
    m_lastCompositePixelCount = 0;
    return {0, 0, 0, 0};
  }

  m_lastCompositePixelCount =
      static_cast<size_t>(valid.width) * static_cast<size_t>(valid.height);
  auto &dstData = m_compositeCache.rawData();

  for (int y = valid.y; y < valid.y + valid.height; ++y) {
    const size_t rowOffset = static_cast<size_t>(y) * static_cast<size_t>(m_width) * 4ULL;
    for (int x = valid.x; x < valid.x + valid.width; ++x) {
      const size_t pxOffset = rowOffset + static_cast<size_t>(x) * 4ULL;
      dstData[pxOffset] = 0;
      dstData[pxOffset + 1] = 0;
      dstData[pxOffset + 2] = 0;
      dstData[pxOffset + 3] = 0;

      for (const auto &layer : m_layers) {
        if (!layer.isVisible() || layer.opacity() <= 0.0f) {
          continue;
        }
        const auto &srcData = layer.canvas().rawData();
        compositeOver(&dstData[pxOffset], &srcData[pxOffset], layer.opacity(),
                      layer.blendMode());
      }
    }
  }
  return valid;
}

Rect LayerStack::renderCompositeRegion(const Rect &rect) {
  return renderCompositeRegionToCache(rect);
}

void LayerStack::invalidate(const Rect &rect) {
  if (rect.isEmpty()) {
    m_dirtyRect = {0, 0, m_width, m_height};
  } else {
    m_dirtyRect = m_dirtyRect.unite(rect);
  }
  m_cacheDirty = true;
}

const Rect &LayerStack::dirtyRect() const { return m_dirtyRect; }

size_t LayerStack::lastCompositePixelCount() const {
  return m_lastCompositePixelCount;
}

void LayerStack::setLayerVisibility(size_t index, bool visible) {
  if (index < m_layers.size() && m_layers[index].isVisible() != visible) {
    m_layers[index].setVisible(visible);
    invalidate();
  }
}

void LayerStack::setLayerOpacity(size_t index, float opacity) {
  if (index < m_layers.size()) {
    m_layers[index].setOpacity(opacity);
    invalidate();
  }
}

void LayerStack::setLayerBlendMode(size_t index, BlendMode mode) {
  if (index < m_layers.size() && m_layers[index].blendMode() != mode) {
    m_layers[index].setBlendMode(mode);
    invalidate();
  }
}

void LayerStack::renameLayer(size_t index, const std::string &name) {
  if (index < m_layers.size()) {
    m_layers[index].setName(name);
  }
}

const std::string &LayerStack::lastError() const { return m_lastError; }

} // namespace golden
