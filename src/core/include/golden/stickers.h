#pragma once

#include <cstdint>
#include "golden/canvas.h"

namespace golden {

struct StickerTransform {
    float dstX = 0.0f;
    float dstY = 0.0f;
    float dstWidth = 0.0f;
    float dstHeight = 0.0f;
    float rotationDeg = 0.0f;
    bool flipHorizontal = false;
    bool flipVertical = false;
    float opacity = 1.0f;
};

Rect stampTransformedBuffer(Canvas& dst,
                            const uint8_t* srcRgba,
                            int srcWidth,
                            int srcHeight,
                            const StickerTransform& transform);

Rect stampTransformedBuffer(Canvas& dst,
                            const uint8_t* srcRgba,
                            int srcWidth,
                            int srcHeight,
                            float dstX,
                            float dstY,
                            float dstWidth,
                            float dstHeight,
                            float rotationDeg = 0.0f,
                            bool flipHorizontal = false,
                            bool flipVertical = false,
                            float opacity = 1.0f);

} // namespace golden
