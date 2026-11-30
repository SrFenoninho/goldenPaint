#include "image_io.h"

#include <QBuffer>
#include <QFileInfo>
#include <QImage>
#include <QImageReader>
#include <QImageWriter>
#include <QSaveFile>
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
    if (filePath.endsWith(QStringLiteral(".bmp"), Qt::CaseInsensitive)) {
        return ImageFormat::Bmp;
    }
    if (filePath.endsWith(QStringLiteral(".webp"), Qt::CaseInsensitive)) {
        return ImageFormat::Webp;
    }
    if (filePath.endsWith(QStringLiteral(".tiff"), Qt::CaseInsensitive) ||
        filePath.endsWith(QStringLiteral(".tif"), Qt::CaseInsensitive)) {
        return ImageFormat::Tiff;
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
    reader.setDecideFormatFromContent(true);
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
        if (errorMessage) {
            *errorMessage = QStringLiteral("Formato inválido ou corrompido");
        }
        return false;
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

namespace {

constexpr int kMaxExportDimension = 16384;
constexpr uint64_t kMaxExportRgbaBytes = 536870912ULL;

bool isSafeExportSize(int w, int h) {
    if (w <= 0 || h <= 0 || w > kMaxExportDimension || h > kMaxExportDimension) {
        return false;
    }
    const uint64_t bytes = static_cast<uint64_t>(w) * static_cast<uint64_t>(h) * 4ULL;
    return bytes <= kMaxExportRgbaBytes && bytes <= 0x7fffffffULL;
}

QImage flattenOverColor(const golden::Canvas& canvas, golden::Color bg) {
    const int w = canvas.width();
    const int h = canvas.height();
    if (!isSafeExportSize(w, h)) {
        return QImage();
    }
    QImage flatImg(w, h, QImage::Format_RGB888);
    if (flatImg.isNull()) {
        return QImage();
    }
    const auto& raw = canvas.rawData();

    for (int y = 0; y < h; ++y) {
        uchar* scanLine = flatImg.scanLine(y);
        for (int x = 0; x < w; ++x) {
            const size_t srcIdx = (static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)) * 4ULL;
            const uint8_t r = raw[srcIdx];
            const uint8_t g = raw[srcIdx + 1];
            const uint8_t b = raw[srcIdx + 2];
            const uint8_t a = raw[srcIdx + 3];

            const size_t dstIdx = static_cast<size_t>(x) * 3ULL;
            scanLine[dstIdx] = static_cast<uint8_t>((r * a + bg.r * (255 - a) + 127) / 255);
            scanLine[dstIdx + 1] = static_cast<uint8_t>((g * a + bg.g * (255 - a) + 127) / 255);
            scanLine[dstIdx + 2] = static_cast<uint8_t>((b * a + bg.b * (255 - a) + 127) / 255);
        }
    }
    return flatImg;
}

const char* qtFormatTag(ImageFormat fmt) {
    switch (fmt) {
    case ImageFormat::Png: return "PNG";
    case ImageFormat::Jpeg: return "JPG";
    case ImageFormat::Bmp: return "BMP";
    case ImageFormat::Webp: return "WEBP";
    case ImageFormat::Tiff: return "TIFF";
    default: return nullptr;
    }
}

bool saveImageAtomic(const QImage& img, const QString& cleanPath, const char* qtFormat, int quality,
                     const QString& failMsg, QString* errorMessage) {
    QSaveFile outFile(cleanPath);
    if (!outFile.open(QIODevice::WriteOnly)) {
        if (errorMessage) {
            *errorMessage = failMsg;
        }
        return false;
    }
    if (!img.save(&outFile, qtFormat, quality) || !outFile.commit()) {
        outFile.cancelWriting();
        if (errorMessage) {
            *errorMessage = failMsg;
        }
        return false;
    }
    return true;
}

} // namespace

QImage buildExportImage(const golden::Canvas& canvas, const ExportOptions& options) {
    if (canvas.width() <= 0 || canvas.height() <= 0) {
        return QImage();
    }

    const int targetW = (options.width > 0) ? options.width : canvas.width();
    const int targetH = (options.height > 0) ? options.height : canvas.height();
    if (!isSafeExportSize(targetW, targetH)) {
        return QImage();
    }

    const golden::Canvas* src = &canvas;
    golden::Canvas resampled(1, 1);
    if (targetW != canvas.width() || targetH != canvas.height()) {
        resampled = canvas;
        if (!resampled.resample(targetW, targetH, options.nearestNeighbor)) {
            return QImage();
        }
        src = &resampled;
    }

    const bool mustFlatten = !options.preserveTransparency ||
                             options.format == ImageFormat::Jpeg ||
                             options.format == ImageFormat::Bmp;
    if (mustFlatten) {
        return flattenOverColor(*src, options.backgroundColor);
    }

    QImage rgbaImg(src->width(), src->height(), QImage::Format_RGBA8888);
    if (rgbaImg.isNull()) {
        return QImage();
    }
    const size_t rowBytes = static_cast<size_t>(src->width()) * 4ULL;
    for (int y = 0; y < src->height(); ++y) {
        std::memcpy(rgbaImg.scanLine(y),
                    src->rawData().data() + static_cast<size_t>(y) * rowBytes,
                    rowBytes);
    }
    return rgbaImg;
}

int64_t estimateExportBytes(const golden::Canvas& canvas, const ExportOptions& options) {
    const char* tag = qtFormatTag(options.format);
    if (!tag) {
        return 0;
    }
    if (options.format == ImageFormat::Webp && !QImageWriter::supportedImageFormats().contains("webp")) {
        return 0;
    }
    if (options.format == ImageFormat::Tiff && !QImageWriter::supportedImageFormats().contains("tiff")) {
        return 0;
    }
    const QImage img = buildExportImage(canvas, options);
    if (img.isNull()) {
        return 0;
    }
    const int q = (options.format == ImageFormat::Jpeg || options.format == ImageFormat::Webp)
        ? std::clamp(options.quality, 1, 100)
        : -1;
    QByteArray ba;
    QBuffer buf(&ba);
    if (!buf.open(QIODevice::WriteOnly) || !img.save(&buf, tag, q)) {
        return 0;
    }
    return static_cast<int64_t>(ba.size());
}

bool exportCanvasToImage(const golden::Canvas& canvas, const QString& filePath, const ExportOptions& options, QString* errorMessage) {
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

    const char* tag = qtFormatTag(options.format);
    if (!tag) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Formato de ficheiro desconhecido");
        }
        return false;
    }

    if (options.format == ImageFormat::Webp && !QImageWriter::supportedImageFormats().contains("webp")) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Formato WebP indisponível neste sistema");
        }
        return false;
    }
    if (options.format == ImageFormat::Tiff && !QImageWriter::supportedImageFormats().contains("tiff")) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Formato TIFF indisponível neste sistema");
        }
        return false;
    }

    const QImage img = buildExportImage(canvas, options);
    if (img.isNull()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Falha ao preparar imagem para exportação");
        }
        return false;
    }

    const int q = (options.format == ImageFormat::Jpeg || options.format == ImageFormat::Webp)
        ? std::clamp(options.quality, 1, 100)
        : -1;
    return saveImageAtomic(img, cleanPath, tag, q,
                           QStringLiteral("Erro de escrita ao gravar %1").arg(QString::fromLatin1(tag)),
                           errorMessage);
}

bool saveCanvasToImage(const golden::Canvas& canvas, const QString& filePath, int jpegQuality, QString* errorMessage) {
    QString cleanPath = filePath.trimmed();
    if (cleanPath.startsWith(QStringLiteral("file://"))) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }

    const ImageFormat fmt = detectFormat(cleanPath);
    if (fmt == ImageFormat::Unknown || fmt == ImageFormat::Ora) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Formato de ficheiro desconhecido");
        }
        return false;
    }

    ExportOptions opts;
    opts.format = fmt;
    opts.quality = std::clamp(jpegQuality, 1, 100);
    opts.preserveTransparency = (fmt != ImageFormat::Jpeg && fmt != ImageFormat::Bmp);
    opts.backgroundColor = {255, 255, 255, 255};
    return exportCanvasToImage(canvas, cleanPath, opts, errorMessage);
}

} // namespace golden_app
