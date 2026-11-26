#pragma once

#include <cstdint>
#include "golden/canvas.h"

namespace golden {

struct ColorMatrix4x5 {
    float m[20];
};

enum class EffectPreset : int {
    Normal = 0,
    Warm = 1,
    Cool = 2,
    Sepia = 3,
    Monochrome = 4,
    HighContrast = 5,
    VividSaturation = 6,
    Pastel = 7,
    Vintage = 8,
    Mist = 9,
    Night = 10,
    Amber = 11,
    Emerald = 12,
    Cyan = 13,
    Magenta = 14,
    Invert = 15
};

constexpr int kEffectPresetCount = 16;

ColorMatrix4x5 effectMatrix(EffectPreset preset);
const char* effectPresetName(EffectPreset preset);

Color applyColorMatrix(Color src, const ColorMatrix4x5& mat, float intensity);
Color applyEffectColor(Color src, EffectPreset preset, float intensity);
void applyEffect(Canvas& canvas, EffectPreset preset, float intensity);
void applyEffectMasked(Canvas& canvas, EffectPreset preset, float intensity,
                       const Rect& clipBounds, const std::vector<uint8_t>& clipMask);

} // namespace golden
