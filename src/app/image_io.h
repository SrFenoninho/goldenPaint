#pragma once

#include <QString>
#include "golden/canvas.h"

namespace golden_app {

enum class ImageFormat {
    Png,
    Jpeg,
    Ora,
    Bmp,
    Webp,
    Tiff,
    Unknown
};

ImageFormat detectFormat(const QString& filePath);

bool loadCanvasFromImage(golden::Canvas& canvas, const QString& filePath, QString* errorMessage = nullptr);

bool saveCanvasToImage(const golden::Canvas& canvas, const QString& filePath, int jpegQuality = 90, QString* errorMessage = nullptr);

} // namespace golden_app
