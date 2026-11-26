#include "image_io.h"

#include <QFileInfo>
#include <QImage>
#include <QImageReader>
#include <QUrl>
#include <algorithm>
#include <cmath>
#include <cstring>

namespace golden_app {

ImageFormat detectFormat(const QString& filePath) {
    if (filePath.endsWith(QStringLiteral(".ora"), Qt::CaseInsensitive)) {
        return ImageFormat::Ora;
    }
    if (filePath.endsWith(QStringLiteral(".png"), Qt::CaseInsensitive)) {
        return ImageFormat::Png;
    }
    if (filePath.endsWith(QStringLiteral(".jpg"), Qt::CaseInsensitive) ||
        filePath.endsWith(QStringLiteral(".jpeg"), Qt::CaseInsensitive)) {
        return ImageFormat::Jpeg;
    }
    return ImageFormat::Unknown;
}

bool loadCanvasFromImage(golden::Canvas& canvas, const QString& filePath, QString* errorMessage) {
    QString cleanPath = filePath.trimmed();
    if (cleanPath.startsWith(QStringLiteral("file://"))) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }

    const QFileInfo fi(cleanPath);
    if (!fi.exists()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Ficheiro inexistente");
        }
        return false;
    }

    if (fi.size() == 0) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Ficheiro vazio");
        }
        return false;
    }

    constexpr int64_t MaxPixels = 100LL * 1024LL * 1024LL;
    if (QImageReader::allocationLimit() > 0 && QImageReader::allocationLimit() < 512) {
        QImageReader::setAllocationLimit(512);
    }

    QImageReader reader(cleanPath);
    reader.setAutoTransform(true);
    QImage loaded;
    if (reader.canRead()) {
        const QSize size = reader.size();
        if (size.isValid()) {
            if (size.width() <= 0 || size.height() <= 0) {
                if (errorMessage) {
                    *errorMessage = QStringLiteral("Dimensões inválidas");
                }
                return false;
            }
            const int64_t declaredPixels = static_cast<int64_t>(size.width()) * static_cast<int64_t>(size.height());
            if (declaredPixels > MaxPixels) {
                const double factor = std::sqrt(static_cast<double>(MaxPixels) / static_cast<double>(declaredPixels));
                const int scaledW = std::max(1, static_cast<int>(std::floor(size.width() * factor)));
                const int scaledH = std::max(1, static_cast<int>(std::floor(size.height() * factor)));
                reader.setScaledSize(QSize(scaledW, scaledH));
            }
        }
        loaded = reader.read();
    }

    if (loaded.isNull()) {
        if (!loaded.load(cleanPath)) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Formato inválido ou corrompido");
            }
            return false;
        }
    }

    const int64_t totalPixels = static_cast<int64_t>(loaded.width()) * static_cast<int64_t>(loaded.height());
    if (totalPixels > MaxPixels) {
        const double factor = std::sqrt(static_cast<double>(MaxPixels) / static_cast<double>(totalPixels));
        const int newW = std::max(1, static_cast<int>(std::floor(loaded.width() * factor)));
        const int newH = std::max(1, static_cast<int>(std::floor(loaded.height() * factor)));
        loaded = loaded.scaled(newW, newH, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }

    const QImage rgba = loaded.convertToFormat(QImage::Format_RGBA8888);
    if (rgba.isNull()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Falha ao converter para formato RGBA");
        }
        return false;
    }

    golden::Canvas newCanvas(rgba.width(), rgba.height());
    const size_t rowBytes = static_cast<size_t>(rgba.width()) * 4ULL;
    for (int y = 0; y < rgba.height(); ++y) {
        std::memcpy(newCanvas.rawData().data() + static_cast<size_t>(y) * rowBytes,
                    rgba.constScanLine(y),
                    rowBytes);
    }

    canvas = std::move(newCanvas);
    return true;
}

bool saveCanvasToImage(const golden::Canvas& canvas, const QString& filePath, int jpegQuality, QString* errorMessage) {
    if (canvas.width() <= 0 || canvas.height() <= 0) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Dimensões de tela inválidas");
        }
        return false;
    }

    QString cleanPath = filePath.trimmed();
    if (cleanPath.startsWith(QStringLiteral("file://"))) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }

    const ImageFormat fmt = detectFormat(cleanPath);
    if (fmt == ImageFormat::Unknown) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Formato de ficheiro desconhecido");
        }
        return false;
    }

    if (fmt == ImageFormat::Png) {
        const QImage img(canvas.rawData().data(), canvas.width(), canvas.height(), canvas.width() * 4, QImage::Format_RGBA8888);
        if (!img.save(cleanPath, "PNG")) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Erro de escrita ao gravar PNG");
            }
            return false;
        }
        return true;
    }

    if (fmt == ImageFormat::Jpeg) {
        // Achatamento determinístico do canal alfa sobre branco puro (#FFFFFF)
        const int w = canvas.width();
        const int h = canvas.height();
        QImage flatImg(w, h, QImage::Format_RGB888);
        const auto& raw = canvas.rawData();

        for (int y = 0; y < h; ++y) {
            uchar* scanLine = flatImg.scanLine(y);
            for (int x = 0; x < w; ++x) {
                const size_t srcIdx = (static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)) * 4ULL;
                const uint8_t r = raw[srcIdx];
                const uint8_t g = raw[srcIdx + 1];
                const uint8_t b = raw[srcIdx + 2];
                const uint8_t a = raw[srcIdx + 3];

                // Fórmula determinística: (c * a + 255 * (255 - a) + 127) / 255
                const uint8_t flatR = static_cast<uint8_t>((r * a + 255 * (255 - a) + 127) / 255);
                const uint8_t flatG = static_cast<uint8_t>((g * a + 255 * (255 - a) + 127) / 255);
                const uint8_t flatB = static_cast<uint8_t>((b * a + 255 * (255 - a) + 127) / 255);

                const size_t dstIdx = static_cast<size_t>(x * 3);
                scanLine[dstIdx] = flatR;
                scanLine[dstIdx + 1] = flatG;
                scanLine[dstIdx + 2] = flatB;
            }
        }

        if (!flatImg.save(cleanPath, "JPG", jpegQuality)) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Erro de escrita ao gravar JPG");
            }
            return false;
        }
        return true;
    }

    return false;
}

} // namespace golden_app
