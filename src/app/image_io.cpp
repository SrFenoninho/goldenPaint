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

    QImageReader reader(cleanPath);
    reader.setAutoTransform(true);
    if (!reader.canRead()) {
        QImage fallback;
        if (fallback.load(cleanPath)) {
            const QImage rgba = fallback.convertToFormat(QImage::Format_RGBA8888);
            if (rgba.isNull()) {
                if (errorMessage) {
                    *errorMessage = QStringLiteral("Falha ao converter para formato RGBA");
                }
                return false;
            }
            golden::Canvas newCanvas(rgba.width(), rgba.height());
            std::memcpy(newCanvas.rawData().data(), rgba.constBits(), static_cast<size_t>(rgba.sizeInBytes()));
            canvas = std::move(newCanvas);
            return true;
        }
        if (errorMessage) {
            *errorMessage = QStringLiteral("Formato inválido ou corrompido");
        }
        return false;
    }

    const QSize size = reader.size();
    if (size.isValid()) {
        if (size.width() <= 0 || size.height() <= 0) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Dimensões inválidas");
            }
            return false;
        }

        // Limite de segurança de memória (máximo 16 megapíxeis, equivalente a 64 MB em RGBA)
        constexpr int64_t MaxPixels = 16 * 1024 * 1024;
        if (static_cast<int64_t>(size.width()) * size.height() > MaxPixels) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Dimensão desmesurada excede o limite seguro de memória");
            }
            return false;
        }
    }

    QImage loaded = reader.read();
    if (loaded.isNull()) {
        if (!loaded.load(cleanPath)) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Falha ao descodificar imagem");
            }
            return false;
        }
    }

    // Suporta qualquer formato de origem (cinzentos, indexada, 16 bits, etc.) convertendo para RGBA8888
    const QImage rgba = loaded.convertToFormat(QImage::Format_RGBA8888);
    if (rgba.isNull()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Falha ao converter para formato RGBA");
        }
        return false;
    }

    golden::Canvas newCanvas(rgba.width(), rgba.height());
    std::memcpy(newCanvas.rawData().data(), rgba.constBits(), static_cast<size_t>(rgba.sizeInBytes()));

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
                const size_t srcIdx = static_cast<size_t>((y * w + x) * 4);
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
