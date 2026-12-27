// Golden Paint - Krita-Derived OpenRaster (.ora) & Image Export I/O
// Adapted from Krita plugins/impex/ora (Cyrille Berger, Carsten Hartenfels):
//   SPDX-License-Identifier: GPL-2.0-or-later / GPL-3.0-or-later

#include "krita_ora_io.h"

#include <QBuffer>
#include <QDomDocument>
#include <QFile>
#include <QFileInfo>
#include <QImageReader>
#include <QImageWriter>
#include <QPainter>
#include <QSaveFile>
#include <zip.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace krita_engine {

namespace {

constexpr int kMaxOraDim = 16384;
constexpr qint64 kMaxEntryBytes = 256LL * 1024 * 1024;

bool isSafeZipEntry(const QString& name)
{
    if (name.isEmpty() || name.startsWith('/') || name.startsWith('\\'))
        return false;
    if (name.contains(QStringLiteral("..")) || name.contains(':'))
        return false;
    return true;
}

QByteArray encodePng(const QImage& img)
{
    QByteArray ba;
    QBuffer buf(&ba);
    buf.open(QIODevice::WriteOnly);
    img.save(&buf, "PNG");
    return ba;
}

bool readZipEntry(zip_t* z, const char* name, QByteArray& out)
{
    zip_stat_t st;
    if (zip_stat(z, name, 0, &st) != 0)
        return false;
    if ((st.valid & ZIP_STAT_SIZE) && qint64(st.size) > kMaxEntryBytes)
        return false;

    zip_file_t* zf = zip_fopen(z, name, 0);
    if (!zf) return false;
    out.clear();
    char chunk[16384];
    zip_int64_t n = 0;
    while ((n = zip_fread(zf, chunk, sizeof(chunk))) > 0) {
        if (out.size() + n > kMaxEntryBytes) {
            zip_fclose(zf);
            out.clear();
            return false;
        }
        out.append(chunk, int(n));
    }
    zip_fclose(zf);
    return n >= 0;
}

bool addZipBytes(zip_t* z, const char* name, const QByteArray& data, bool storeUncompressed = false)
{
    void* copy = std::malloc(size_t(std::max<qsizetype>(1, data.size())));
    if (!copy) return false;
    if (!data.isEmpty())
        std::memcpy(copy, data.constData(), size_t(data.size()));
    zip_source_t* src = zip_source_buffer(z, copy, zip_uint64_t(data.size()), 1);
    if (!src) {
        std::free(copy);
        return false;
    }
    zip_int64_t idx = zip_file_add(z, name, src, ZIP_FL_OVERWRITE | ZIP_FL_ENC_UTF_8);
    if (idx < 0) {
        zip_source_free(src);
        return false;
    }
    if (storeUncompressed)
        zip_set_file_compression(z, zip_uint64_t(idx), ZIP_CM_STORE, 0);
    return true;
}

void collectOraLayersBottomToTop(const QDomElement& stackElem, QVector<QDomElement>& out)
{
    QVector<QDomElement> children;
    for (QDomElement e = stackElem.firstChildElement(); !e.isNull(); e = e.nextSiblingElement()) {
        children.push_back(e);
    }
    for (int i = children.size() - 1; i >= 0; --i) {
        const QDomElement& e = children[i];
        if (e.tagName() == QLatin1String("layer"))
            out.push_back(e);
        else if (e.tagName() == QLatin1String("stack"))
            collectOraLayersBottomToTop(e, out);
    }
}

} // anonymous namespace

bool KritaOraIO::saveOra(const KritaDocument& doc, const QString& filePath, QString* errorOut)
{
    QString tmpPath = filePath + QStringLiteral(".tmp");
    QFile::remove(tmpPath);

    int err = 0;
    zip_t* z = zip_open(tmpPath.toUtf8().constData(), ZIP_CREATE | ZIP_TRUNCATE, &err);
    if (!z) {
        if (errorOut) *errorOut = QStringLiteral("Failed to create ORA archive.");
        return false;
    }

    QImage merged = doc.composite();
    QImage thumb = merged.scaled(256, 256, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QDomDocument xml;
    xml.appendChild(xml.createProcessingInstruction(QStringLiteral("xml"),
                    QStringLiteral("version='1.0' encoding='UTF-8'")));
    QDomElement imgEl = xml.createElement(QStringLiteral("image"));
    imgEl.setAttribute(QStringLiteral("version"), QStringLiteral("0.0.3"));
    imgEl.setAttribute(QStringLiteral("w"), doc.width());
    imgEl.setAttribute(QStringLiteral("h"), doc.height());
    xml.appendChild(imgEl);

    QDomElement stackEl = xml.createElement(QStringLiteral("stack"));
    imgEl.appendChild(stackEl);

    bool ok = addZipBytes(z, "mimetype", QByteArray("image/openraster"), true);

    // Emit layers top-to-bottom per OpenRaster spec
    int layerIdx = 0;
    for (int i = doc.layerCount() - 1; i >= 0 && ok; --i) {
        const Layer* l = doc.layerAt(i);
        QString entry = QStringLiteral("data/layer%1.png").arg(layerIdx++);
        QDomElement le = xml.createElement(QStringLiteral("layer"));
        le.setAttribute(QStringLiteral("name"), l->name);
        le.setAttribute(QStringLiteral("src"), entry);
        le.setAttribute(QStringLiteral("x"), 0);
        le.setAttribute(QStringLiteral("y"), 0);
        le.setAttribute(QStringLiteral("opacity"), QString::number(l->opacity, 'f', 4));
        le.setAttribute(QStringLiteral("visibility"), l->visible ? QStringLiteral("visible") : QStringLiteral("hidden"));
        le.setAttribute(QStringLiteral("composite-op"), blendModeToOraOp(l->blendMode));
        if (l->locked)
            le.setAttribute(QStringLiteral("edit-locked"), QStringLiteral("true"));
        stackEl.appendChild(le);

        ok = addZipBytes(z, entry.toUtf8().constData(), encodePng(l->image));
    }

    if (ok) ok = addZipBytes(z, "stack.xml", xml.toByteArray(2));
    if (ok) ok = addZipBytes(z, "mergedimage.png", encodePng(merged));
    if (ok) ok = addZipBytes(z, "Thumbnails/thumbnail.png", encodePng(thumb));

    if (!ok || zip_close(z) != 0) {
        zip_discard(z);
        QFile::remove(tmpPath);
        if (errorOut) *errorOut = QStringLiteral("Failed to write OpenRaster (.ora) archive.");
        return false;
    }

    QFile::remove(filePath);
    if (!QFile::rename(tmpPath, filePath)) {
        QFile::remove(tmpPath);
        if (errorOut) *errorOut = QStringLiteral("Failed to commit saved .ora file.");
        return false;
    }
    return true;
}

bool KritaOraIO::loadOra(KritaDocument& doc, const QString& filePath, QString* errorOut)
{
    int err = 0;
    zip_t* z = zip_open(filePath.toUtf8().constData(), ZIP_RDONLY, &err);
    if (!z) {
        if (errorOut) *errorOut = QStringLiteral("Could not open OpenRaster (.ora) archive.");
        return false;
    }

    QByteArray stackBytes;
    if (!readZipEntry(z, "stack.xml", stackBytes)) {
        zip_close(z);
        if (errorOut) *errorOut = QStringLiteral("Invalid OpenRaster file: missing stack.xml.");
        return false;
    }

    QDomDocument xml;
    if (!xml.setContent(stackBytes)) {
        zip_close(z);
        if (errorOut) *errorOut = QStringLiteral("Malformed stack.xml in OpenRaster file.");
        return false;
    }

    QDomElement imgEl = xml.documentElement();
    if (imgEl.tagName() != QLatin1String("image")) {
        zip_close(z);
        if (errorOut) *errorOut = QStringLiteral("Missing <image> element in stack.xml.");
        return false;
    }

    int w = imgEl.attribute(QStringLiteral("w")).toInt();
    int h = imgEl.attribute(QStringLiteral("h")).toInt();
    if (w <= 0 || h <= 0 || w > kMaxOraDim || h > kMaxOraDim) {
        zip_close(z);
        if (errorOut) *errorOut = QStringLiteral("Invalid OpenRaster dimensions.");
        return false;
    }

    QVector<QDomElement> xmlLayers;
    QDomElement rootStack = imgEl.firstChildElement(QStringLiteral("stack"));
    if (!rootStack.isNull())
        collectOraLayersBottomToTop(rootStack, xmlLayers);

    QVector<Layer> loaded;
    for (int i = 0; i < xmlLayers.size(); ++i) {
        const QDomElement& el = xmlLayers[i];
        QString src = el.attribute(QStringLiteral("src"));
        if (!isSafeZipEntry(src)) continue;

        Layer l;
        l.name = el.attribute(QStringLiteral("name"));
        if (l.name.isEmpty()) l.name = QStringLiteral("Layer %1").arg(i + 1);
        bool opOk = false;
        double op = el.attribute(QStringLiteral("opacity"), QStringLiteral("1.0")).toDouble(&opOk);
        l.opacity = opOk ? std::clamp(op, 0.0, 1.0) : 1.0;
        l.visible = (el.attribute(QStringLiteral("visibility")) != QLatin1String("hidden"));
        l.locked = (el.attribute(QStringLiteral("edit-locked")) == QLatin1String("true"));
        l.blendMode = oraOpToBlendMode(el.attribute(QStringLiteral("composite-op")));

        int lx = el.attribute(QStringLiteral("x"), QStringLiteral("0")).toInt();
        int ly = el.attribute(QStringLiteral("y"), QStringLiteral("0")).toInt();

        l.image = QImage(w, h, QImage::Format_RGBA8888);
        l.image.fill(Qt::transparent);

        QByteArray pngBytes;
        if (readZipEntry(z, src.toUtf8().constData(), pngBytes)) {
            QImage part;
            if (part.loadFromData(pngBytes, "PNG")) {
                QPainter p(&l.image);
                p.drawImage(lx, ly, part);
            }
        }
        loaded.push_back(l);
    }

    zip_close(z);
    doc.loadLayers(w, h, loaded, true);
    doc.setFilePath(filePath);
    return true;
}

bool KritaOraIO::exportImage(const KritaDocument& doc, const QString& filePath,
                             const QString& format, int quality,
                             bool flattenWhite, QString* errorOut)
{
    QImage out = doc.composite();
    QString fmt = format.toUpper();
    if (flattenWhite || fmt == QLatin1String("JPG") || fmt == QLatin1String("JPEG") || fmt == QLatin1String("BMP")) {
        QImage opaque(out.size(), QImage::Format_RGB32);
        opaque.fill(Qt::white);
        QPainter p(&opaque);
        p.drawImage(0, 0, out);
        out = opaque;
    }
    QImageWriter writer(filePath, fmt.toLatin1());
    writer.setQuality(std::clamp(quality, 1, 100));
    if (!writer.write(out)) {
        if (errorOut) *errorOut = writer.errorString();
        return false;
    }
    return true;
}

bool KritaOraIO::loadImage(KritaDocument& doc, const QString& filePath, QString* errorOut)
{
    if (filePath.endsWith(QLatin1String(".ora"), Qt::CaseInsensitive))
        return loadOra(doc, filePath, errorOut);

    QImageReader reader(filePath);
    reader.setAutoTransform(true);
    QImage img = reader.read();
    if (img.isNull()) {
        if (errorOut) *errorOut = reader.errorString();
        return false;
    }

    Layer l;
    l.name = QFileInfo(filePath).baseName();
    if (l.name.isEmpty()) l.name = QStringLiteral("Layer 1");
    l.image = img.convertToFormat(QImage::Format_RGBA8888);

    QVector<Layer> layers;
    layers.push_back(l);
    doc.loadLayers(l.image.width(), l.image.height(), layers, l.image.hasAlphaChannel());
    doc.setFilePath(filePath);
    return true;
}

} // namespace krita_engine
