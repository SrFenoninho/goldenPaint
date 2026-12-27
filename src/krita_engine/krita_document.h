// Golden Paint - Krita-Derived Layered Document & Composite Ops Engine
// Composite math adapted from Krita (libs/pigment/compositeops/KoCompositeOpFunctions.h):
//   SPDX-FileCopyrightText: 2011 Silvio Heinrich <plassy@web.de>
//   SPDX-License-Identifier: LGPL-2.1-or-later / GPL-3.0-or-later

#pragma once

#include <QColor>
#include <QImage>
#include <QObject>
#include <QRect>
#include <QString>
#include <QUuid>
#include <QVector>

namespace krita_engine {

enum class BlendMode {
    Normal = 0,
    Multiply,
    Screen,
    Overlay,
    Darken,
    Lighten,
    ColorDodge,
    ColorBurn,
    HardLight,
    SoftLight,
    Difference,
    Exclusion,
    Addition,
    Subtract
};

QString blendModeDisplayName(BlendMode mode, bool pt = false);
QString blendModeToOraOp(BlendMode mode);
BlendMode oraOpToBlendMode(const QString& op);
QVector<BlendMode> allBlendModes();

struct Layer {
    QString id;
    QString name;
    QImage image; // QImage::Format_RGBA8888
    qreal opacity = 1.0;
    bool visible = true;
    bool locked = false;
    BlendMode blendMode = BlendMode::Normal;

    Layer() : id(QUuid::createUuid().toString(QUuid::WithoutBraces)) {}
};

struct HistoryEntry {
    QString description;
    int width = 0;
    int height = 0;
    bool transparentCanvas = false;
    int activeLayerIndex = 0;
    QVector<Layer> layers;
};

class KritaDocument : public QObject {
    Q_OBJECT
public:
    explicit KritaDocument(QObject* parent = nullptr);

    void reset(int width, int height, bool transparent = false);
    void loadLayers(int width, int height, const QVector<Layer>& layers, bool transparent);

    int width() const { return m_width; }
    int height() const { return m_height; }
    QSize size() const { return QSize(m_width, m_height); }
    bool transparentCanvas() const { return m_transparentCanvas; }
    bool showCanvas() const { return m_showCanvas; }
    bool isModified() const { return m_modified; }
    QString filePath() const { return m_filePath; }

    void setTransparentCanvas(bool transparent);
    void setShowCanvas(bool show);
    void setFilePath(const QString& path);
    void setModified(bool modified);

    // Layer stack (0 = bottom, size()-1 = top)
    int layerCount() const { return m_layers.size(); }
    const QVector<Layer>& layers() const { return m_layers; }
    Layer* layerAt(int index);
    const Layer* layerAt(int index) const;
    int activeLayerIndex() const { return m_activeLayerIndex; }
    Layer* activeLayer();
    const Layer* activeLayer() const;
    void setActiveLayerIndex(int index);

    // Layer operations (all push Undo snapshot)
    int addLayer(const QString& name = QString());
    int duplicateLayer(int index);
    bool removeLayer(int index);
    void clearLayer(int index);
    bool moveLayer(int fromIndex, int toIndex);
    bool mergeDown(int index);
    void flattenAll();
    void setLayerVisible(int index, bool visible);
    void setLayerLocked(int index, bool locked);
    void setLayerOpacity(int index, qreal opacity);
    void setLayerBlendMode(int index, BlendMode mode);
    void renameLayer(int index, const QString& name);

    // Canvas transforms (all push Undo snapshot)
    void resizeCanvas(int newW, int newH, bool resample);
    void cropCanvas(const QRect& rect);
    void rotate90(bool clockwise);
    void flipCanvas(bool horizontal);

    // Krita compositing
    QImage composite(const QRect& region = QRect()) const;
    static void blendImageOnto(QImage& dst, const QImage& src, qreal opacity,
                               BlendMode mode, const QRect& clip = QRect());

    // History (Undo/Redo + Paint 3D History Scrubber)
    void pushHistory(const QString& description);
    bool canUndo() const { return m_historyIndex > 0; }
    bool canRedo() const { return m_historyIndex + 1 < m_history.size(); }
    int historyCount() const { return m_history.size(); }
    int historyIndex() const { return m_historyIndex; }
    QString historyLabel(int index) const;
    void undo();
    void redo();
    void jumpToHistory(int index);

    void notifyContentChanged(const QRect& dirty = QRect());

signals:
    void documentChanged(const QRect& dirtyRect);
    void layersChanged();
    void historyChanged();
    void canvasSizeChanged(int width, int height);
    void metadataChanged();

private:
    static constexpr int kMaxHistory = 60;
    static constexpr int kMaxLayers = 64;

    void applyHistoryEntry(const HistoryEntry& entry);

    int m_width = 1200;
    int m_height = 750;
    bool m_transparentCanvas = false;
    bool m_showCanvas = true;
    bool m_modified = false;
    QString m_filePath;

    QVector<Layer> m_layers;
    int m_activeLayerIndex = 0;

    QVector<HistoryEntry> m_history;
    int m_historyIndex = -1;
};

} // namespace krita_engine
