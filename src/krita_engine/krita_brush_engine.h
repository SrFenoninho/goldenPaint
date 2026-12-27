// Golden Paint - Krita-Derived Brush & Scanline Flood-Fill Engine
// Adapted from Krita:
//   - libs/image/kis_gauss_circle_mask_generator.cpp (Lukáš Tvrdý, Geoffry Song)
//   - plugins/paintops/colorsmudge/kis_colorsmudgeop.cpp (Silvio Heinrich)
//   - plugins/paintops/spray/spray_brush.cpp (Lukáš Tvrdý)
//   - libs/image/floodfill/kis_scanline_fill.cpp (Dmitry Kazakov)
//   SPDX-License-Identifier: GPL-2.0-or-later / GPL-3.0-or-later

#pragma once

#include <QColor>
#include <QImage>
#include <QPointF>
#include <QRect>
#include <QRegion>

#include <cstdint>
#include <vector>

namespace krita_engine {

enum class BrushPreset {
    Marker = 0,
    Calligraphy,
    OilBrush,
    Watercolor,
    PixelPen,
    GraphitePencil,
    Eraser,
    Crayon,
    SprayCan,
    FillBucket
};

enum class MaterialFinish {
    Matte = 0,
    Gloss,
    DullMetal,
    PolishedMetal
};

struct BrushSettings {
    BrushPreset preset = BrushPreset::Marker;
    int thickness = 8;           // 1 .. 150 px
    qreal opacity = 1.0;         // 0.0 .. 1.0
    QColor color = QColor(0x3F, 0x48, 0xCC);
    MaterialFinish finish = MaterialFinish::Matte;
    bool pixelPerfect = false;
    int fillTolerance = 18;      // 0 .. 100
    bool fillContiguous = true;
};

class KritaBrushEngine {
public:
    void beginStroke(QImage& target, const QPointF& pos, qreal pressure,
                     const BrushSettings& settings, const QImage* selectionMask = nullptr);
    QRect strokeTo(QImage& target, const QPointF& pos, qreal pressure,
                   const BrushSettings& settings, const QImage* selectionMask = nullptr);
    void endStroke();

    // Krita KisScanlineFill-derived scanline flood fill
    static QRect floodFill(QImage& target, const QPoint& seed, const QColor& fillColor,
                           qreal opacity, int tolerance, bool contiguous,
                           const QImage* selectionMask = nullptr);

    // Krita analytical erf() Gaussian circle mask
    static float kritaGaussMask(float distNorm, float softness);

private:
    QRect stampDab(QImage& target, const QPointF& center, qreal pressure,
                   const BrushSettings& settings, const QImage* selectionMask);
    QRect stampPixelSquare(QImage& target, int cx, int cy,
                           const BrushSettings& settings, const QImage* selectionMask);
    float nextRand01();
    static float paperGrain(int x, int y, float scale);

    QPointF m_lastPos;
    QPoint m_lastPixel{0, 0};
    std::vector<uint8_t> m_pixelVisited;
    int m_visitedW = 0;
    int m_visitedH = 0;
    qreal m_lastPressure = 1.0;
    qreal m_distCarry = 0.0;
    bool m_active = false;

    // Color smudge state for Oil Brush
    bool m_hasSmudge = false;
    float m_smudgeR = 0.0f;
    float m_smudgeG = 0.0f;
    float m_smudgeB = 0.0f;

    uint32_t m_rng = 0x9E3779B9u;
};

} // namespace krita_engine
