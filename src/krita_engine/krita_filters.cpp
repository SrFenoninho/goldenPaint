// Golden Paint - Krita-Derived Filters & Paint 3D Effects Engine
// Adapted from Krita:
//   - libs/image/kis_gaussian_kernel.cpp (Dmitry Kazakov)
//   - plugins/filters/unsharp/kis_unsharp_filter.cpp (Cyrille Berger)
//   SPDX-License-Identifier: GPL-2.0-or-later / GPL-3.0-or-later

#include "krita_filters.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace krita_engine {

namespace {

constexpr double kPi = 3.14159265358979323846;

inline uint8_t clampU8(double v)
{
    return uint8_t(std::clamp(int(std::lround(v)), 0, 255));
}

// Krita KisGaussianKernel::createHorizontalMatrix formula:
//   sigma = 0.3 * radius + 0.3
std::vector<double> buildGaussianKernel1D(double radius)
{
    double sigma = 0.3 * std::clamp(radius, 0.4, 24.0) + 0.3;
    int half = std::clamp(int(std::ceil(3.0 * sigma)), 1, 32);
    int size = half * 2 + 1;
    std::vector<double> k(size);
    double expMul = 1.0 / (2.0 * sigma * sigma);
    double sum = 0.0;
    for (int i = 0; i < size; ++i) {
        double d = double(i - half);
        double w = std::exp(-d * d * expMul);
        k[i] = w;
        sum += w;
    }
    if (sum > 0.0) {
        for (double& w : k) w /= sum;
    }
    return k;
}

} // anonymous namespace

const QVector<Paint3DEffectPreset>& allEffectPresets()
{
    // 18 circular Paint 3D color filter presets matching 11-painel-efeitos.png
    static const QVector<Paint3DEffectPreset> kPresets = {
        {"default",   "Default",    "Predefinição", QColor(0xD8,0xE4,0xF0), 1.00f,1.00f,1.00f,  0,  0,  0, 1.00f,1.00f,0.00f,false},
        {"vanilla",   "Vanilla",    "Baunilha",     QColor(0xE8,0xE4,0xDF), 1.04f,1.02f,0.94f,  8,  6,  0, 0.92f,1.02f,0.12f,false},
        {"blush",     "Blush",      "Rosa suave",   QColor(0xEB,0xD7,0xD8), 1.08f,0.96f,0.98f, 12,  0,  4, 1.05f,1.04f,0.00f,false},
        {"lavender",  "Lavender",   "Lavanda",      QColor(0xE0,0xD4,0xEA), 1.02f,0.94f,1.10f,  6,  0, 14, 1.02f,1.04f,0.00f,false},
        {"mint",      "Mint",       "Menta",        QColor(0xD6,0xEA,0xD8), 0.92f,1.08f,0.96f,  0, 10,  4, 1.02f,1.02f,0.00f,false},

        {"sunbeam",   "Sunbeam",    "Luz solar",    QColor(0xE8,0xD4,0xAA), 1.12f,1.04f,0.84f, 12,  6, -6, 1.12f,1.06f,0.15f,false},
        {"peach",     "Peach",      "Pêssego",      QColor(0xE0,0xB9,0x9B), 1.15f,0.98f,0.84f, 16,  2, -4, 1.15f,1.05f,0.10f,false},
        {"gold",      "Golden",     "Dourado",      QColor(0xEB,0xBE,0x66), 1.16f,1.04f,0.74f, 14,  8,-10, 1.25f,1.08f,0.22f,false},
        {"mist",      "Mist",       "Névoa",        QColor(0xC6,0xDF,0xE6), 0.94f,1.02f,1.08f,  6, 10, 14, 0.82f,0.94f,0.00f,false},
        {"seafoam",   "Seafoam",    "Espuma",       QColor(0xC5,0xE6,0xDA), 0.88f,1.08f,1.04f,  0,  8,  8, 1.08f,1.03f,0.00f,false},

        {"arctic",    "Arctic",     "Ártico",       QColor(0xB8,0xE2,0xEC), 0.84f,1.02f,1.16f, -4,  4, 16, 1.08f,1.06f,0.00f,false},
        {"twilight",  "Twilight",   "Crepúsculo",   QColor(0x8D,0x94,0xB4), 0.92f,0.92f,1.14f,  0, -2, 16, 0.90f,1.12f,0.00f,false},
        {"forest",    "Forest",     "Floresta",     QColor(0x8E,0xAE,0x8A), 0.88f,1.06f,0.86f, -4,  6, -6, 1.12f,1.10f,0.00f,false},
        {"silver",    "Silver",     "Prata",        QColor(0xA6,0xA8,0xAD), 1.00f,1.00f,1.00f,  4,  4,  4, 0.00f,1.06f,0.00f,false},
        {"noir",      "Noir",       "Preto/Branco", QColor(0x52,0x54,0x58), 1.00f,1.00f,1.00f, -6, -6, -6, 0.00f,1.45f,0.00f,false},

        {"sepia",     "Sepia",      "Sépia",        QColor(0x8A,0x6F,0x58), 1.04f,0.98f,0.90f,  4,  0, -4, 0.90f,1.06f,0.85f,false},
        {"cobalt",    "Cobalt",     "Cobalto",      QColor(0x5E,0x88,0xC6), 0.80f,0.96f,1.22f, -8,  0, 18, 1.28f,1.12f,0.00f,false},
        {"crimson",   "Crimson",    "Carmesim",     QColor(0x9A,0x1C,0x1E), 1.24f,0.82f,0.82f, 16,-10,-10, 1.32f,1.15f,0.00f,false},
    };
    return kPresets;
}

QImage applyPaint3DEffect(const QImage& src, int presetIndex,
                          qreal intensity, qreal lightAngleDeg, qreal lightStrength)
{
    if (src.isNull()) return src;
    const auto& presets = allEffectPresets();
    const int idx = std::clamp(presetIndex, 0, int(presets.size()) - 1);
    const auto& p = presets[idx];
    const float t = float(std::clamp(intensity, 0.0, 1.0));
    const float ls = float(std::clamp(lightStrength, 0.0, 1.0));

    QImage out = (src.format() == QImage::Format_RGBA8888)
        ? src.copy() : src.convertToFormat(QImage::Format_RGBA8888);

    if (idx == 0 && ls <= 0.001f)
        return out;

    const double rad = lightAngleDeg * kPi / 180.0;
    const float lx = float(std::cos(rad));
    const float ly = float(std::sin(rad));
    const int W = out.width();
    const int H = out.height();

    for (int y = 0; y < H; ++y) {
        uint8_t* row = out.scanLine(y);
        float ny = (H > 1) ? (2.0f * y / (H - 1) - 1.0f) : 0.0f;
        for (int x = 0; x < W; ++x) {
            uint8_t* px = row + x * 4;
            if (px[3] == 0) continue;

            float r = px[0], g = px[1], b = px[2];
            float nr = r, ng = g, nb = b;

            if (idx != 0) {
                if (p.invert) {
                    nr = 255.0f - nr; ng = 255.0f - ng; nb = 255.0f - nb;
                }
                if (p.sepiaMix > 0.001f) {
                    float sr = 0.393f * nr + 0.769f * ng + 0.189f * nb;
                    float sg = 0.349f * nr + 0.686f * ng + 0.168f * nb;
                    float sb = 0.272f * nr + 0.534f * ng + 0.131f * nb;
                    nr = nr * (1.0f - p.sepiaMix) + sr * p.sepiaMix;
                    ng = ng * (1.0f - p.sepiaMix) + sg * p.sepiaMix;
                    nb = nb * (1.0f - p.sepiaMix) + sb * p.sepiaMix;
                }
                float lum = 0.2126f * nr + 0.7152f * ng + 0.0722f * nb;
                nr = lum + (nr - lum) * p.saturation;
                ng = lum + (ng - lum) * p.saturation;
                nb = lum + (nb - lum) * p.saturation;

                nr = (nr - 128.0f) * p.contrast + 128.0f;
                ng = (ng - 128.0f) * p.contrast + 128.0f;
                nb = (nb - 128.0f) * p.contrast + 128.0f;

                nr = nr * p.rMul + p.rAdd;
                ng = ng * p.gMul + p.gAdd;
                nb = nb * p.bMul + p.bAdd;

                nr = r + (nr - r) * t;
                ng = g + (ng - g) * t;
                nb = b + (nb - b) * t;
            }

            // Paint 3D directional Light Wheel illumination
            if (ls > 0.001f) {
                float nx = (W > 1) ? (2.0f * x / (W - 1) - 1.0f) : 0.0f;
                float proj = (nx * lx + ny * ly); // -1.4 .. +1.4
                float boost = proj * 36.0f * ls;
                nr += boost;
                ng += boost * 0.96f;
                nb += boost * 0.86f;
            }

            px[0] = clampU8(nr);
            px[1] = clampU8(ng);
            px[2] = clampU8(nb);
        }
    }
    return out;
}

QImage applyKritaGaussianBlur(const QImage& src, double radius)
{
    if (src.isNull() || radius <= 0.1) return src;
    QImage rgba = (src.format() == QImage::Format_RGBA8888)
        ? src : src.convertToFormat(QImage::Format_RGBA8888);

    const int W = rgba.width();
    const int H = rgba.height();
    const auto kernel = buildGaussianKernel1D(radius);
    const int half = int(kernel.size()) / 2;

    // Premultiplied-alpha separable convolution (eliminates dark halos on transparent layers!)
    std::vector<double> tmp(size_t(W) * size_t(H) * 4, 0.0);
    for (int y = 0; y < H; ++y) {
        const uint8_t* srow = rgba.constScanLine(y);
        double* drow = &tmp[size_t(y) * size_t(W) * 4];
        for (int x = 0; x < W; ++x) {
            double r = 0, g = 0, b = 0, a = 0;
            for (int k = -half; k <= half; ++k) {
                int sx = std::clamp(x + k, 0, W - 1);
                double w = kernel[k + half];
                const uint8_t* p = srow + sx * 4;
                double pa = p[3] / 255.0;
                r += p[0] * pa * w;
                g += p[1] * pa * w;
                b += p[2] * pa * w;
                a += pa * w;
            }
            drow[x*4+0] = r; drow[x*4+1] = g; drow[x*4+2] = b; drow[x*4+3] = a;
        }
    }

    QImage out(W, H, QImage::Format_RGBA8888);
    for (int y = 0; y < H; ++y) {
        uint8_t* drow = out.scanLine(y);
        for (int x = 0; x < W; ++x) {
            double r = 0, g = 0, b = 0, a = 0;
            for (int k = -half; k <= half; ++k) {
                int sy = std::clamp(y + k, 0, H - 1);
                double w = kernel[k + half];
                const double* p = &tmp[(size_t(sy) * size_t(W) + size_t(x)) * 4];
                r += p[0] * w; g += p[1] * w; b += p[2] * w; a += p[3] * w;
            }
            uint8_t* dp = drow + x * 4;
            if (a > 1e-4) {
                dp[0] = clampU8(r / a);
                dp[1] = clampU8(g / a);
                dp[2] = clampU8(b / a);
                dp[3] = clampU8(a * 255.0);
            } else {
                dp[0] = dp[1] = dp[2] = dp[3] = 0;
            }
        }
    }
    return out;
}

QImage applyKritaUnsharpMask(const QImage& src, double radius, double amount)
{
    if (src.isNull()) return src;
    QImage rgba = (src.format() == QImage::Format_RGBA8888)
        ? src : src.convertToFormat(QImage::Format_RGBA8888);
    QImage blurred = applyKritaGaussianBlur(rgba, radius);
    QImage out(rgba.size(), QImage::Format_RGBA8888);

    const int W = rgba.width();
    const int H = rgba.height();
    for (int y = 0; y < H; ++y) {
        const uint8_t* sp = rgba.constScanLine(y);
        const uint8_t* bp = blurred.constScanLine(y);
        uint8_t* dp = out.scanLine(y);
        for (int x = 0; x < W * 4; x += 4) {
            dp[x+0] = clampU8(sp[x+0] + amount * (int(sp[x+0]) - int(bp[x+0])));
            dp[x+1] = clampU8(sp[x+1] + amount * (int(sp[x+1]) - int(bp[x+1])));
            dp[x+2] = clampU8(sp[x+2] + amount * (int(sp[x+2]) - int(bp[x+2])));
            dp[x+3] = sp[x+3];
        }
    }
    return out;
}

} // namespace krita_engine
