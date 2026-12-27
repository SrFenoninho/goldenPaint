// Golden Paint - Interactive Paint 3D Canvas powered by Krita Engine

#pragma once

#include "krita_engine/krita_brush_engine.h"
#include "krita_engine/krita_document.h"
#include "krita_engine/krita_shapes.h"

#include <QColor>
#include <QFont>
#include <QImage>
#include <QPointF>
#include <QRectF>
#include <QTextEdit>
#include <QWidget>

namespace ui {

enum class CanvasToolMode {
    Brush = 0,
    Eyedropper,
    SelectRect,
    SelectLasso,
    MagicSelect,
    Crop,
    Shape2D,
    Sticker,
    Text2D,
    Effects,
    CanvasEdit
};

struct Text2DStyle {
    QString fontFamily = QStringLiteral("Liberation Sans");
    int fontSize = 48;
    QColor color = QColor(0x11, 0x11, 0x11);
    bool bold = false;
    bool italic = false;
    bool underline = false;
    Qt::Alignment alignment = Qt::AlignLeft;
    bool backgroundFill = false;
    QColor backgroundColor = QColor(0xFF, 0xFF, 0xFF);
};

class Paint3DCanvas : public QWidget {
    Q_OBJECT
public:
    explicit Paint3DCanvas(krita_engine::KritaDocument* doc, QWidget* parent = nullptr);

    krita_engine::KritaDocument* document() const { return m_doc; }

    void setDarkMode(bool dark);
    bool isDarkMode() const { return m_darkMode; }

    // Viewport (dynamic maxZoom lets 1 single canvas pixel fill the viewport!)
    static constexpr qreal kMinZoom = 0.05;
    qreal minZoom() const;
    qreal maxZoom() const;
    qreal zoom() const { return m_zoom; }
    void setZoom(qreal z);
    void zoomAtWidgetPos(qreal newZoom, const QPointF& widgetPos);
    void fitToWindow();
    void setPixelGridVisible(bool visible);
    bool isPixelGridVisible() const { return m_showPixelGrid; }

    // Tool & Brush
    CanvasToolMode toolMode() const { return m_mode; }
    void setToolMode(CanvasToolMode mode);
    krita_engine::BrushSettings& brushSettings() { return m_brush; }
    const krita_engine::BrushSettings& brushSettings() const { return m_brush; }
    void setActiveColor(const QColor& c);

    // 2D Shapes
    void setShapeKind(krita_engine::Shape2DKind kind);
    krita_engine::Shape2DKind shapeKind() const { return m_shapeKind; }
    krita_engine::Shape2DStyle& shapeStyle() { return m_shapeStyle; }
    bool hasActiveShape() const { return m_shapeActive; }
    void commitActiveShape();
    void cancelActiveShape();
    void rotateActiveShape(qreal deltaDeg);
    void flipActiveShape(bool horizontal);

    // Stickers
    void startStickerPlacement(const QImage& img);
    bool hasActiveSticker() const { return m_stickerActive; }
    void stampActiveSticker(bool keepActive = false);
    void cancelActiveSticker();
    void setStickerOpacity(qreal opacity);
    void rotateActiveSticker(qreal deltaDeg);
    void flipActiveSticker(bool horizontal);

    // Text 2D
    Text2DStyle& textStyle() { return m_textStyle; }
    void applyTextStyleToEditor();
    bool hasActiveTextBox() const { return m_textActive; }
    QRectF textBoxRect() const { return m_textRect; }
    void setTextBoxRect(const QRectF& r);
    void commitTextBox();
    void cancelTextBox();

    // Selection
    bool hasSelection() const { return m_selectionActive; }
    QRect selectionRect() const { return m_selectionRect.toAlignedRect(); }
    void selectAll();
    void clearSelection();
    void discardFloatingSelection();
    void cutSelection();
    void copySelection();
    void pasteFromClipboard();
    void deleteSelection();
    void rotateSelection90(bool cw);
    void flipSelection(bool horizontal);
    QImage extractSelectionImage() const;

    // Crop
    void startCrop();
    void setCropAspectRatio(qreal ratio); // <= 0 for free
    void setCropRectSize(int w, int h);
    QRect cropRect() const { return m_cropRect.toAlignedRect(); }
    void applyCrop();
    void cancelCrop();

    // Effects live preview
    void setEffectPreview(int presetIdx, qreal intensity, qreal lightAngleDeg, qreal lightStrength);
    void applyEffectPreview();
    void clearEffectPreview();
    void applyBlurOrSharpen(bool sharpen, double radius);

    void commitAllOverlays();
    void discardAllTransientOverlays();

signals:
    void zoomChanged(qreal zoom);
    void cursorCanvasPosChanged(const QPoint& pos, bool inside);
    void colorPicked(const QColor& color);
    void selectionStateChanged(bool active, const QRect& rect);
    void cropRectChanged(const QRect& rect);
    void cropModeEnded();
    void activeOverlayChanged();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void paintEvent(QPaintEvent* ev) override;
    void mousePressEvent(QMouseEvent* ev) override;
    void mouseMoveEvent(QMouseEvent* ev) override;
    void mouseReleaseEvent(QMouseEvent* ev) override;
    void wheelEvent(QWheelEvent* ev) override;
    void tabletEvent(QTabletEvent* ev) override;
    void keyPressEvent(QKeyEvent* ev) override;
    void keyReleaseEvent(QKeyEvent* ev) override;
    void resizeEvent(QResizeEvent* ev) override;
    void leaveEvent(QEvent* ev) override;

private:
    enum HandleId {
        HandleNone = -1,
        HandleTL = 0, HandleT, HandleTR,
        HandleR, HandleBR, HandleB, HandleBL, HandleL,
        HandleRotate = 8,
        HandleMove = 9
    };

    void rebuildComposite();
    QPointF widgetToCanvas(const QPointF& wp) const;
    QPointF canvasToWidget(const QPointF& cp) const;
    QRectF canvasWidgetRect() const;
    HandleId hitTestBoxHandles(const QPointF& widgetPt, const QRectF& canvasBox,
                               qreal rotDeg, bool withRotate) const;
    HandleId hitTestTextBoxHandles(const QPointF& widgetPt) const;
    void drawTransformOverlay(QPainter& p, const QRectF& canvasBox, qreal rotDeg,
                              bool withRotate, bool circleHandles, HandleId hoverH = HandleNone) const;
    void resizeBoxByHandle(QRectF& box, HandleId h, const QPointF& canvasDelta,
                           qreal aspectRatio = 0.0, qreal rotDeg = 0.0);
    void updateHoverHandleAndCursor(const QPointF& widgetPos);
    void liftSelectionToFloating();
    void commitFloatingSelection();
    void beginTextBoxAt(const QPointF& canvasPos);
    void repositionTextEditor();

    krita_engine::KritaDocument* m_doc = nullptr;
    krita_engine::KritaBrushEngine m_brushEngine;
    krita_engine::BrushSettings m_brush;

    QImage m_cachedComposite;
    bool m_compositeDirty = true;

    bool m_darkMode = false;
    bool m_showPixelGrid = false;
    qreal m_zoom = 1.0;
    QPointF m_panOffset{0, 0};
    bool m_spacePan = false;
    bool m_panning = false;
    QPointF m_panLastWidgetPos;

    CanvasToolMode m_mode = CanvasToolMode::Brush;
    bool m_drawingStroke = false;
    QPointF m_hoverCanvasPos{-1, -1};
    bool m_hoverInside = false;

    // Floating 2D shape / curve
    krita_engine::Shape2DKind m_shapeKind = krita_engine::Shape2DKind::Circle;
    krita_engine::Shape2DStyle m_shapeStyle;
    bool m_shapeActive = false;
    bool m_shapeDraggingNew = false;
    QRectF m_shapeRect;
    QVector<QPointF> m_curvePts;
    int m_draggingCurvePt = -1;
    QPointF m_dragStartCanvas;
    QRectF m_dragStartRect;
    qreal m_dragStartRot = 0.0;
    HandleId m_activeHandle = HandleNone;
    HandleId m_hoveredHandle = HandleNone;

    // Floating sticker
    bool m_stickerActive = false;
    QImage m_stickerImage;
    QRectF m_stickerRect;
    qreal m_stickerOpacity = 1.0;
    qreal m_stickerRot = 0.0;
    bool m_stickerFlipH = false;
    bool m_stickerFlipV = false;

    // Text 2D
    Text2DStyle m_textStyle;
    bool m_textActive = false;
    QRectF m_textRect;
    QTextEdit* m_textEdit = nullptr;

    // Selection
    bool m_selectionActive = false;
    bool m_selectionDraggingNew = false;
    QRectF m_selectionRect;
    QVector<QPointF> m_lassoPts;
    QImage m_selectionMask; // Format_Grayscale8 (empty = full rect)
    bool m_selectionFloating = false;
    QImage m_floatingImage;
    qreal m_selectionRot = 0.0;

    // Crop
    QRectF m_cropRect;
    qreal m_cropAspect = 0.0;

    // Canvas interactive perimeter drag
    bool m_canvasResizing = false;
    QRectF m_canvasPreviewRect;

    // Effect live preview
    bool m_effectPreviewActive = false;
    int m_effectPresetIdx = 0;
    qreal m_effectIntensity = 1.0;
    qreal m_effectLightAngle = 315.0;
    qreal m_effectLightStrength = 0.0;
    QImage m_effectPreviewImage;
};

} // namespace ui
