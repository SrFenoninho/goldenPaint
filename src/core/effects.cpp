#include "golden/effects.h"

#include <algorithm>
#include <cmath>

namespace golden {

ColorMatrix4x5 effectMatrix(EffectPreset preset) {
    switch (preset) {
    case EffectPreset::Normal:
        return {{
            1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f, 0.0f
        }};
    case EffectPreset::Warm:
        return {{
            1.12f, 0.04f, 0.00f, 0.0f,  0.02f,
            0.02f, 1.03f, 0.00f, 0.0f,  0.01f,
            0.00f, 0.00f, 0.86f, 0.0f, -0.02f,
            0.00f, 0.00f, 0.00f, 1.0f,  0.00f
        }};
    case EffectPreset::Cool:
        return {{
            0.88f, 0.00f, 0.02f, 0.0f, -0.02f,
            0.00f, 1.02f, 0.03f, 0.0f,  0.01f,
            0.02f, 0.05f, 1.14f, 0.0f,  0.03f,
            0.00f, 0.00f, 0.00f, 1.0f,  0.00f
        }};
    case EffectPreset::Sepia:
        return {{
            0.393f, 0.769f, 0.189f, 0.0f, 0.0f,
            0.349f, 0.686f, 0.168f, 0.0f, 0.0f,
            0.272f, 0.534f, 0.131f, 0.0f, 0.0f,
            0.000f, 0.000f, 0.000f, 1.0f, 0.0f
        }};
    case EffectPreset::Monochrome:
        return {{
            0.2126f, 0.7152f, 0.0722f, 0.0f, 0.0f,
            0.2126f, 0.7152f, 0.0722f, 0.0f, 0.0f,
            0.2126f, 0.7152f, 0.0722f, 0.0f, 0.0f,
            0.0000f, 0.0000f, 0.0000f, 1.0f, 0.0f
        }};
    case EffectPreset::HighContrast:
        return {{
            1.5f, 0.0f, 0.0f, 0.0f, -0.25f,
            0.0f, 1.5f, 0.0f, 0.0f, -0.25f,
            0.0f, 0.0f, 1.5f, 0.0f, -0.25f,
            0.0f, 0.0f, 0.0f, 1.0f,  0.00f
        }};
    case EffectPreset::VividSaturation:
        return {{
             1.62992f, -0.57216f, -0.05776f, 0.0f, 0.0f,
            -0.17008f,  1.22784f, -0.05776f, 0.0f, 0.0f,
            -0.17008f, -0.57216f,  1.74224f, 0.0f, 0.0f,
             0.00000f,  0.00000f,  0.00000f, 1.0f, 0.0f
        }};
    case EffectPreset::Pastel:
        return {{
            0.75f, 0.15f, 0.10f, 0.0f, 0.12f,
            0.12f, 0.76f, 0.12f, 0.0f, 0.12f,
            0.12f, 0.15f, 0.73f, 0.0f, 0.14f,
            0.00f, 0.00f, 0.00f, 1.0f, 0.00f
        }};
    case EffectPreset::Vintage:
        return {{
            0.62f, 0.32f, 0.12f, 0.0f, 0.05f,
            0.22f, 0.64f, 0.14f, 0.0f, 0.03f,
            0.16f, 0.28f, 0.48f, 0.0f, 0.06f,
            0.00f, 0.00f, 0.00f, 1.0f, 0.00f
        }};
    case EffectPreset::Mist:
        return {{
            0.68f, 0.08f, 0.08f, 0.0f, 0.20f,
            0.08f, 0.68f, 0.08f, 0.0f, 0.21f,
            0.08f, 0.08f, 0.70f, 0.0f, 0.23f,
            0.00f, 0.00f, 0.00f, 1.0f, 0.00f
        }};
    case EffectPreset::Night:
        return {{
            0.32f, 0.12f, 0.06f, 0.0f, -0.03f,
            0.10f, 0.42f, 0.12f, 0.0f, -0.01f,
            0.14f, 0.28f, 0.66f, 0.0f,  0.05f,
            0.00f, 0.00f, 0.00f, 1.0f,  0.00f
        }};
    case EffectPreset::Amber:
        return {{
            0.42f, 0.68f, 0.14f, 0.0f,  0.04f,
            0.28f, 0.54f, 0.10f, 0.0f,  0.01f,
            0.08f, 0.18f, 0.06f, 0.0f, -0.02f,
            0.00f, 0.00f, 0.00f, 1.0f,  0.00f
        }};
    case EffectPreset::Emerald:
        return {{
            0.16f, 0.30f, 0.08f, 0.0f, -0.02f,
            0.22f, 0.78f, 0.18f, 0.0f,  0.03f,
            0.12f, 0.38f, 0.48f, 0.0f,  0.02f,
            0.00f, 0.00f, 0.00f, 1.0f,  0.00f
        }};
    case EffectPreset::Cyan:
        return {{
            0.12f, 0.26f, 0.14f, 0.0f, -0.02f,
            0.20f, 0.72f, 0.22f, 0.0f,  0.02f,
            0.22f, 0.68f, 0.42f, 0.0f,  0.04f,
            0.00f, 0.00f, 0.00f, 1.0f,  0.00f
        }};
    case EffectPreset::Magenta:
        return {{
            0.64f, 0.36f, 0.24f, 0.0f,  0.03f,
            0.14f, 0.32f, 0.16f, 0.0f, -0.02f,
            0.34f, 0.46f, 0.52f, 0.0f,  0.04f,
            0.00f, 0.00f, 0.00f, 1.0f,  0.00f
        }};
    case EffectPreset::Invert:
        return {{
            -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
             0.0f, -1.0f,  0.0f, 0.0f, 1.0f,
             0.0f,  0.0f, -1.0f, 0.0f, 1.0f,
             0.0f,  0.0f,  0.0f, 1.0f, 0.0f
        }};
    }
    return {{
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 0.0f
    }};
}

const char* effectPresetName(EffectPreset preset) {
    switch (preset) {
    case EffectPreset::Normal: return "Normal";
    case EffectPreset::Warm: return "Quente";
    case EffectPreset::Cool: return "Frio";
    case EffectPreset::Sepia: return "Sépia";
    case EffectPreset::Monochrome: return "Monocromático";
    case EffectPreset::HighContrast: return "Alto Contraste";
    case EffectPreset::VividSaturation: return "Saturação Viva";
    case EffectPreset::Pastel: return "Pastel";
    case EffectPreset::Vintage: return "Vintage";
    case EffectPreset::Mist: return "Névoa";
    case EffectPreset::Night: return "Noturno";
    case EffectPreset::Amber: return "Âmbar";
    case EffectPreset::Emerald: return "Esmeralda";
    case EffectPreset::Cyan: return "Ciano";
    case EffectPreset::Magenta: return "Magenta";
    case EffectPreset::Invert: return "Inversão";
    }
    return "Normal";
}

Color applyColorMatrix(Color src, const ColorMatrix4x5& mat, float intensity) {
    const double t = std::clamp(static_cast<double>(intensity), 0.0, 1.0);
    if (t <= 0.0) {
        return src;
    }

    const double r = static_cast<double>(src.r) / 255.0;
    const double g = static_cast<double>(src.g) / 255.0;
    const double b = static_cast<double>(src.b) / 255.0;
    const double a = static_cast<double>(src.a) / 255.0;

    const double fr = std::clamp(mat.m[0] * r + mat.m[1] * g + mat.m[2] * b + mat.m[3] * a + mat.m[4], 0.0, 1.0);
    const double fg = std::clamp(mat.m[5] * r + mat.m[6] * g + mat.m[7] * b + mat.m[8] * a + mat.m[9], 0.0, 1.0);
    const double fb = std::clamp(mat.m[10] * r + mat.m[11] * g + mat.m[12] * b + mat.m[13] * a + mat.m[14], 0.0, 1.0);
    const double fa = std::clamp(mat.m[15] * r + mat.m[16] * g + mat.m[17] * b + mat.m[18] * a + mat.m[19], 0.0, 1.0);

    const double outR = (1.0 - t) * r + t * fr;
    const double outG = (1.0 - t) * g + t * fg;
    const double outB = (1.0 - t) * b + t * fb;
    const double outA = (1.0 - t) * a + t * fa;

    return Color{
        static_cast<uint8_t>(std::clamp(std::lround(outR * 255.0), 0L, 255L)),
        static_cast<uint8_t>(std::clamp(std::lround(outG * 255.0), 0L, 255L)),
        static_cast<uint8_t>(std::clamp(std::lround(outB * 255.0), 0L, 255L)),
        static_cast<uint8_t>(std::clamp(std::lround(outA * 255.0), 0L, 255L))
    };
}

Color applyEffectColor(Color src, EffectPreset preset, float intensity) {
    if (preset == EffectPreset::Normal || intensity <= 0.0f) {
        return src;
    }
    return applyColorMatrix(src, effectMatrix(preset), intensity);
}

void applyEffect(Canvas& canvas, EffectPreset preset, float intensity) {
    if (preset == EffectPreset::Normal || intensity <= 0.0f) {
        return;
    }
    const ColorMatrix4x5 mat = effectMatrix(preset);
    auto& raw = canvas.rawData();
    for (size_t i = 0; i + 3 < raw.size(); i += 4) {
        if (raw[i + 3] == 0) {
            continue;
        }
        const Color out = applyColorMatrix(Color{raw[i], raw[i + 1], raw[i + 2], raw[i + 3]}, mat, intensity);
        raw[i] = out.r;
        raw[i + 1] = out.g;
        raw[i + 2] = out.b;
        raw[i + 3] = out.a;
    }
}

void applyEffectMasked(Canvas& canvas, EffectPreset preset, float intensity,
                       const Rect& clipBounds, const std::vector<uint8_t>& clipMask) {
    if (preset == EffectPreset::Normal || intensity <= 0.0f) {
        return;
    }
    const int cw = canvas.width();
    const int ch = canvas.height();
    if (cw <= 0 || ch <= 0 || clipBounds.width <= 0 || clipBounds.height <= 0) {
        return;
    }
    const int x0 = std::max(0, clipBounds.x);
    const int y0 = std::max(0, clipBounds.y);
    const int x1 = std::min(cw, clipBounds.x + clipBounds.width);
    const int y1 = std::min(ch, clipBounds.y + clipBounds.height);
    if (x1 <= x0 || y1 <= y0) {
        return;
    }
    const bool hasMask = !clipMask.empty() &&
                         clipMask.size() >= static_cast<size_t>(clipBounds.width) *
                                            static_cast<size_t>(clipBounds.height);
    const ColorMatrix4x5 mat = effectMatrix(preset);
    auto& raw = canvas.rawData();
    for (int y = y0; y < y1; ++y) {
        for (int x = x0; x < x1; ++x) {
            float localIntensity = intensity;
            if (hasMask) {
                const size_t mIdx = static_cast<size_t>(y - clipBounds.y) *
                                    static_cast<size_t>(clipBounds.width) +
                                    static_cast<size_t>(x - clipBounds.x);
                const uint8_t m = clipMask[mIdx];
                if (m == 0) {
                    continue;
                }
                localIntensity = intensity * (static_cast<float>(m) / 255.0f);
            }
            const size_t i = (static_cast<size_t>(y) * static_cast<size_t>(cw) + static_cast<size_t>(x)) * 4ULL;
            if (raw[i + 3] == 0) {
                continue;
            }
            const Color out = applyColorMatrix(Color{raw[i], raw[i + 1], raw[i + 2], raw[i + 3]}, mat, localIntensity);
            raw[i] = out.r;
            raw[i + 1] = out.g;
            raw[i + 2] = out.b;
            raw[i + 3] = out.a;
        }
    }
}

} // namespace golden
