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
      m_undoStack(m_canvas) {
    setWidth(m_canvas.width());
    setHeight(m_canvas.height());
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

void GoldenCanvasItem::startStroke(int x, int y) {
    m_strokeStartData = m_canvas.rawData();
    m_lastPoint = {x, y};
    m_brush.paintPoint(m_canvas, m_lastPoint);
    m_isPainting = true;
    update();
}

void GoldenCanvasItem::continueStroke(int x, int y) {
    if (!m_isPainting) {
        return;
    }
    golden::Point current{x, y};
    m_brush.paintLine(m_canvas, m_lastPoint, current);
    m_lastPoint = current;
    update();
}

void GoldenCanvasItem::endStroke() {
    if (!m_isPainting) {
        return;
    }
    m_isPainting = false;
    if (m_canvas.rawData() != m_strokeStartData) {
        m_undoStack.push(std::make_unique<golden::PaintStrokeCommand>(m_strokeStartData, m_canvas.rawData()));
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

void GoldenCanvasItem::paint(QPainter* painter) {
    const auto& raw = m_canvas.rawData();
    QImage image(raw.data(), m_canvas.width(), m_canvas.height(), m_canvas.width() * 4, QImage::Format_RGBA8888);
    painter->drawImage(0, 0, image);
}
