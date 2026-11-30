#include "ora_io.h"

#include <zip.h>
#include <QBuffer>
#include <QByteArray>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QImageReader>
#include <QLocale>
#include <QRandomGenerator>
#include <QUrl>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <limits>
#include <string>
#include <vector>

namespace golden_app {

namespace {

QString blendModeToSvg(golden::BlendMode mode) {
    return QString::fromLatin1(golden::blendModeToString(mode));
}

golden::BlendMode svgToBlendMode(const QString& op) {
    return golden::blendModeFromString(op.toStdString());
}

struct ParsedLayer {
    QString name;
    QString src;
    float opacity{1.0f};
    bool visible{true};
    golden::BlendMode mode{golden::BlendMode::Normal};
    int64_t x{0};
    int64_t y{0};
};

struct StackGroupState {
    float opacity{1.0f};
    bool visible{true};
    int64_t x{0};
    int64_t y{0};
};

struct ZipCloser {
    zip_t* handle{nullptr};
    ~ZipCloser() { close(); }
    void close() {
        if (handle) {
            zip_close(handle);
            handle = nullptr;
        }
    }
};

std::filesystem::path toFsPath(const QString& path) {
#ifdef _WIN32
    return std::filesystem::path(path.toStdWString());
#else
    const QByteArray utf8 = path.toUtf8();
    return std::filesystem::path(std::string(utf8.constData(), static_cast<size_t>(utf8.size())));
#endif
}

bool exceedsMemoryBudget(int width, int height, size_t layerCount, uint64_t maxBytes) {
    if (width <= 0 || height <= 0 || layerCount == 0) {
        return true;
    }
    const uint64_t maxBytesPerLayer = maxBytes / static_cast<uint64_t>(layerCount);
    const uint64_t maxPixelsPerLayer = maxBytesPerLayer / 4ULL;
    return static_cast<uint64_t>(width) > maxPixelsPerLayer / static_cast<uint64_t>(height);
}

bool decodeSafePng(const QByteArray& pngData, uint64_t maxBytes, QImage& outRgba, QString* errorMessage) {
    QByteArray copy = pngData;
    QBuffer buf(&copy);
    if (!buf.open(QIODevice::ReadOnly)) {
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao abrir buffer PNG");
        return false;
    }
    QImageReader reader(&buf, "PNG");
    const QSize declaredSize = reader.size();
    if (declaredSize.isValid()) {
        if (declaredSize.width() <= 0 || declaredSize.height() <= 0 ||
            exceedsMemoryBudget(declaredSize.width(), declaredSize.height(), 1, maxBytes)) {
            if (errorMessage) *errorMessage = QStringLiteral("Tamanho do documento excede o teto de memória de 1 GiB");
            return false;
        }
    }
    QImage raw = reader.read();
    if (raw.isNull() || raw.width() <= 0 || raw.height() <= 0) {
        if (errorMessage) *errorMessage = QStringLiteral("Imagem PNG corrompida");
        return false;
    }
    if (exceedsMemoryBudget(raw.width(), raw.height(), 1, maxBytes)) {
        if (errorMessage) *errorMessage = QStringLiteral("Tamanho do documento excede o teto de memória de 1 GiB");
        return false;
    }
    outRgba = raw.convertToFormat(QImage::Format_RGBA8888);
    if (outRgba.isNull() || outRgba.width() <= 0 || outRgba.height() <= 0) {
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao converter imagem PNG para RGBA8888");
        return false;
    }
    return true;
}

QString normalizeLocalPath(const QString& rawPath) {
    QString cleanPath = rawPath.trimmed();
    if (cleanPath.startsWith(QStringLiteral("file://"))) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }
    return cleanPath;
}

} // namespace

bool saveLayerStackToOra(const golden::LayerStack& stack, const QString& filePath, QString* errorMessage) {
    if (stack.width() <= 0 || stack.height() <= 0 || stack.layerCount() == 0) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Dimensões inválidas ou pilha sem camadas");
        }
        return false;
    }

    const QString cleanPath = normalizeLocalPath(filePath);
    if (cleanPath.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Caminho de destino vazio");
        }
        return false;
    }
    const QFileInfo targetFi(cleanPath);
    if (targetFi.exists() && targetFi.isDir()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("O caminho de destino é um diretório");
        }
        return false;
    }
    const QString targetDir = targetFi.absolutePath();
    const QString tempPath = targetDir + QStringLiteral("/.tmp_ora_") +
                             QString::number(QCoreApplication::applicationPid()) + QStringLiteral("_") +
                             QString::number(QRandomGenerator::global()->generate()) + QStringLiteral(".ora");

    int err = 0;
    zip_t* zip = zip_open(tempPath.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &err);
    if (!zip) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Erro ao criar ficheiro temporário para gravação");
        }
        return false;
    }

    // Vetor para garantir que os dados apontados por zip_source_buffer permanecem vivos até zip_close
    std::vector<QByteArray> bufferPool;
    bufferPool.reserve(stack.layerCount() + 4);

    // 1. mimetype: obrigatoriamente a primeira entrada, armazenada sem compressão
    const char mimeText[] = "image/openraster";
    zip_source_t* mimeSrc = zip_source_buffer(zip, mimeText, sizeof(mimeText) - 1, 0);
    if (!mimeSrc) {
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao criar entrada mimetype");
        return false;
    }
    const zip_int64_t mimeIdx = zip_file_add(zip, "mimetype", mimeSrc, ZIP_FL_OVERWRITE);
    if (mimeIdx < 0) {
        zip_source_free(mimeSrc);
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao configurar compressão de mimetype");
        return false;
    }
    if (zip_set_file_compression(zip, mimeIdx, ZIP_CM_STORE, 0) < 0) {
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao configurar compressão de mimetype");
        return false;
    }

    // 2. stack.xml: no OpenRaster a primeira camada declarada é a de cima
    QByteArray xmlBytes;
    {
        QXmlStreamWriter writer(&xmlBytes);
        writer.setAutoFormatting(true);
        writer.writeStartDocument(QStringLiteral("1.0"), true);
        writer.writeStartElement(QStringLiteral("image"));
        writer.writeAttribute(QStringLiteral("w"), QString::number(stack.width()));
        writer.writeAttribute(QStringLiteral("h"), QString::number(stack.height()));
        writer.writeAttribute(QStringLiteral("version"), QStringLiteral("0.0.1"));
        writer.writeStartElement(QStringLiteral("stack"));

        for (int i = static_cast<int>(stack.layerCount()) - 1; i >= 0; --i) {
            const auto& l = stack.layer(static_cast<size_t>(i));
            writer.writeStartElement(QStringLiteral("layer"));
            writer.writeAttribute(QStringLiteral("name"), QString::fromStdString(l.name()));
            writer.writeAttribute(QStringLiteral("src"), QStringLiteral("data/layer%1.png").arg(i));
            writer.writeAttribute(QStringLiteral("opacity"), QLocale::c().toString(l.opacity(), 'f', 4));
            writer.writeAttribute(QStringLiteral("visibility"), l.isVisible() ? QStringLiteral("visible") : QStringLiteral("hidden"));
            writer.writeAttribute(QStringLiteral("composite-op"), blendModeToSvg(l.blendMode()));
            writer.writeAttribute(QStringLiteral("x"), QStringLiteral("0"));
            writer.writeAttribute(QStringLiteral("y"), QStringLiteral("0"));
            writer.writeEndElement();
        }

        writer.writeEndElement(); // stack
        writer.writeEndElement(); // image
        writer.writeEndDocument();
    }

    bufferPool.push_back(std::move(xmlBytes));
    const auto& xmlRef = bufferPool.back();
    zip_source_t* xmlSrc = zip_source_buffer(zip, xmlRef.constData(), static_cast<zip_uint64_t>(xmlRef.size()), 0);
    if (!xmlSrc || zip_file_add(zip, "stack.xml", xmlSrc, ZIP_FL_OVERWRITE) < 0) {
        if (xmlSrc) {
            zip_source_free(xmlSrc);
        }
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao adicionar stack.xml");
        return false;
    }

    // 3. Camadas individuais em data/layer{N}.png (RGBA8888 não pré-multiplicado)
    for (size_t i = 0; i < stack.layerCount(); ++i) {
        const auto& l = stack.layer(i);
        const auto& c = l.canvas();
        QImage layerImg(c.rawData().data(), c.width(), c.height(), c.width() * 4, QImage::Format_RGBA8888);

        QByteArray pngBytes;
        QBuffer buf(&pngBytes);
        buf.open(QIODevice::WriteOnly);
        if (!layerImg.save(&buf, "PNG")) {
            zip_discard(zip);
            QFile::remove(tempPath);
            if (errorMessage) *errorMessage = QStringLiteral("Erro ao codificar PNG da camada");
            return false;
        }
        buf.close();

        bufferPool.push_back(std::move(pngBytes));
        const auto& bufRef = bufferPool.back();
        zip_source_t* pngSrc = zip_source_buffer(zip, bufRef.constData(), static_cast<zip_uint64_t>(bufRef.size()), 0);
        const QString entryPath = QStringLiteral("data/layer%1.png").arg(i);
        if (!pngSrc || zip_file_add(zip, entryPath.toUtf8().constData(), pngSrc, ZIP_FL_OVERWRITE) < 0) {
            if (pngSrc) {
                zip_source_free(pngSrc);
            }
            zip_discard(zip);
            QFile::remove(tempPath);
            if (errorMessage) *errorMessage = QStringLiteral("Falha ao adicionar PNG da camada ao arquivo");
            return false;
        }
    }

    const auto& comp = stack.composite();
    QImage compImg(comp.rawData().data(), comp.width(), comp.height(), comp.width() * 4, QImage::Format_RGBA8888);

    QByteArray mergedBytes;
    QBuffer mergedBuf(&mergedBytes);
    mergedBuf.open(QIODevice::WriteOnly);
    if (!compImg.save(&mergedBuf, "PNG")) {
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Erro ao codificar mergedimage.png");
        return false;
    }
    mergedBuf.close();

    bufferPool.push_back(std::move(mergedBytes));
    const auto& mergedRef = bufferPool.back();
    zip_source_t* mergedSrc = zip_source_buffer(zip, mergedRef.constData(), static_cast<zip_uint64_t>(mergedRef.size()), 0);
    if (!mergedSrc || zip_file_add(zip, "mergedimage.png", mergedSrc, ZIP_FL_OVERWRITE) < 0) {
        if (mergedSrc) zip_source_free(mergedSrc);
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao adicionar mergedimage.png");
        return false;
    }

    QImage thumbImg = (compImg.width() > 256 || compImg.height() > 256)
        ? compImg.scaled(256, 256, Qt::KeepAspectRatio, Qt::SmoothTransformation)
        : compImg;
    QByteArray thumbBytes;
    QBuffer thumbBuf(&thumbBytes);
    thumbBuf.open(QIODevice::WriteOnly);
    if (!thumbImg.save(&thumbBuf, "PNG")) {
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Erro ao codificar Thumbnails/thumbnail.png");
        return false;
    }
    thumbBuf.close();

    bufferPool.push_back(std::move(thumbBytes));
    const auto& thumbRef = bufferPool.back();
    zip_source_t* thumbSrc = zip_source_buffer(zip, thumbRef.constData(), static_cast<zip_uint64_t>(thumbRef.size()), 0);
    if (!thumbSrc || zip_file_add(zip, "Thumbnails/thumbnail.png", thumbSrc, ZIP_FL_OVERWRITE) < 0) {
        if (thumbSrc) zip_source_free(thumbSrc);
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao adicionar Thumbnails/thumbnail.png");
        return false;
    }

    if (zip_close(zip) < 0) {
        zip_discard(zip);
        QFile::remove(tempPath);
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao finalizar escrita do arquivo ZIP");
        return false;
    }

    std::error_code ec;
    std::filesystem::rename(toFsPath(tempPath), toFsPath(cleanPath), ec);
    if (ec) {
        QFile::remove(tempPath);
        if (errorMessage) {
            *errorMessage = QStringLiteral("Erro ao mover ficheiro temporário para destino final: ") +
                            QString::fromStdString(ec.message());
        }
        return false;
    }

    return true;
}

bool loadLayerStackFromOra(golden::LayerStack& stack, const QString& filePath, QString* errorMessage) {
    const QString cleanPath = normalizeLocalPath(filePath);
    const QFileInfo fi(cleanPath);
    if (!fi.exists()) {
        if (errorMessage) *errorMessage = QStringLiteral("Ficheiro inexistente");
        return false;
    }
    if (fi.size() == 0) {
        if (errorMessage) *errorMessage = QStringLiteral("Ficheiro vazio");
        return false;
    }

    int err = 0;
    ZipCloser zipGuard{zip_open(cleanPath.toUtf8().constData(), ZIP_RDONLY, &err)};
    zip_t* zip = zipGuard.handle;
    if (!zip) {
        if (errorMessage) *errorMessage = QStringLiteral("Formato inválido ou corrompido");
        return false;
    }

    const zip_int64_t numEntries = zip_get_num_entries(zip, 0);
    if (numEntries <= 0) {
        if (errorMessage) *errorMessage = QStringLiteral("Arquivo ZIP sem entradas");
        return false;
    }

    const char* firstEntry = zip_get_name(zip, 0, 0);
    if (!firstEntry || std::strcmp(firstEntry, "mimetype") != 0) {
        if (errorMessage) *errorMessage = QStringLiteral("Entrada mimetype ausente ou fora do índice 0");
        return false;
    }

    constexpr zip_uint64_t ExpectedMimeLen = 16;
    zip_stat_t st0;
    zip_stat_init(&st0);
    if (zip_stat_index(zip, 0, 0, &st0) != 0 || (st0.valid & ZIP_STAT_SIZE) == 0 ||
        st0.comp_method != ZIP_CM_STORE) {
        if (errorMessage) *errorMessage = QStringLiteral("Entrada mimetype comprimida com método não permitido");
        return false;
    }
    if (st0.size != ExpectedMimeLen) {
        if (errorMessage) *errorMessage = QStringLiteral("Conteúdo de mimetype inválido");
        return false;
    }

    zip_file_t* zfMime = zip_fopen_index(zip, 0, 0);
    if (!zfMime) {
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao abrir entrada mimetype");
        return false;
    }

    QByteArray mimeContent(static_cast<qsizetype>(ExpectedMimeLen), Qt::Uninitialized);
    const zip_int64_t bytesRead = zip_fread(zfMime, mimeContent.data(), ExpectedMimeLen);
    zip_fclose(zfMime);

    if (bytesRead != static_cast<zip_int64_t>(ExpectedMimeLen) || mimeContent != "image/openraster") {
        if (errorMessage) *errorMessage = QStringLiteral("Conteúdo de mimetype inválido");
        return false;
    }

    constexpr uint64_t MaxUncompressedAllowed = 1536ULL * 1024ULL * 1024ULL;
    uint64_t totalUncompressedSize = 0;
    for (zip_int64_t i = 0; i < numEntries; ++i) {
        const char* entryName = zip_get_name(zip, i, 0);
        if (!entryName) continue;
        const QString nameStr = QString::fromUtf8(entryName);
        if (nameStr.contains(QStringLiteral("..")) || nameStr.startsWith('/') || nameStr.startsWith('\\')) {
            if (errorMessage) *errorMessage = QStringLiteral("Arquivo contém caminhos inseguros ou absolutos");
            return false;
        }

        zip_stat_t entryStat;
        zip_stat_init(&entryStat);
        if (zip_stat_index(zip, i, 0, &entryStat) == 0 && (entryStat.valid & ZIP_STAT_SIZE)) {
            if (entryStat.size > MaxUncompressedAllowed - totalUncompressedSize) {
                if (errorMessage) *errorMessage = QStringLiteral("Arquivo excede limite seguro de descompressão");
                return false;
            }
            totalUncompressedSize += entryStat.size;
        }
    }

    const zip_int64_t xmlIdx = zip_name_locate(zip, "stack.xml", 0);
    if (xmlIdx < 0) {
        const zip_int64_t mergedIdx = zip_name_locate(zip, "mergedimage.png", 0);
        if (mergedIdx >= 0) {
            zip_stat_t mergedStat;
            zip_stat_init(&mergedStat);
            if (zip_stat_index(zip, mergedIdx, 0, &mergedStat) == 0 &&
                (mergedStat.valid & ZIP_STAT_SIZE) != 0 &&
                mergedStat.size > 0 && mergedStat.size <= MaxUncompressedAllowed) {
                zip_file_t* zfMerged = zip_fopen_index(zip, mergedIdx, 0);
                if (zfMerged) {
                    QByteArray mergedData(static_cast<qsizetype>(mergedStat.size), Qt::Uninitialized);
                    const zip_int64_t mergedRead = zip_fread(zfMerged, mergedData.data(), mergedStat.size);
                    zip_fclose(zfMerged);
                    zipGuard.close();

                    if (mergedRead == static_cast<zip_int64_t>(mergedStat.size)) {
                        QImage rgba;
                        QString pngErr;
                        if (decodeSafePng(mergedData, golden::LayerStack::DEFAULT_MAX_MEMORY, rgba, &pngErr)) {
                            golden::LayerStack singleStack(rgba.width(), rgba.height(), {0, 0, 0, 0});
                            auto& dstRaw = singleStack.layer(0).canvas().rawData();
                            const size_t rowBytes = static_cast<size_t>(rgba.width()) * 4ULL;
                            for (int y = 0; y < rgba.height(); ++y) {
                                std::memcpy(dstRaw.data() + static_cast<size_t>(y) * rowBytes,
                                            rgba.constScanLine(y), rowBytes);
                            }
                            singleStack.renameLayer(0, "Composição");
                            singleStack.invalidate();
                            stack = std::move(singleStack);
                            return true;
                        }
                        if (errorMessage && !pngErr.isEmpty()) {
                            *errorMessage = pngErr;
                            return false;
                        }
                    }
                }
            }
        }

        if (errorMessage) *errorMessage = QStringLiteral("Manifesto stack.xml inexistente");
        return false;
    }

    zip_stat_t xmlStat;
    zip_stat_init(&xmlStat);
    if (zip_stat_index(zip, xmlIdx, 0, &xmlStat) != 0 || (xmlStat.valid & ZIP_STAT_SIZE) == 0) {
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao ler metadados de stack.xml");
        return false;
    }

    constexpr uint64_t MaxXmlSize = 10ULL * 1024ULL * 1024ULL;
    if (xmlStat.size > MaxXmlSize) {
        if (errorMessage) *errorMessage = QStringLiteral("Manifesto stack.xml com tamanho desmesurado");
        return false;
    }

    zip_file_t* zfXml = zip_fopen_index(zip, xmlIdx, 0);
    if (!zfXml) {
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao abrir stack.xml");
        return false;
    }

    QByteArray xmlBytes(static_cast<qsizetype>(xmlStat.size), Qt::Uninitialized);
    const zip_int64_t xmlRead = zip_fread(zfXml, xmlBytes.data(), xmlStat.size);
    zip_fclose(zfXml);

    if (xmlRead != static_cast<zip_int64_t>(xmlStat.size)) {
        if (errorMessage) *errorMessage = QStringLiteral("Falha ao ler dados de stack.xml");
        return false;
    }

    int imageW = 0;
    int imageH = 0;
    std::vector<ParsedLayer> parsedLayers;
    std::vector<StackGroupState> groupStack;

    QXmlStreamReader reader(xmlBytes);
    while (!reader.atEnd() && !reader.hasError()) {
        const auto token = reader.readNext();
        if (token == QXmlStreamReader::StartElement) {
            const auto name = reader.name();
            if (name == QLatin1String("image")) {
                const auto attrs = reader.attributes();
                imageW = attrs.value(QStringLiteral("w")).toInt();
                imageH = attrs.value(QStringLiteral("h")).toInt();
            } else if (name == QLatin1String("stack")) {
                const auto attrs = reader.attributes();
                StackGroupState grp = groupStack.empty() ? StackGroupState{} : groupStack.back();

                bool opOk = false;
                const QString opStr = attrs.value(QStringLiteral("opacity")).toString();
                if (!opStr.isEmpty()) {
                    const double opVal = QLocale::c().toDouble(opStr, &opOk);
                    if (opOk && std::isfinite(opVal)) {
                        const float localOp = std::clamp(static_cast<float>(opVal), 0.0f, 1.0f);
                        grp.opacity = std::clamp(grp.opacity * localOp, 0.0f, 1.0f);
                    }
                }
                const QString visStr = attrs.value(QStringLiteral("visibility")).toString();
                if (visStr == QStringLiteral("hidden")) {
                    grp.visible = false;
                }
                constexpr int64_t kMaxOraCoord = 1000000000LL;
                const int64_t dx = std::clamp<int64_t>(attrs.value(QStringLiteral("x")).toLongLong(), -kMaxOraCoord, kMaxOraCoord);
                const int64_t dy = std::clamp<int64_t>(attrs.value(QStringLiteral("y")).toLongLong(), -kMaxOraCoord, kMaxOraCoord);
                grp.x = std::clamp<int64_t>(grp.x + dx, -kMaxOraCoord, kMaxOraCoord);
                grp.y = std::clamp<int64_t>(grp.y + dy, -kMaxOraCoord, kMaxOraCoord);

                groupStack.push_back(grp);
            } else if (name == QLatin1String("layer")) {
                const auto attrs = reader.attributes();
                ParsedLayer pl;
                pl.src = attrs.value(QStringLiteral("src")).toString();
                pl.name = attrs.value(QStringLiteral("name")).toString();
                if (pl.name.isEmpty()) {
                    pl.name = QStringLiteral("Camada %1").arg(parsedLayers.size() + 1);
                }

                bool opOk = false;
                const QString opStr = attrs.value(QStringLiteral("opacity")).toString();
                const double opVal = QLocale::c().toDouble(opStr, &opOk);
                pl.opacity = (opOk && std::isfinite(opVal)) ? std::clamp(static_cast<float>(opVal), 0.0f, 1.0f) : 1.0f;

                const QString visStr = attrs.value(QStringLiteral("visibility")).toString();
                pl.visible = (visStr != QStringLiteral("hidden"));

                const QString compOp = attrs.value(QStringLiteral("composite-op")).toString();
                pl.mode = svgToBlendMode(compOp);

                constexpr int64_t kMaxOraCoord = 1000000000LL;
                pl.x = std::clamp<int64_t>(attrs.value(QStringLiteral("x")).toLongLong(), -kMaxOraCoord, kMaxOraCoord);
                pl.y = std::clamp<int64_t>(attrs.value(QStringLiteral("y")).toLongLong(), -kMaxOraCoord, kMaxOraCoord);

                if (!groupStack.empty()) {
                    const auto& grp = groupStack.back();
                    pl.opacity = std::clamp(pl.opacity * grp.opacity, 0.0f, 1.0f);
                    pl.visible = pl.visible && grp.visible;
                    pl.x = std::clamp<int64_t>(pl.x + grp.x, -kMaxOraCoord, kMaxOraCoord);
                    pl.y = std::clamp<int64_t>(pl.y + grp.y, -kMaxOraCoord, kMaxOraCoord);
                }

                parsedLayers.push_back(std::move(pl));
            }
        } else if (token == QXmlStreamReader::EndElement) {
            if (reader.name() == QLatin1String("stack") && !groupStack.empty()) {
                groupStack.pop_back();
            }
        }
    }

    if (reader.hasError()) {
        if (errorMessage) *errorMessage = QStringLiteral("Sintaxe XML mal formada em stack.xml");
        return false;
    }

    if (imageW <= 0 || imageH <= 0) {
        if (errorMessage) *errorMessage = QStringLiteral("Dimensões de tela inválidas em stack.xml");
        return false;
    }

    if (parsedLayers.empty()) {
        if (errorMessage) *errorMessage = QStringLiteral("Nenhuma camada declarada em stack.xml");
        return false;
    }

    if (parsedLayers.size() > golden::LayerStack::MAX_LAYERS_LIMIT) {
        if (errorMessage) *errorMessage = QStringLiteral("Número de camadas excede o limite máximo de 64");
        return false;
    }

    if (exceedsMemoryBudget(imageW, imageH, parsedLayers.size(), golden::LayerStack::DEFAULT_MAX_MEMORY)) {
        if (errorMessage) *errorMessage = QStringLiteral("Tamanho do documento excede o teto de memória de 1 GiB");
        return false;
    }

    std::vector<golden::Layer> loadedLayers;
    loadedLayers.reserve(parsedLayers.size());

    for (const auto& pl : parsedLayers) {
        const zip_int64_t layerIdx = zip_name_locate(zip, pl.src.toUtf8().constData(), 0);
        if (layerIdx < 0) {
            if (errorMessage) *errorMessage = QStringLiteral("Ficheiro de camada não encontrado no arquivo: %1").arg(pl.src);
            return false;
        }

        zip_stat_t layerStat;
        zip_stat_init(&layerStat);
        if (zip_stat_index(zip, layerIdx, 0, &layerStat) != 0 ||
            (layerStat.valid & ZIP_STAT_SIZE) == 0 ||
            layerStat.size > MaxUncompressedAllowed) {
            if (errorMessage) *errorMessage = QStringLiteral("Metadados de camada inválidos: %1").arg(pl.src);
            return false;
        }

        zip_file_t* zfLayer = zip_fopen_index(zip, layerIdx, 0);
        if (!zfLayer) {
            if (errorMessage) *errorMessage = QStringLiteral("Falha ao abrir imagem de camada: %1").arg(pl.src);
            return false;
        }

        QByteArray layerBytes(static_cast<qsizetype>(layerStat.size), Qt::Uninitialized);
        const zip_int64_t layerRead = zip_fread(zfLayer, layerBytes.data(), layerStat.size);
        zip_fclose(zfLayer);

        if (layerRead != static_cast<zip_int64_t>(layerStat.size)) {
            if (errorMessage) *errorMessage = QStringLiteral("Falha ao ler dados da camada: %1").arg(pl.src);
            return false;
        }

        QImage rgbaImg;
        QString pngErr;
        if (!decodeSafePng(layerBytes, golden::LayerStack::DEFAULT_MAX_MEMORY, rgbaImg, &pngErr)) {
            if (errorMessage) {
                *errorMessage = pngErr.isEmpty()
                    ? QStringLiteral("Imagem PNG de camada corrompida: %1").arg(pl.src)
                    : pngErr;
            }
            return false;
        }

        golden::Canvas layerCanvas(imageW, imageH, {0, 0, 0, 0});
        const int64_t srcW = rgbaImg.width();
        const int64_t srcH = rgbaImg.height();
        const int64_t startX64 = std::max<int64_t>(0, pl.x);
        const int64_t startY64 = std::max<int64_t>(0, pl.y);
        const int64_t endX64 = std::min<int64_t>(imageW, pl.x + srcW);
        const int64_t endY64 = std::min<int64_t>(imageH, pl.y + srcH);

        if (startX64 < endX64 && startY64 < endY64) {
            const int startX = static_cast<int>(startX64);
            const int startY = static_cast<int>(startY64);
            const int endY = static_cast<int>(endY64);
            const int copyW = static_cast<int>(endX64 - startX64);
            const int imgX = static_cast<int>(startX64 - pl.x);
            for (int y = startY; y < endY; ++y) {
                const int imgY = static_cast<int>(static_cast<int64_t>(y) - pl.y);
                const uchar* srcLine = rgbaImg.constScanLine(imgY) + static_cast<size_t>(imgX) * 4ULL;
                uint8_t* dstLine = layerCanvas.rawData().data() +
                    (static_cast<size_t>(y) * static_cast<size_t>(imageW) + static_cast<size_t>(startX)) * 4ULL;
                std::memcpy(dstLine, srcLine, static_cast<size_t>(copyW) * 4ULL);
            }
        }

        golden::Layer l(imageW, imageH, pl.name.toStdString());
        l.canvas() = std::move(layerCanvas);
        l.setVisible(pl.visible);
        l.setOpacity(pl.opacity);
        l.setBlendMode(pl.mode);

        loadedLayers.push_back(std::move(l));
    }

    zipGuard.close();

    golden::LayerStack newStack(imageW, imageH, {0, 0, 0, 0});
    newStack.layer(0) = std::move(loadedLayers.back());

    for (int k = static_cast<int>(loadedLayers.size()) - 2; k >= 0; --k) {
        if (!newStack.insertLayer(newStack.layerCount(), std::move(loadedLayers[static_cast<size_t>(k)]))) {
            if (errorMessage) {
                *errorMessage = QString::fromStdString(newStack.lastError());
            }
            return false;
        }
    }

    newStack.setActiveIndex(static_cast<int>(newStack.layerCount() - 1));
    newStack.invalidate();

    stack = std::move(newStack);
    return true;
}

} // namespace golden_app
