// Golden Paint - Krita-Derived Layered Document & Composite Ops Engine
// Composite math adapted from Krita (libs/pigment/compositeops/KoCompositeOpFunctions.h):
//   SPDX-FileCopyrightText: 2011 Silvio Heinrich <plassy@web.de>
//   SPDX-License-Identifier: LGPL-2.1-or-later / GPL-3.0-or-later

#include "krita_document.h"

#include <QPainter>
#include <QTransform>

#include <algorithm>
#include <cmath>

namespace krita_engine {

namespace {

inline float blendChannel(float s, float d, BlendMode mode)
{
    switch (mode) {
    case BlendMode::Normal:
        return s;
    case BlendMode::Multiply:
        return s * d;
    case BlendMode::Screen:
        return 1.0f - (1.0f - s) * (1.0f - d);
    case BlendMode::Overlay:
        return (d < 0.5f) ? (2.0f * s * d) : (1.0f - 2.0f * (1.0f - s) * (1.0f - d));
    case BlendMode::Darken:
        return std::min(s, d);
    case BlendMode::Lighten:
        return std::max(s, d);
    case BlendMode::ColorDodge:
        if (s >= 0.9999f) return 1.0f;
        return std::min(1.0f, d / (1.0f - s));
    case BlendMode::ColorBurn:
        if (s <= 0.0001f) return 0.0f;
        return 1.0f - std::min(1.0f, (1.0f - d) / s);
    case BlendMode::HardLight:
        return (s < 0.5f) ? (2.0f * s * d) : (1.0f - 2.0f * (1.0f - s) * (1.0f - d));
    case BlendMode::SoftLight:
        // Krita SVG / W3C soft light formula
        if (s <= 0.5f) {
            return d - (1.0f - 2.0f * s) * d * (1.0f - d);
        } else {
            float g = (d <= 0.25f) ? (((16.0f * d - 12.0f) * d + 4.0f) * d) : std::sqrt(d);
            return d + (2.0f * s - 1.0f) * (g - d);
        }
    case BlendMode::Difference:
        return std::fabs(d - s);
    case BlendMode::Exclusion:
        return s + d - 2.0f * s * d;
    case BlendMode::Addition:
        return std::min(1.0f, d + s);
    case BlendMode::Subtract:
        return std::max(0.0f, d - s);
    }
    return s;
}

inline uint8_t toU8(float v)
{
    return static_cast<uint8_t>(std::clamp(int(std::lround(v * 255.0f)), 0, 255));
}

} // anonymous namespace

QString blendModeDisplayName(BlendMode mode, bool pt)
{
    switch (mode) {
    case BlendMode::Normal:     return QStringLiteral("Normal");
    case BlendMode::Multiply:   return pt ? QStringLiteral("Multiplicar") : QStringLiteral("Multiply");
    case BlendMode::Screen:     return pt ? QStringLiteral("Ecrã") : QStringLiteral("Screen");
    case BlendMode::Overlay:    return pt ? QStringLiteral("Sobrepor") : QStringLiteral("Overlay");
    case BlendMode::Darken:     return pt ? QStringLiteral("Escurecer") : QStringLiteral("Darken");
    case BlendMode::Lighten:    return pt ? QStringLiteral("Clarear") : QStringLiteral("Lighten");
    case BlendMode::ColorDodge: return pt ? QStringLiteral("Subexposição") : QStringLiteral("Color Dodge");
    case BlendMode::ColorBurn:  return pt ? QStringLiteral("Superexposição") : QStringLiteral("Color Burn");
    case BlendMode::HardLight:  return pt ? QStringLiteral("Luz forte") : QStringLiteral("Hard Light");
    case BlendMode::SoftLight:  return pt ? QStringLiteral("Luz suave") : QStringLiteral("Soft Light");
    case BlendMode::Difference: return pt ? QStringLiteral("Diferença") : QStringLiteral("Difference");
    case BlendMode::Exclusion:  return pt ? QStringLiteral("Exclusão") : QStringLiteral("Exclusion");
    case BlendMode::Addition:   return pt ? QStringLiteral("Adição") : QStringLiteral("Addition");
    case BlendMode::Subtract:   return pt ? QStringLiteral("Subtrair") : QStringLiteral("Subtract");
    }
    return QStringLiteral("Normal");
}

QString blendModeToOraOp(BlendMode mode)
{
    switch (mode) {
    case BlendMode::Multiply:   return QStringLiteral("svg:multiply");
    case BlendMode::Screen:     return QStringLiteral("svg:screen");
    case BlendMode::Overlay:    return QStringLiteral("svg:overlay");
    case BlendMode::Darken:     return QStringLiteral("svg:darken");
    case BlendMode::Lighten:    return QStringLiteral("svg:lighten");
    case BlendMode::ColorDodge: return QStringLiteral("svg:color-dodge");
    case BlendMode::ColorBurn:  return QStringLiteral("svg:color-burn");
    case BlendMode::HardLight:  return QStringLiteral("svg:hard-light");
    case BlendMode::SoftLight:  return QStringLiteral("svg:soft-light");
    case BlendMode::Difference: return QStringLiteral("svg:difference");
    case BlendMode::Exclusion:  return QStringLiteral("svg:exclusion");
    case BlendMode::Addition:   return QStringLiteral("svg:plus");
    case BlendMode::Subtract:   return QStringLiteral("krita:subtract");
    default:                    return QStringLiteral("svg:src-over");
    }
}

BlendMode oraOpToBlendMode(const QString& op)
{
    if (op == QLatin1String("svg:multiply"))    return BlendMode::Multiply;
    if (op == QLatin1String("svg:screen"))      return BlendMode::Screen;
    if (op == QLatin1String("svg:overlay"))     return BlendMode::Overlay;
    if (op == QLatin1String("svg:darken"))      return BlendMode::Darken;
    if (op == QLatin1String("svg:lighten"))     return BlendMode::Lighten;
    if (op == QLatin1String("svg:color-dodge")) return BlendMode::ColorDodge;
    if (op == QLatin1String("svg:color-burn"))  return BlendMode::ColorBurn;
    if (op == QLatin1String("svg:hard-light"))  return BlendMode::HardLight;
    if (op == QLatin1String("svg:soft-light"))  return BlendMode::SoftLight;
    if (op == QLatin1String("svg:difference"))  return BlendMode::Difference;
    if (op == QLatin1String("svg:exclusion"))   return BlendMode::Exclusion;
    if (op == QLatin1String("svg:plus"))        return BlendMode::Addition;
    if (op == QLatin1String("krita:subtract"))  return BlendMode::Subtract;
    return BlendMode::Normal;
}

QVector<BlendMode> allBlendModes()
{
    return {
        BlendMode::Normal, BlendMode::Multiply, BlendMode::Screen, BlendMode::Overlay,
        BlendMode::Darken, BlendMode::Lighten, BlendMode::ColorDodge, BlendMode::ColorBurn,
        BlendMode::HardLight, BlendMode::SoftLight, BlendMode::Difference,
        BlendMode::Exclusion, BlendMode::Addition, BlendMode::Subtract
    };
}

KritaDocument::KritaDocument(QObject* parent)
    : QObject(parent)
{
    reset(1120, 680, false);
}

void KritaDocument::reset(int width, int height, bool transparent)
{
    m_width = std::clamp(width, 1, 8192);
    m_height = std::clamp(height, 1, 8192);
    m_transparentCanvas = transparent;
    m_showCanvas = true;
    m_filePath.clear();
    m_modified = false;

    m_layers.clear();
    Layer first;
    first.name = QStringLiteral("Layer 1");
    first.image = QImage(m_width, m_height, QImage::Format_RGBA8888);
    first.image.fill(QColor(0, 0, 0, 0));
    m_layers.push_back(first);
    m_activeLayerIndex = 0;

    m_history.clear();
    m_historyIndex = -1;
    pushHistory(QStringLiteral("New Canvas"));
    m_modified = false;

    emit canvasSizeChanged(m_width, m_height);
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
    emit metadataChanged();
}

void KritaDocument::loadLayers(int width, int height, const QVector<Layer>& layers, bool transparent)
{
    m_width = std::clamp(width, 1, 8192);
    m_height = std::clamp(height, 1, 8192);
    m_transparentCanvas = transparent;
    m_showCanvas = true;
    m_layers = layers;
    if (m_layers.isEmpty()) {
        Layer first;
        first.name = QStringLiteral("Layer 1");
        first.image = QImage(m_width, m_height, QImage::Format_RGBA8888);
        first.image.fill(QColor(0, 0, 0, 0));
        m_layers.push_back(first);
    }
    for (auto& l : m_layers) {
        if (l.image.format() != QImage::Format_RGBA8888)
            l.image = l.image.convertToFormat(QImage::Format_RGBA8888);
        if (l.image.size() != QSize(m_width, m_height)) {
            QImage normalized(m_width, m_height, QImage::Format_RGBA8888);
            normalized.fill(Qt::transparent);
            QPainter p(&normalized);
            p.drawImage(0, 0, l.image);
            l.image = normalized;
        }
    }
    m_activeLayerIndex = m_layers.size() - 1;
    m_history.clear();
    m_historyIndex = -1;
    pushHistory(QStringLiteral("Open"));
    m_modified = false;

    emit canvasSizeChanged(m_width, m_height);
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
    emit metadataChanged();
}

void KritaDocument::setTransparentCanvas(bool transparent)
{
    if (m_transparentCanvas == transparent) return;
    m_transparentCanvas = transparent;
    pushHistory(transparent ? QStringLiteral("Transparent Canvas") : QStringLiteral("Opaque Canvas"));
    emit documentChanged(QRect(0, 0, m_width, m_height));
    emit metadataChanged();
}

void KritaDocument::setShowCanvas(bool show)
{
    if (m_showCanvas == show) return;
    m_showCanvas = show;
    emit documentChanged(QRect(0, 0, m_width, m_height));
}

void KritaDocument::setFilePath(const QString& path)
{
    if (m_filePath == path) return;
    m_filePath = path;
    emit metadataChanged();
}

void KritaDocument::setModified(bool modified)
{
    if (m_modified == modified) return;
    m_modified = modified;
    emit metadataChanged();
}

Layer* KritaDocument::layerAt(int index)
{
    if (index < 0 || index >= m_layers.size()) return nullptr;
    return &m_layers[index];
}

const Layer* KritaDocument::layerAt(int index) const
{
    if (index < 0 || index >= m_layers.size()) return nullptr;
    return &m_layers[index];
}

Layer* KritaDocument::activeLayer()
{
    return layerAt(m_activeLayerIndex);
}

const Layer* KritaDocument::activeLayer() const
{
    return layerAt(m_activeLayerIndex);
}

void KritaDocument::setActiveLayerIndex(int index)
{
    if (index < 0 || index >= m_layers.size() || index == m_activeLayerIndex)
        return;
    m_activeLayerIndex = index;
    emit layersChanged();
}

int KritaDocument::addLayer(const QString& name)
{
    if (m_layers.size() >= kMaxLayers)
        return -1;
    Layer l;
    l.name = name.isEmpty() ? QStringLiteral("Layer %1").arg(m_layers.size() + 1) : name;
    l.image = QImage(m_width, m_height, QImage::Format_RGBA8888);
    l.image.fill(Qt::transparent);

    int insertPos = std::clamp(m_activeLayerIndex + 1, 0, int(m_layers.size()));
    m_layers.insert(insertPos, l);
    m_activeLayerIndex = insertPos;
    pushHistory(QStringLiteral("Add Layer"));
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
    return insertPos;
}

int KritaDocument::duplicateLayer(int index)
{
    if (index < 0 || index >= m_layers.size() || m_layers.size() >= kMaxLayers)
        return -1;
    Layer copy = m_layers[index];
    copy.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    copy.name = m_layers[index].name + QStringLiteral(" Copy");
    copy.image = m_layers[index].image.copy();
    int insertPos = index + 1;
    m_layers.insert(insertPos, copy);
    m_activeLayerIndex = insertPos;
    pushHistory(QStringLiteral("Duplicate Layer"));
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
    return insertPos;
}

bool KritaDocument::removeLayer(int index)
{
    if (m_layers.size() <= 1 || index < 0 || index >= m_layers.size())
        return false;
    m_layers.removeAt(index);
    m_activeLayerIndex = std::clamp(m_activeLayerIndex, 0, int(m_layers.size()) - 1);
    pushHistory(QStringLiteral("Delete Layer"));
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
    return true;
}

void KritaDocument::clearLayer(int index)
{
    if (auto* l = layerAt(index)) {
        if (l->locked) return;
        l->image.detach();
        l->image.fill(QColor(0, 0, 0, 0));
        pushHistory(QStringLiteral("Clear Layer"));
        emit layersChanged();
        emit documentChanged(QRect(0, 0, m_width, m_height));
    }
}

bool KritaDocument::moveLayer(int fromIndex, int toIndex)
{
    if (fromIndex < 0 || fromIndex >= m_layers.size() ||
        toIndex < 0 || toIndex >= m_layers.size() || fromIndex == toIndex)
        return false;
    Layer l = m_layers.takeAt(fromIndex);
    m_layers.insert(toIndex, l);
    m_activeLayerIndex = toIndex;
    pushHistory(QStringLiteral("Reorder Layer"));
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
    return true;
}

bool KritaDocument::mergeDown(int index)
{
    if (index <= 0 || index >= m_layers.size())
        return false;
    const Layer& upper = m_layers[index];
    Layer& lower = m_layers[index - 1];
    lower.image.detach();
    if (upper.visible && upper.opacity > 0.0) {
        blendImageOnto(lower.image, upper.image, upper.opacity, upper.blendMode);
    }
    m_layers.removeAt(index);
    m_activeLayerIndex = index - 1;
    pushHistory(QStringLiteral("Merge Down"));
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
    return true;
}

void KritaDocument::flattenAll()
{
    QImage flat = composite();
    m_layers.clear();
    Layer first;
    first.name = QStringLiteral("Layer 1");
    first.image = flat;
    m_layers.push_back(first);
    m_activeLayerIndex = 0;
    pushHistory(QStringLiteral("Flatten Layers"));
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
}

void KritaDocument::setLayerVisible(int index, bool visible)
{
    if (auto* l = layerAt(index)) {
        if (l->visible == visible) return;
        l->visible = visible;
        pushHistory(visible ? QStringLiteral("Show Layer") : QStringLiteral("Hide Layer"));
        emit layersChanged();
        emit documentChanged(QRect(0, 0, m_width, m_height));
    }
}

void KritaDocument::setLayerLocked(int index, bool locked)
{
    if (auto* l = layerAt(index)) {
        if (l->locked == locked) return;
        l->locked = locked;
        emit layersChanged();
    }
}

void KritaDocument::setLayerOpacity(int index, qreal opacity)
{
    if (auto* l = layerAt(index)) {
        qreal clamped = std::clamp(opacity, 0.0, 1.0);
        if (qFuzzyCompare(l->opacity + 1.0, clamped + 1.0)) return;
        l->opacity = clamped;
        emit layersChanged();
        emit documentChanged(QRect(0, 0, m_width, m_height));
    }
}

void KritaDocument::setLayerBlendMode(int index, BlendMode mode)
{
    if (auto* l = layerAt(index)) {
        if (l->blendMode == mode) return;
        l->blendMode = mode;
        pushHistory(QStringLiteral("Blend Mode"));
        emit layersChanged();
        emit documentChanged(QRect(0, 0, m_width, m_height));
    }
}

void KritaDocument::renameLayer(int index, const QString& name)
{
    if (auto* l = layerAt(index)) {
        QString trimmed = name.trimmed();
        if (trimmed.isEmpty() || l->name == trimmed) return;
        l->name = trimmed;
        pushHistory(QStringLiteral("Rename Layer"));
        emit layersChanged();
    }
}

void KritaDocument::resizeCanvas(int newW, int newH, bool resample)
{
    newW = std::clamp(newW, 1, 8192);
    newH = std::clamp(newH, 1, 8192);
    if (newW == m_width && newH == m_height) return;

    for (int i = 0; i < m_layers.size(); ++i) {
        if (resample) {
            m_layers[i].image = m_layers[i].image.scaled(
                newW, newH, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                .convertToFormat(QImage::Format_RGBA8888);
        } else {
            QImage next(newW, newH, QImage::Format_RGBA8888);
            next.fill(QColor(0, 0, 0, 0));
            QPainter p(&next);
            p.drawImage(0, 0, m_layers[i].image);
            m_layers[i].image = next;
        }
    }
    m_width = newW;
    m_height = newH;
    pushHistory(resample ? QStringLiteral("Resample Canvas") : QStringLiteral("Resize Canvas"));
    emit canvasSizeChanged(m_width, m_height);
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
}

void KritaDocument::cropCanvas(const QRect& rect)
{
    QRect r = rect.intersected(QRect(0, 0, m_width, m_height));
    if (r.width() < 1 || r.height() < 1) return;

    for (auto& l : m_layers) {
        l.image = l.image.copy(r).convertToFormat(QImage::Format_RGBA8888);
    }
    m_width = r.width();
    m_height = r.height();
    pushHistory(QStringLiteral("Crop Canvas"));
    emit canvasSizeChanged(m_width, m_height);
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
}

void KritaDocument::rotate90(bool clockwise)
{
    QTransform tf;
    tf.rotate(clockwise ? 90.0 : -90.0);
    for (auto& l : m_layers) {
        l.image = l.image.transformed(tf, Qt::FastTransformation)
                         .convertToFormat(QImage::Format_RGBA8888);
    }
    std::swap(m_width, m_height);
    pushHistory(clockwise ? QStringLiteral("Rotate 90° CW") : QStringLiteral("Rotate 90° CCW"));
    emit canvasSizeChanged(m_width, m_height);
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
}

void KritaDocument::flipCanvas(bool horizontal)
{
    for (auto& l : m_layers) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 9, 0)
        l.image = l.image.flipped(horizontal ? Qt::Horizontal : Qt::Vertical)
                         .convertToFormat(QImage::Format_RGBA8888);
#else
        l.image = l.image.mirrored(horizontal, !horizontal)
                         .convertToFormat(QImage::Format_RGBA8888);
#endif
    }
    pushHistory(horizontal ? QStringLiteral("Flip Horizontal") : QStringLiteral("Flip Vertical"));
    emit layersChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
}

void KritaDocument::blendImageOnto(QImage& dst, const QImage& src, qreal opacity,
                                   BlendMode mode, const QRect& clip)
{
    if (dst.format() != QImage::Format_RGBA8888)
        dst = dst.convertToFormat(QImage::Format_RGBA8888);
    QImage srcRgba = (src.format() == QImage::Format_RGBA8888)
        ? src : src.convertToFormat(QImage::Format_RGBA8888);

    QRect r = clip.isValid()
        ? clip.intersected(QRect(0, 0, std::min(dst.width(), srcRgba.width()),
                                       std::min(dst.height(), srcRgba.height())))
        : QRect(0, 0, std::min(dst.width(), srcRgba.width()),
                      std::min(dst.height(), srcRgba.height()));
    if (r.isEmpty()) return;

    const float layerOp = float(std::clamp(opacity, 0.0, 1.0));
    if (layerOp <= 0.0001f) return;

    const int x0 = r.left(), x1 = r.right();
    for (int y = r.top(); y <= r.bottom(); ++y) {
        const uint8_t* sp = srcRgba.constScanLine(y) + x0 * 4;
        uint8_t* dp = dst.scanLine(y) + x0 * 4;
        for (int x = x0; x <= x1; ++x, sp += 4, dp += 4) {
            float sa = (sp[3] / 255.0f) * layerOp;
            if (sa <= 0.0001f) continue;

            float sr = sp[0] / 255.0f;
            float sg = sp[1] / 255.0f;
            float sb = sp[2] / 255.0f;

            float da = dp[3] / 255.0f;
            if (da <= 0.0001f && mode == BlendMode::Normal) {
                dp[0] = sp[0];
                dp[1] = sp[1];
                dp[2] = sp[2];
                dp[3] = toU8(sa);
                continue;
            }

            float dr = dp[0] / 255.0f;
            float dg = dp[1] / 255.0f;
            float db = dp[2] / 255.0f;

            float br = (da > 0.0001f) ? blendChannel(sr, dr, mode) : sr;
            float bg = (da > 0.0001f) ? blendChannel(sg, dg, mode) : sg;
            float bb = (da > 0.0001f) ? blendChannel(sb, db, mode) : sb;

            // Porter-Duff Source-Over with Krita blended RGB
            float outA = sa + da * (1.0f - sa);
            if (outA <= 0.0001f) {
                dp[0] = dp[1] = dp[2] = dp[3] = 0;
                continue;
            }
            float cr = (sa * (1.0f - da) * sr + sa * da * br + da * (1.0f - sa) * dr) / outA;
            float cg = (sa * (1.0f - da) * sg + sa * da * bg + da * (1.0f - sa) * dg) / outA;
            float cb = (sa * (1.0f - da) * sb + sa * da * bb + da * (1.0f - sa) * db) / outA;

            dp[0] = toU8(cr);
            dp[1] = toU8(cg);
            dp[2] = toU8(cb);
            dp[3] = toU8(outA);
        }
    }
}

QImage KritaDocument::composite(const QRect& region) const
{
    QRect r = region.isValid()
        ? region.intersected(QRect(0, 0, m_width, m_height))
        : QRect(0, 0, m_width, m_height);

    QImage out(m_width, m_height, QImage::Format_RGBA8888);
    if (!m_transparentCanvas && m_showCanvas)
        out.fill(QColor(255, 255, 255, 255));
    else
        out.fill(QColor(0, 0, 0, 0));

    for (const auto& l : m_layers) {
        if (!l.visible || l.opacity <= 0.0001)
            continue;
        blendImageOnto(out, l.image, l.opacity, l.blendMode, r);
    }
    return out;
}

void KritaDocument::pushHistory(const QString& description)
{
    if (m_historyIndex + 1 < m_history.size()) {
        m_history.resize(m_historyIndex + 1);
    }
    HistoryEntry e;
    e.description = description;
    e.width = m_width;
    e.height = m_height;
    e.transparentCanvas = m_transparentCanvas;
    e.activeLayerIndex = m_activeLayerIndex;
    e.layers.reserve(m_layers.size());
    for (const auto& l : m_layers) {
        Layer snap = l;
        snap.image = l.image.copy(); // deep copy for immutable snapshot
        e.layers.push_back(snap);
    }

    m_history.push_back(e);
    if (m_history.size() > kMaxHistory) {
        m_history.removeFirst();
    }
    m_historyIndex = m_history.size() - 1;
    m_modified = true;
    emit historyChanged();
    emit metadataChanged();
}

QString KritaDocument::historyLabel(int index) const
{
    if (index < 0 || index >= m_history.size()) return {};
    return m_history[index].description;
}

void KritaDocument::applyHistoryEntry(const HistoryEntry& entry)
{
    const bool sizeChanged = (m_width != entry.width || m_height != entry.height);
    m_width = entry.width;
    m_height = entry.height;
    m_transparentCanvas = entry.transparentCanvas;
    m_activeLayerIndex = std::clamp(entry.activeLayerIndex, 0, std::max(0, int(entry.layers.size()) - 1));
    m_layers.clear();
    for (const auto& l : entry.layers) {
        Layer copy = l;
        copy.image = l.image.copy();
        m_layers.push_back(copy);
    }
    m_modified = (m_historyIndex > 0);
    if (sizeChanged)
        emit canvasSizeChanged(m_width, m_height);
    emit layersChanged();
    emit historyChanged();
    emit documentChanged(QRect(0, 0, m_width, m_height));
    emit metadataChanged();
}

void KritaDocument::undo()
{
    if (!canUndo()) return;
    --m_historyIndex;
    applyHistoryEntry(m_history[m_historyIndex]);
}

void KritaDocument::redo()
{
    if (!canRedo()) return;
    ++m_historyIndex;
    applyHistoryEntry(m_history[m_historyIndex]);
}

void KritaDocument::jumpToHistory(int index)
{
    if (index < 0 || index >= m_history.size() || index == m_historyIndex)
        return;
    m_historyIndex = index;
    applyHistoryEntry(m_history[m_historyIndex]);
}

void KritaDocument::notifyContentChanged(const QRect& dirty)
{
    m_modified = true;
    emit documentChanged(dirty.isValid() ? dirty : QRect(0, 0, m_width, m_height));
}

} // namespace krita_engine
