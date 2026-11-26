#pragma once

#include <QImage>
#include <QString>
#include <cstdint>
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

struct ExportOptions {
    ImageFormat format{ImageFormat::Png};
    int quality{90};
    int width{0};
    int height{0};
    bool nearestNeighbor{false};
    bool preserveTransparency{true};
    golden::Color backgroundColor{255, 255, 255, 255};
};

ImageFormat detectFormat(const QString& filePath);

bool loadCanvasFromImage(golden::Canvas& canvas, const QString& filePath, QString* errorMessage = nullptr);

bool saveCanvasToImage(const golden::Canvas& canvas, const QString& filePath, int jpegQuality = 90, QString* errorMessage = nullptr);

QImage buildExportImage(const golden::Canvas& canvas, const ExportOptions& options);

int64_t estimateExportBytes(const golden::Canvas& canvas, const ExportOptions& options);

bool exportCanvasToImage(const golden::Canvas& canvas, const QString& filePath, const ExportOptions& options, QString* errorMessage = nullptr);

} // namespace golden_app
