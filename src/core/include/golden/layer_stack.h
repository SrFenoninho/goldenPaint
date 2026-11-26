#pragma once

#include "layer.h"
#include "rect.h"
#include <cstddef>
#include <string>
#include <vector>

namespace golden {

class LayerStack {
public:
    static constexpr size_t DEFAULT_MAX_MEMORY = 1073741824ULL; // 1 GiB
    static constexpr size_t MAX_LAYERS_LIMIT = 64ULL;

    explicit LayerStack(int width, int height, Color background = {255, 255, 255, 255});

    int width() const;
    int height() const;

    size_t layerCount() const;
    int activeIndex() const;
    bool setActiveIndex(int index);

    Layer& activeLayer();
    const Layer& activeLayer() const;

    Layer& layer(size_t index);
    const Layer& layer(size_t index) const;

    size_t maxMemoryBytes() const;
    void setMaxMemoryBytes(size_t bytes);

    size_t bytesPerLayer() const;
    size_t memoryUsage() const;
    size_t maxAllowedLayers() const;
    bool canAddLayer() const;

    bool addLayer(const std::string& name = "", Color background = {0, 0, 0, 0});
    bool insertLayer(size_t index, Layer layer);

    bool removeLayer(size_t index);
    bool removeActiveLayer();

    bool duplicateLayer(size_t index);
    bool duplicateActiveLayer();

    bool reorderLayer(size_t fromIndex, size_t toIndex);
    bool moveLayerUp(size_t index);
    bool moveLayerDown(size_t index);

    bool mergeDown(size_t index);
    bool mergeActiveDown();

    bool resize(int newWidth, int newHeight, Color background = {0, 0, 0, 0}, int offsetX = 0, int offsetY = 0);
    bool crop(const Rect& rect);
    bool resample(int newWidth, int newHeight, bool nearestNeighbor = false);
    void restoreDimensions(int width, int height, const std::vector<std::vector<uint8_t>>& layerPixels);
    void rotate90(bool clockwise);
    void flip(bool horizontal);

    void renderComposite(Canvas& target) const;
    void renderCompositeWithOverride(Canvas& target, size_t overrideIndex, const Canvas& overrideCanvas) const;
    Canvas renderComposite() const;
    Color compositePixel(int x, int y) const;
    Color compositePixelWithOverride(int x, int y, size_t overrideIndex, Color overridePixel) const;

    const Canvas& composite();
    const Canvas& composite() const;
    Rect renderCompositeRegion(const Rect& rect);
    void invalidate(const Rect& rect = {});
    const Rect& dirtyRect() const;
    size_t lastCompositePixelCount() const;

    void setLayerVisibility(size_t index, bool visible);
    void setLayerOpacity(size_t index, float opacity);
    void setLayerBlendMode(size_t index, BlendMode mode);
    void renameLayer(size_t index, const std::string& name);

    const std::string& lastError() const;

private:
    Rect renderCompositeRegionToCache(const Rect& rect) const;
    void updateCompositeCache() const;

    int m_width;
    int m_height;
    size_t m_maxMemoryBytes{DEFAULT_MAX_MEMORY};
    std::vector<Layer> m_layers;
    int m_activeIndex{0};
    mutable std::string m_lastError;

    mutable Canvas m_compositeCache;
    mutable bool m_cacheDirty{false};
    mutable Rect m_dirtyRect{0, 0, 0, 0};
    mutable size_t m_lastCompositePixelCount{0};
};

} // namespace golden
