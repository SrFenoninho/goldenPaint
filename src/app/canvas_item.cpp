#include "canvas_item.h"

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
        QStringLiteral("#000000"),
        QStringLiteral("#7f7f7f"),
        QStringLiteral("#880015"),
        QStringLiteral("#ed1c24"),
        QStringLiteral("#ff7f27"),
        QStringLiteral("#fff200"),
        QStringLiteral("#22b14c"),
        QStringLiteral("#00a2e8"),
        QStringLiteral("#3f48cc"),
        QStringLiteral("#ffffff"),
        QStringLiteral("#c3c3c3"),
        QStringLiteral("#b97a57"),
        QStringLiteral("#ffaec9"),
        QStringLiteral("#ffc90e"),
        QStringLiteral("#efe4b0"),
        QStringLiteral("#b5e61d"),
        QStringLiteral("#99d9ea"),
        QStringLiteral("#7092be")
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
        emit canUndoChanged();
        emit canRedoChanged();
    }
}

void GoldenCanvasItem::undo() {
    if (m_undoStack.canUndo()) {
        m_undoStack.undo();
        update();
        emit canUndoChanged();
        emit canRedoChanged();
    }
}

void GoldenCanvasItem::redo() {
    if (m_undoStack.canRedo()) {
        m_undoStack.redo();
        update();
        emit canUndoChanged();
        emit canRedoChanged();
    }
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
