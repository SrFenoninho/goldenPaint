// Golden Paint - Krita-Derived Filters & Paint 3D Effects Engine
// Adapted from Krita:
//   - libs/image/kis_gaussian_kernel.cpp (Dmitry Kazakov)
//   - plugins/filters/unsharp/kis_unsharp_filter.cpp (Cyrille Berger)
//   SPDX-License-Identifier: GPL-2.0-or-later / GPL-3.0-or-later

#pragma once

#include <QColor>
#include <QImage>
#include <QString>
#include <QVector>

namespace krita_engine {

struct Paint3DEffectPreset {
    QString id;
    QString nameEn;
    QString namePt;
    QColor swatchColor;   // Circle color matching Paint 3D 11-painel-efeitos.png
    float rMul = 1.0f;
    float gMul = 1.0f;
    float bMul = 1.0f;
    float rAdd = 0.0f;
    float gAdd = 0.0f;
    float bAdd = 0.0f;
    float saturation = 1.0f;
    float contrast = 1.0f;
    float sepiaMix = 0.0f;
    bool invert = false;
};

const QVector<Paint3DEffectPreset>& allEffectPresets();

// Apply Paint 3D color preset + directional light wheel angle (degrees, 0..360)
QImage applyPaint3DEffect(const QImage& src, int presetIndex,
                          qreal intensity = 1.0,
                          qreal lightAngleDeg = 315.0,
                          qreal lightStrength = 0.0);

// Krita KisGaussianKernel separable Gaussian Blur
QImage applyKritaGaussianBlur(const QImage& src, double radius);

// Krita KisUnsharpFilter Unsharp Mask (Sharpen)
QImage applyKritaUnsharpMask(const QImage& src, double radius, double amount = 1.4);

} // namespace krita_engine
