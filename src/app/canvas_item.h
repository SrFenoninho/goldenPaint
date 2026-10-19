#pragma once

#include <QColor>
#include <QPainter>
#include <QQuickPaintedItem>
#include <QVariantList>

#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/eraser.h"
#include "golden/eyedropper.h"
#include "golden/flood_fill.h"
#include "golden/undo_stack.h"

void registerGoldenPaintTypes();

class GoldenCanvasItem : public QQuickPaintedItem {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int canvasWidth READ canvasWidth NOTIFY canvasWidthChanged)
    Q_PROPERTY(int canvasHeight READ canvasHeight NOTIFY canvasHeightChanged)
    Q_PROPERTY(qreal zoom READ zoom WRITE setZoom NOTIFY zoomChanged)
    Q_PROPERTY(qreal panX READ panX WRITE setPanX NOTIFY panXChanged)
    Q_PROPERTY(qreal panY READ panY WRITE setPanY NOTIFY panYChanged)
    Q_PROPERTY(QString currentFilePath READ currentFilePath WRITE setCurrentFilePath NOTIFY currentFilePathChanged)
    Q_PROPERTY(bool isModified READ isModified WRITE setIsModified NOTIFY isModifiedChanged)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY canUndoChanged)
    Q_PROPERTY(bool canRedo READ canRedo NOTIFY canRedoChanged)
    Q_PROPERTY(int currentTool READ currentTool WRITE setCurrentTool NOTIFY currentToolChanged)
    Q_PROPERTY(QColor activeColor READ activeColor WRITE setActiveColor NOTIFY activeColorChanged)
    Q_PROPERTY(int brushSize READ brushSize WRITE setBrushSize NOTIFY brushSizeChanged)
    Q_PROPERTY(int brushOpacity READ brushOpacity WRITE setBrushOpacity NOTIFY brushOpacityChanged)
    Q_PROPERTY(int eraserSize READ eraserSize WRITE setEraserSize NOTIFY eraserSizeChanged)
    Q_PROPERTY(QVariantList paletteColors READ paletteColors NOTIFY paletteColorsChanged)

public:
    enum Tool {
        BrushTool = 0,
        EraserTool = 1,
        FloodFillTool = 2,
        EyeDropperTool = 3
    };
    Q_ENUM(Tool)

    explicit GoldenCanvasItem(QQuickItem* parent = nullptr);

    int canvasWidth() const;
    int canvasHeight() const;
    qreal zoom() const;
    void setZoom(qreal z);
    qreal panX() const;
    void setPanX(qreal x);
    qreal panY() const;
    void setPanY(qreal y);
    bool canUndo() const;
    bool canRedo() const;

    int currentTool() const;
    void setCurrentTool(int tool);

    QColor activeColor() const;
    void setActiveColor(const QColor& color);

    int brushSize() const;
    void setBrushSize(int size);

    int brushOpacity() const;
    void setBrushOpacity(int opacity);

    int eraserSize() const;
    void setEraserSize(int size);

    QVariantList paletteColors() const;
    Q_INVOKABLE void addColorToPalette(const QColor& color);

    Q_INVOKABLE void startStroke(int x, int y);
    Q_INVOKABLE void continueStroke(int x, int y);
    Q_INVOKABLE void endStroke();
    Q_INVOKABLE void undo();
    Q_INVOKABLE void redo();

    Q_INVOKABLE void setZoomAnchored(qreal newZoom, qreal anchorX, qreal anchorY);
    Q_INVOKABLE void panBy(qreal dx, qreal dy);
    Q_INVOKABLE void resetView(qreal workspaceWidth, qreal workspaceHeight);
    Q_INVOKABLE bool resizeCanvas(int newWidth, int newHeight);

    QString currentFilePath() const;
    void setCurrentFilePath(const QString& path);
    bool isModified() const;
    void setIsModified(bool mod);

    Q_INVOKABLE bool openFile(const QString& filePath);
    Q_INVOKABLE bool saveFile(const QString& filePath = QString());
    Q_INVOKABLE void newDocument(int width = 800, int height = 600);

    Q_INVOKABLE QColor pixelColor(int x, int y) const;

    void paint(QPainter* painter) override;

signals:
    void canvasWidthChanged();
    void canvasHeightChanged();
    void zoomChanged();
    void panXChanged();
    void panYChanged();
    void currentFilePathChanged();
    void isModifiedChanged();
    void canUndoChanged();
    void canRedoChanged();
    void currentToolChanged();
    void activeColorChanged();
    void brushSizeChanged();
    void brushOpacityChanged();
    void eraserSizeChanged();
    void paletteColorsChanged();

private:
    golden::Canvas m_canvas;
    golden::SimpleBrush m_brush;
    golden::Eraser m_eraser;
    golden::UndoStack m_undoStack;

    qreal m_zoom{1.0};
    qreal m_panX{80.0};
    qreal m_panY{70.0};

    int m_tool{BrushTool};
    golden::Color m_activeColor{0, 0, 0, 255};
    int m_brushSize{4};
    int m_brushOpacity{100};
    int m_eraserSize{10};
    QVariantList m_palette;

    std::vector<uint8_t> m_strokeStartData;
    golden::Point m_lastPoint;
    bool m_isPainting{false};
    QString m_currentFilePath;
    bool m_isModified{false};
};
