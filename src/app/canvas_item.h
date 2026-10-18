#pragma once

#include <QPainter>
#include <QQuickPaintedItem>

#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/undo_stack.h"

void registerGoldenPaintTypes();

class GoldenCanvasItem : public QQuickPaintedItem {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int canvasWidth READ canvasWidth CONSTANT)
    Q_PROPERTY(int canvasHeight READ canvasHeight CONSTANT)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY canUndoChanged)
    Q_PROPERTY(bool canRedo READ canRedo NOTIFY canRedoChanged)

public:
    explicit GoldenCanvasItem(QQuickItem* parent = nullptr);

    int canvasWidth() const;
    int canvasHeight() const;
    bool canUndo() const;
    bool canRedo() const;

    Q_INVOKABLE void startStroke(int x, int y);
    Q_INVOKABLE void continueStroke(int x, int y);
    Q_INVOKABLE void endStroke();
    Q_INVOKABLE void undo();
    Q_INVOKABLE void redo();

    void paint(QPainter* painter) override;

signals:
    void canUndoChanged();
    void canRedoChanged();

private:
    golden::Canvas m_canvas;
    golden::SimpleBrush m_brush;
    golden::UndoStack m_undoStack;
    std::vector<uint8_t> m_strokeStartData;
    golden::Point m_lastPoint;
    bool m_isPainting{false};
};
