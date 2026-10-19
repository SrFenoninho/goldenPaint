#include "canvas_item.h"
#include "image_io.h"

#include <QImage>
#include <QtQml>

void registerGoldenPaintTypes() {
    Q_INIT_RESOURCE(qml);
    qmlRegisterType<GoldenCanvasItem>("GoldenPaint", 1, 0, "GoldenCanvasItem");
}

GoldenCanvasItem::GoldenCanvasItem(QQuickItem* parent)
    : QQuickPaintedItem(parent),
      m_canvas(800, 600, {255, 255, 255, 255}),
      m_brush({0, 0, 0, 255}, 4),
      m_eraser(10, {255, 255, 255, 255}),
      m_undoStack(m_canvas) {
    setWidth(m_canvas.width());
    setHeight(m_canvas.height());

    m_palette = QVariantList{
        QStringLiteral("#ffffff"),
        QStringLiteral("#c3c3c3"),
        QStringLiteral("#585858"),
        QStringLiteral("#000000"),
        QStringLiteral("#88001b"),
        QStringLiteral("#ec1c24"),
        QStringLiteral("#ff7f27"),
        QStringLiteral("#ffca18"),
        QStringLiteral("#fdeca6"),
        QStringLiteral("#fff200"),
        QStringLiteral("#c4ff0e"),
        QStringLiteral("#0ed145"),
        QStringLiteral("#8cfffb"),
        QStringLiteral("#00a8f3"),
        QStringLiteral("#3f48cc"),
        QStringLiteral("#b83dba"),
        QStringLiteral("#ffaec8"),
        QStringLiteral("#b97a56")
    };
}

int GoldenCanvasItem::canvasWidth() const {
    return m_canvas.width();
}

int GoldenCanvasItem::canvasHeight() const {
    return m_canvas.height();
}

bool GoldenCanvasItem::canUndo() const {
    return m_undoStack.canUndo();
}

bool GoldenCanvasItem::canRedo() const {
    return m_undoStack.canRedo();
}

int GoldenCanvasItem::currentTool() const {
    return m_tool;
}

void GoldenCanvasItem::setCurrentTool(int tool) {
    if (m_tool != tool) {
        m_tool = tool;
        emit currentToolChanged();
    }
}

QColor GoldenCanvasItem::activeColor() const {
    return QColor(m_activeColor.r, m_activeColor.g, m_activeColor.b, m_activeColor.a);
}

void GoldenCanvasItem::setActiveColor(const QColor& color) {
    const golden::Color newColor{
        static_cast<uint8_t>(color.red()),
        static_cast<uint8_t>(color.green()),
        static_cast<uint8_t>(color.blue()),
        static_cast<uint8_t>(color.alpha())
    };
    if (m_activeColor != newColor) {
        m_activeColor = newColor;
        emit activeColorChanged();
    }
}

int GoldenCanvasItem::brushSize() const {
    return m_brushSize;
}

void GoldenCanvasItem::setBrushSize(int size) {
    if (m_brushSize != size && size >= 1) {
        m_brushSize = size;
        emit brushSizeChanged();
    }
}

int GoldenCanvasItem::brushOpacity() const {
    return m_brushOpacity;
}

void GoldenCanvasItem::setBrushOpacity(int opacity) {
    if (m_brushOpacity != opacity && opacity >= 0 && opacity <= 100) {
        m_brushOpacity = opacity;
        emit brushOpacityChanged();
    }
}

int GoldenCanvasItem::eraserSize() const {
    return m_eraserSize;
}

void GoldenCanvasItem::setEraserSize(int size) {
    if (m_eraserSize != size && size >= 1) {
        m_eraserSize = size;
        emit eraserSizeChanged();
    }
}

QVariantList GoldenCanvasItem::paletteColors() const {
    return m_palette;
}

void GoldenCanvasItem::addColorToPalette(const QColor& color) {
    const QString hex = color.name();
    if (!m_palette.contains(hex)) {
        m_palette.append(hex);
        emit paletteColorsChanged();
    }
}

void GoldenCanvasItem::startStroke(int x, int y) {
    if (m_tool == EyeDropperTool) {
        const auto sampled = golden::sampleColor(m_canvas, {x, y});
        setActiveColor(QColor(sampled.r, sampled.g, sampled.b, sampled.a));
        return;
    }

    if (m_tool == FloodFillTool) {
        m_strokeStartData = m_canvas.rawData();
        const uint8_t effectiveAlpha = static_cast<uint8_t>((m_activeColor.a * m_brushOpacity) / 100);
        const golden::Color fillCol{m_activeColor.r, m_activeColor.g, m_activeColor.b, effectiveAlpha};
        golden::floodFill(m_canvas, {x, y}, fillCol);
        if (m_canvas.rawData() != m_strokeStartData) {
            m_undoStack.push(std::make_unique<golden::PaintStrokeCommand>(m_canvas.width(), m_canvas.height(), m_strokeStartData, m_canvas.rawData()));
            m_isModified = true;
            emit isModifiedChanged();
            emit canUndoChanged();
            emit canRedoChanged();
            update();
        }
        return;
    }

    m_strokeStartData = m_canvas.rawData();
    m_lastPoint = {x, y};
    m_isPainting = true;

    if (m_tool == BrushTool) {
        m_brush.setSize(m_brushSize);
        const uint8_t effectiveAlpha = static_cast<uint8_t>((m_activeColor.a * m_brushOpacity) / 100);
        m_brush.setColor({m_activeColor.r, m_activeColor.g, m_activeColor.b, effectiveAlpha});
        m_brush.paintPoint(m_canvas, m_lastPoint);
    } else if (m_tool == EraserTool) {
        m_eraser.setSize(m_eraserSize);
        m_eraser.paintPoint(m_canvas, m_lastPoint);
    }

    update();
}

void GoldenCanvasItem::continueStroke(int x, int y) {
    if (!m_isPainting) {
        return;
    }

    const golden::Point current{x, y};
    if (m_tool == BrushTool) {
        m_brush.paintLine(m_canvas, m_lastPoint, current);
    } else if (m_tool == EraserTool) {
        m_eraser.paintLine(m_canvas, m_lastPoint, current);
    }
    m_lastPoint = current;
    update();
}

void GoldenCanvasItem::endStroke() {
    if (!m_isPainting) {
        return;
    }
    m_isPainting = false;
    if (m_canvas.rawData() != m_strokeStartData) {
        m_undoStack.push(std::make_unique<golden::PaintStrokeCommand>(m_canvas.width(), m_canvas.height(), m_strokeStartData, m_canvas.rawData()));
        m_isModified = true;
        emit isModifiedChanged();
        emit canUndoChanged();
        emit canRedoChanged();
    }
}

qreal GoldenCanvasItem::zoom() const {
    return m_zoom;
}

void GoldenCanvasItem::setZoom(qreal z) {
    z = std::clamp(z, 0.125, 8.0);
    if (std::abs(z - m_zoom) > 0.0001) {
        m_zoom = z;
        emit zoomChanged();
    }
}

qreal GoldenCanvasItem::panX() const {
    return m_panX;
}

void GoldenCanvasItem::setPanX(qreal x) {
    if (std::abs(m_panX - x) > 0.0001) {
        m_panX = x;
        emit panXChanged();
    }
}

qreal GoldenCanvasItem::panY() const {
    return m_panY;
}

void GoldenCanvasItem::setPanY(qreal y) {
    if (std::abs(m_panY - y) > 0.0001) {
        m_panY = y;
        emit panYChanged();
    }
}

void GoldenCanvasItem::setZoomAnchored(qreal newZoom, qreal anchorX, qreal anchorY) {
    newZoom = std::clamp(newZoom, 0.125, 8.0);
    if (std::abs(newZoom - m_zoom) < 0.0001) {
        return;
    }
    const qreal canvasX = (anchorX - m_panX) / m_zoom;
    const qreal canvasY = (anchorY - m_panY) / m_zoom;

    m_zoom = newZoom;
    m_panX = anchorX - canvasX * m_zoom;
    m_panY = anchorY - canvasY * m_zoom;

    emit zoomChanged();
    emit panXChanged();
    emit panYChanged();
}

void GoldenCanvasItem::panBy(qreal dx, qreal dy) {
    m_panX += dx;
    m_panY += dy;
    emit panXChanged();
    emit panYChanged();
}

void GoldenCanvasItem::resetView(qreal workspaceWidth, qreal workspaceHeight) {
    m_zoom = 1.0;
    if (workspaceWidth > 0 && workspaceHeight > 0) {
        m_panX = (workspaceWidth - m_canvas.width()) / 2.0;
        m_panY = (workspaceHeight - m_canvas.height()) / 2.0;
    } else {
        m_panX = 0.0;
        m_panY = 0.0;
    }
    emit zoomChanged();
    emit panXChanged();
    emit panYChanged();
}

bool GoldenCanvasItem::resizeCanvas(int newWidth, int newHeight) {
    if (newWidth <= 0 || newHeight <= 0) {
        return false;
    }
    if (newWidth == m_canvas.width() && newHeight == m_canvas.height()) {
        return true;
    }

    const int oldW = m_canvas.width();
    const int oldH = m_canvas.height();
    std::vector<uint8_t> oldPixels = m_canvas.rawData();

    if (!m_canvas.resize(newWidth, newHeight, {255, 255, 255, 255})) {
        return false;
    }

    std::vector<uint8_t> newPixels = m_canvas.rawData();
    m_undoStack.push(std::make_unique<golden::CanvasResizeCommand>(
        oldW, oldH, std::move(oldPixels), newWidth, newHeight, std::move(newPixels)));

    m_isModified = true;
    emit isModifiedChanged();

    setWidth(m_canvas.width());
    setHeight(m_canvas.height());
    emit canvasWidthChanged();
    emit canvasHeightChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    update();
    return true;
}

void GoldenCanvasItem::undo() {
    if (m_undoStack.canUndo()) {
        const int prevW = m_canvas.width();
        const int prevH = m_canvas.height();
        m_undoStack.undo();
        if (m_canvas.width() != prevW || m_canvas.height() != prevH) {
            setWidth(m_canvas.width());
            setHeight(m_canvas.height());
            emit canvasWidthChanged();
            emit canvasHeightChanged();
        }
        m_isModified = true;
        emit isModifiedChanged();
        update();
        emit canUndoChanged();
        emit canRedoChanged();
    }
}

void GoldenCanvasItem::redo() {
    if (m_undoStack.canRedo()) {
        const int prevW = m_canvas.width();
        const int prevH = m_canvas.height();
        m_undoStack.redo();
        if (m_canvas.width() != prevW || m_canvas.height() != prevH) {
            setWidth(m_canvas.width());
            setHeight(m_canvas.height());
            emit canvasWidthChanged();
            emit canvasHeightChanged();
        }
        m_isModified = true;
        emit isModifiedChanged();
        update();
        emit canUndoChanged();
        emit canRedoChanged();
    }
}

QString GoldenCanvasItem::currentFilePath() const {
    return m_currentFilePath;
}

void GoldenCanvasItem::setCurrentFilePath(const QString& path) {
    if (m_currentFilePath != path) {
        m_currentFilePath = path;
        emit currentFilePathChanged();
    }
}

bool GoldenCanvasItem::isModified() const {
    return m_isModified;
}

void GoldenCanvasItem::setIsModified(bool mod) {
    if (m_isModified != mod) {
        m_isModified = mod;
        emit isModifiedChanged();
    }
}

bool GoldenCanvasItem::openFile(const QString& filePath) {
    golden::Canvas loadedCanvas(1, 1);
    QString err;
    if (!golden_app::loadCanvasFromImage(loadedCanvas, filePath, &err)) {
        return false;
    }

    m_canvas = std::move(loadedCanvas);
    m_undoStack.clear();

    setWidth(m_canvas.width());
    setHeight(m_canvas.height());
    m_currentFilePath = filePath;
    m_isModified = false;

    emit currentFilePathChanged();
    emit isModifiedChanged();
    emit canvasWidthChanged();
    emit canvasHeightChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    update();
    return true;
}

bool GoldenCanvasItem::saveFile(const QString& filePath) {
    const QString target = filePath.isEmpty() ? m_currentFilePath : filePath;
    if (target.isEmpty()) {
        return false;
    }

    QString err;
    if (!golden_app::saveCanvasToImage(m_canvas, target, 90, &err)) {
        return false;
    }

    m_currentFilePath = target;
    m_isModified = false;
    emit currentFilePathChanged();
    emit isModifiedChanged();
    return true;
}

void GoldenCanvasItem::newDocument(int width, int height) {
    if (width <= 0 || height <= 0) {
        width = 800;
        height = 600;
    }

    m_canvas = golden::Canvas(width, height, {255, 255, 255, 255});
    m_undoStack.clear();

    setWidth(m_canvas.width());
    setHeight(m_canvas.height());
    m_currentFilePath.clear();
    m_isModified = false;

    emit currentFilePathChanged();
    emit isModifiedChanged();
    emit canvasWidthChanged();
    emit canvasHeightChanged();
    emit canUndoChanged();
    emit canRedoChanged();
    update();
}

QColor GoldenCanvasItem::pixelColor(int x, int y) const {
    const auto c = m_canvas.pixel(x, y);
    return QColor(c.r, c.g, c.b, c.a);
}

void GoldenCanvasItem::paint(QPainter* painter) {
    const auto& raw = m_canvas.rawData();
    QImage image(raw.data(), m_canvas.width(), m_canvas.height(), m_canvas.width() * 4, QImage::Format_RGBA8888);
    painter->drawImage(0, 0, image);
}
